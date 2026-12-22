"""Render the supplied benchmark or a custom project on the same frame clock."""
import argparse, concurrent.futures, json, os, shutil, subprocess as sp, sys, tempfile
from pathlib import Path

HERE=Path(__file__).resolve().parent
SAMPLE=HERE.parent/'assets'/'evidence'
def run(args,**kw):
    return sp.run([str(a) for a in args],check=True,**kw)

def main():
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('output',type=Path,help='New .mp4 path outside this package')
    ap.add_argument('--project',type=Path,default=SAMPLE)
    ap.add_argument('--jobs',type=int,default=min(os.cpu_count() or 1,4))
    ap.add_argument('--width',type=int,choices=[270,360,540,720,1080],default=1080)
    ap.add_argument('--start',type=float,default=0,help='In point in seconds')
    ap.add_argument('--length',type=float,help='Duration in seconds')
    ap.add_argument('--bed',action='store_true',help='Use only the bundled music and effects')
    opt=ap.parse_args()
    src=opt.project.resolve()
    dst=opt.output.resolve()
    if dst.suffix.lower()!='.mp4' or dst.exists(): ap.error('Provide a fresh MP4 output path.')
    if opt.jobs<1 or opt.jobs>32: ap.error('Choose 1 to 32 workers.')
    for tool in ('ffmpeg','ffprobe','node',os.getenv('CXX','g++')):
        if not shutil.which(tool): ap.error('Missing executable '+tool)
    plan=json.loads((src/'plan.json').read_text(encoding='utf-8'))
    if plan['fps']!=60:ap.error('Use a native 60 fps scene.')
    count=plan['seconds']*60
    first=round(opt.start*60)
    last=count if opt.length is None else first+round(opt.length*60)
    if not 0<=first<last<=count: ap.error('The requested range is outside the project clock.')
    mix=src/'mix.wav'
    bed=opt.bed or not mix.is_file()
    if bed and not all((src/f).is_file() for f in ['music.flac','effects.flac']):
        ap.error('Provide a project mix.wav or both music.flac and effects.flac.')
    dst.parent.mkdir(exist_ok=True,parents=True)
    w=opt.width
    h=w*16//9
    with tempfile.TemporaryDirectory(prefix='evidence-',dir=dst.parent) as tmp:
        d=Path(tmp)
        shutil.copy2(src/'plan.json',d)
        if (src/'tracks').is_dir():shutil.copytree(src/'tracks',d/'tracks')
        run(['node',HERE/'episode.mjs',d])
        exe=d/'film'
        cairo=['-l:libcairo.so.2'] if sys.platform.startswith('linux') else ['-lcairo']
        if shutil.which('pkg-config') and sp.call(['pkg-config','--exists','cairo'])==0:
            import shlex
            cairo=shlex.split(sp.check_output(['pkg-config','--cflags','--libs','cairo'],text=True))
        run([os.getenv('CXX','g++'),'-std=c++17','-O3','-march=native','-ffast-math','-Wno-narrowing','-I',src,'-I',HERE,src/'film.cpp',*cairo,'-o',exe])
        def part(job):
            a,b=job
            name=f'p{a:06d}.mp4'
            with sp.Popen([str(exe),str(w),str(a-b),str(a)],cwd=d,stdout=sp.PIPE) as proc:
                try:
                    run(['ffmpeg','-nostdin','-loglevel','error','-threads','1','-filter_threads','1','-f','rawvideo','-s',f'{w}x{h}','-framerate','60','-pix_fmt','rgb24','-i','-','-vf',f'scale={w}:{h}:out_color_matrix=bt709,format=yuv420p,setsar=1','-c:v','libx264','-threads','1','-crf','18','-preset','veryfast','-colorspace','bt709','-color_trc','bt709','-color_primaries','bt709',name],cwd=d,stdin=proc.stdout)
                finally:
                    proc.stdout.close()
                if proc.wait():raise RuntimeError('Renderer failed at frame '+str(a))
            return name
        edges=[0,81,189,434,837,1236,1401,2052,2997,3232,3444,3639,3780] if count==3780 else [0,count]
        jobs=[(a,min(a+36,y,last)) for x,y in zip(edges,edges[1:]) for a in range(max(x,first),min(y,last),36)]
        with concurrent.futures.ThreadPoolExecutor(opt.jobs) as pool, (d/'list.txt').open('w',encoding='ascii') as seq:
            for i,name in enumerate(pool.map(part,jobs),1):
                seq.write("file '"+name+"'\n")
                if i%10==0 or i==len(jobs):print('Rendered',i,'of',len(jobs),'segments',flush=True)
        cmd=['ffmpeg','-nostdin','-v','error','-f','concat','-safe','1','-i','list.txt']
        if bed:
            print('Music and effects only')
            cmd+=['-i',src/'music.flac','-i',src/'effects.flac','-filter_complex','[1:a][2:a]amix=inputs=2:normalize=0,volume=1.45[a]','-map','0:v','-map','[a]']
            if first or last!=count:
                cmd[cmd.index('-filter_complex')+1]=cmd[cmd.index('-filter_complex')+1].replace('1.45[a]',f'1.45,atrim=start_sample={first*800}:end_sample={last*800},asetpts=PTS-STARTPTS[a]')
        else:
            cmd+=['-i',mix,'-map','0:v','-map','1:a']
            if first or last!=count:
                cmd+=['-af',f'atrim=start_sample={first*800}:end_sample={last*800},asetpts=PTS-STARTPTS']
        run(cmd+['-c:v','copy','-c:a','aac','-b:a','224k','-ar','48000','-movflags','+faststart','preview.mp4'],cwd=d)
        out=d/'preview.mp4'
        info=json.loads(sp.check_output(['ffprobe','-v','error','-show_streams','-of','json',str(out)]))['streams']
        if len(info)!=2 or int(info[0]['nb_frames'])!=last-first or abs(float(info[1]['duration'])-(last-first)/60)>.018:
            raise RuntimeError('Unexpected video or audio length')
        if w==1080 and first==0 and last==count:
            run(['node',HERE/'episode.mjs',d,'--verify',out])
        else:run(['ffmpeg','-v','error','-xerror','-i',out,'-f','null','-'])
        out.rename(dst)
        print(dst)
if __name__=='__main__':main()
