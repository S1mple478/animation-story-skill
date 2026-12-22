import {readFileSync,writeFileSync,mkdtempSync,rmSync,existsSync} from 'node:fs'
import {execFileSync} from 'node:child_process'
import {resolve,join} from 'node:path'
import {tmpdir} from 'node:os'
function check(p,dir) {
  function need(ok,msg) { if (!ok) throw Error(msg) }
  const total = Array.isArray(p.shots) ? p.shots.reduce((n,s)=>n+s.frames,0) : 0
  const fps = p.fps ?? (total===p.seconds*30 ? 30 : 60)
  need([30,60].includes(fps),'Use fps 60 for new renders or fps 30 for a legacy project')
  if (p.fps===undefined && fps===30) console.warn('Old 30 fps plan detected. Use --upgrade60 to prepare a fresh 60 fps plan.')
  const frames = p.seconds * fps
  const sample=p.mode==='sample'
  need(!p.mode || sample || p.mode==='episode','Use sample or episode')
  need(Number.isInteger(p.seconds) && (sample ? p.seconds>=10 && p.seconds<=15 : p.seconds>=60 && p.seconds<=180),sample?'Use 10–15 whole seconds for samples':'Use 60–180 whole seconds for episodes')
  need(['tl','en','mixed'].includes(p.language),'Use tl, en or mixed')
  need(Array.isArray(p.shots) && p.shots.length,'Missing shots')
  need(p.captions==null || Array.isArray(p.captions),'Use an array for optional caption data')
  need(p.cast && Object.keys(p.cast).length,'Missing cast')
  for (const [id,profile] of Object.entries(p.cast)) {
    need(/^(0[1-9]|[1-9][0-9])$/.test(id),'Unknown cast ID '+id)
    need(typeof profile==='string' && profile.trim(),'Missing role and voice for '+id)
  }
  need(Array.isArray(p.speaking??[]),'Use an array for speaking')
  for(const role of p.speaking??[]){
    need(typeof role==='string' && Object.hasOwn(p.cast,role),'Undeclared speaker '+role)
    const file=join(dir,'tracks',role+'.mouth')
    need(existsSync(file),'Missing mouth track for '+role)
    const rows=readFileSync(file,'utf8').trim().split(/\r?\n/).map(line=>line.trim().split(/\s+/).map(Number))
    need(rows.length===frames && rows.every(row=>row.length===5 && row.every((v,i)=>Number.isFinite(v) && v>=0 && v<=(i===1?1.5:1))), 'Invalid mouth track length or pose data for '+role)
    let seen=false,index=0
    for(const shot of p.shots){
      if(shot.ids.includes(role) && rows.slice(index,index+shot.frames).some(row=>row[0]>.1))seen=true
      index+=shot.frames
    }
    need(seen,'No visible dialogue motion for '+role)
  }
  const shots=[]
  let cursor=0
  for (const [i,s] of p.shots.entries()) {
    const label='Shot '+(i+1)
    need(Number.isInteger(s.frames) && s.frames>0,label+' needs a positive frame count')
    need(Array.isArray(s.ids) && s.ids.every(id=>Object.hasOwn(p.cast,id)),label+' uses undeclared cast')
    for (const key of ['action','camera','in','out']) need(typeof s[key]==='string' && s[key].trim(),label+' missing '+key)
    if(i) need(s.in===p.shots[i-1].out,label+' begins with a different continuity state')
    shots.push({file:String(i+1).padStart(3,'0')+'.mp4',start:cursor,end:cursor+s.frames})
    cursor+=s.frames
  }
  need(cursor===frames,'Timeline contains '+cursor+' frames, expected '+frames)
  function stamp(f) {
    let ms=Math.round(f*1000/fps)
    return '00:'+String(Math.floor(ms/60000)).padStart(2,'0')+':'+String(Math.floor(ms/1000)%60).padStart(2,'0')+','+String(ms%1000).padStart(3,'0')
  }
  let prev=0
  const srt=(p.exportSrt===true ? p.captions??[] : []).map(([a,b,line],i)=>{
    need(Number.isInteger(a) && Number.isInteger(b) && a>=prev && b>a && b<=frames,'Invalid or overlapping cue '+(i+1))
    need(typeof line==='string' && line.trim() && !/[\r\n]/.test(line),'Invalid caption '+(i+1))
    prev=b
    return (i+1)+'\n'+stamp(a)+' --> '+stamp(b)+'\n'+line+'\n'
  }).join('\n')
  return {fps,frames,shots,srt}
}
function run(cmd,args,cwd) {
  return execFileSync(cmd,args,{cwd,encoding:'utf8',maxBuffer:8*1024*1024})
}
function inspect(file) {
  return JSON.parse(run('ffprobe',['-v','error','-count_frames','-show_streams','-show_format','-of','json',file]))
}
function rate(s) {
  const [a,b]=s.split('/').map(Number)
  return a/b
}
function verify(output,project,result) {
  const done=inspect(output)
  const v=done.streams.find(s=>s.codec_type==='video')
  const a=done.streams.find(s=>s.codec_type==='audio')
  if (done.streams.length!==2 || !v || !a || v.codec_name!=='h264' || a.codec_name!=='aac'
      || +a.sample_rate!==48000 || v.width!==1080 || v.height!==1920 || v.sample_aspect_ratio!=='1:1'
      || rate(v.avg_frame_rate)!==result.fps || rate(v.r_frame_rate)!==result.fps
      || Number(v.nb_read_frames)!==result.frames
      || [a,v,done.format].some(s=>!Number.isFinite(+s.duration) || Math.abs(+s.duration-project.seconds)>1/result.fps+.0001))
    throw Error('Final media verification failed. Inspect frame count, rate, duration, resolution, aspect and audio.')
  run('ffmpeg',['-v','error','-xerror','-i',output,'-f','null','-'])
  console.log('Decoded and verified',output)
}
function build() {
  const dir=resolve(process.argv[2]||'.')
  const project=JSON.parse(readFileSync(join(dir,'plan.json'),'utf8').replace(/^\uFEFF/,''))
  const result=check(project,dir)
  const {fps}=result
  const mode=process.argv[3]
  const output=join(dir,'final.mp4')
  if(mode==='--upgrade60'){
    if(fps!==30) throw Error('Expected a 30 fps plan')
    const upgraded={...project,fps:60,shots:project.shots.map(s=>({...s,frames:2*s.frames})),
      captions:(project.captions??[]).map(([a,b,line])=>[2*a,2*b,line])}
    const next=check(upgraded,dir)
    if(next.srt!==result.srt) throw Error('Cue timing changed')
    writeFileSync(join(dir,'plan60.json'),JSON.stringify(upgraded,null,2),{flag:'wx'})
    console.log('Prepared plan60.json. Rebuild animation keys from seconds and rerender all frames.')
    return
  }
  if(mode==='--verify') return verify(process.argv[4]?resolve(process.argv[4]):output,project,result)
  if(mode && mode!=='--render') throw Error('Use --upgrade60, --verify, --render or no flag')
  if(result.srt) writeFileSync(join(dir,'subtitles.srt'),result.srt,'utf8')
  writeFileSync(join(dir,'timeline.json'),JSON.stringify(result.shots,null,2))
  console.log('Plan validated',result.frames,'frames at',fps,'fps')
  if (!process.argv.slice(3).includes('--render')) return
  if (existsSync(output)) throw Error('Choose a fresh version directory before exporting')
  const sound=join(dir,'mix.wav')
  const audio=inspect(sound)
  if (!audio.streams.some(s=>s.codec_type==='audio' && +s.sample_rate===48000) || !Number.isFinite(+audio.format.duration) || Math.abs(Number(audio.format.duration)-project.seconds)>1/fps) throw Error('Fit the complete mix to the target first')
  const temp=mkdtempSync(join(tmpdir(),'shorts-'))
  try {
    const list=[]
    for(const s of result.shots) {
      const file=join(dir,'shots',s.file)
      const v=inspect(file).streams.find(x=>x.codec_type==='video')
      if (!v || v.width!==1080 || v.height!==1920 || rate(v.avg_frame_rate)!==fps || rate(v.r_frame_rate)!==fps || Number(v.nb_read_frames)!==s.end-s.start) throw Error('Check size, rate or frame count of '+s.file)
      run('ffmpeg',['-v','error','-nostdin','-i',file,'-map','0:v:0','-an','-vf','settb=1/'+fps+',setpts=N,setsar=1','-r',String(fps),'-c:v','libx264','-pix_fmt','yuv420p','-preset','veryfast','-crf','15','-video_track_timescale','30000',s.file],temp)
      list.push('file '+s.file+'\nduration '+((s.end-s.start)/fps).toFixed(9))
    }
    writeFileSync(join(temp,'list.txt'),list.join('\n')+'\n')
    run('ffmpeg',['-v','error','-nostdin','-n','-f','concat','-safe','1','-i','list.txt','-i',sound,'-map','0:v:0','-map','1:a:0','-c:v','copy','-c:a','aac','-ar','48000','-b:a','192k','-movflags','+faststart',output],temp)
    verify(output,project,result)
  } finally {
    rmSync(temp,{recursive:true,force:true})
  }
}
build()
