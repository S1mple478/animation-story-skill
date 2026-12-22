"""Bake timed dialogue to a role-specific 60 Hz jaw track. Times refer to the master sound."""
import json,sys,wave,math,array
from pathlib import Path
# separation, width, protrusion, visible teeth, tongue
POSE={'REST':(0,.81,0,0,0),'MBP':(0,.74,.24,0,0),'A':(.91,1,0,.14,.26),'E':(.55,1.08,0,.24,.1),'I':(.33,1.22,0,.55,.05),'O':(.76,.62,.58,.06,.03),'U':(.5,.49,.96,.04,0),'FV':(.19,.86,.1,.79,0),'L':(.48,.98,.02,.14,.77),'TDN':(.3,.96,0,.38,.23),'SZ':(.2,1,0,.82,.01),'KG':(.48,.9,.03,.15,.1),'R':(.41,.8,.3,.13,.2)}
def bake(wav,cues,out,fps=60):
 with wave.open(str(wav)) as f:
  fs=f.getframerate();assert f.getnchannels()==1 and f.getsampwidth()==2,'Use signed PCM16 mono dialogue'
  pcm=array.array('h',f.readframes(f.getnframes()))
  if sys.byteorder=='big':pcm.byteswap()
 duration=len(pcm)/fs
 tracks={}
 for cue in cues:
  role=cue['role']; keys=cue['keys']
  if role in ['narrator','offscreen']:continue
  assert role.isdigit() and len(role)==2 and len(keys)>2
  assert keys[0][1]==keys[-1][1]=='REST' and 0<=keys[0][0]<keys[-1][0]<=duration
  for (a,p),(b,q) in zip(keys,keys[1:]):
   assert p in POSE and q in POSE and a<b and math.isfinite(b)
  tr=tracks.setdefault(role,[])
  assert not tr or tr[-1][0]<keys[0][0]
  tr.extend(keys)
 out=Path(out);out.mkdir(exist_ok=True,parents=True)
 for role,keys in tracks.items():
  k=0; rows=[]
  for frame in range(round(duration*fps)):
   t=frame/fps
   while k+2<len(keys) and keys[k+1][0]<=t:k+=1
   (a,p),(b,q)=keys[k:k+2]
   f=max(0,min(1,(t-a)/(b-a)));f=f*f*(3-2*f)
   jaw,w,rounding,teeth,tongue=[x+(y-x)*f for x,y in zip(POSE[p],POSE[q])]
   samples=pcm[max(0,int((t-.016)*fs)):int((t+.022)*fs)]
   rms=(sum(x*x for x in samples)/max(1,len(samples)))**.5/32768
   jaw*=.78+.22*min(1,rms/.056)
   rows.append((jaw,w,rounding,teeth,tongue))
  (out/(role+'.mouth')).write_text(''.join(' '.join(f'{x:.5f}' for x in row)+'\n' for row in rows))
  for t,p in keys:
   if p=='MBP' and rows[min(len(rows)-1,round(t*fps))][0]>.08:raise ValueError(f'{role} widen closure at {t}')
if __name__=='__main__':
 bake(sys.argv[1],json.loads(Path(sys.argv[2]).read_text()),sys.argv[3],int(sys.argv[4]) if len(sys.argv)>4 else 60)
