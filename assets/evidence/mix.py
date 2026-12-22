import numpy as np,wave
from scipy.signal import butter,sosfilt,fftconvolve
from scipy.ndimage import gaussian_filter1d
R=48000
n=63*R
rng=np.random.default_rng(120)
pi=np.pi
def timeline(d):return np.arange(round(d*R))/R
t=timeline(63)
v=np.frombuffer(wave.open('voice.wav').readframes(n),'<i2')/32768.
mu=np.zeros((n,2));fx=mu.copy();amb=mu.copy()
def lay(ts,y,p=0,b=fx):
 i=round(ts*R);l=min(n-i,len(y))
 if l<=0:return
 b[i:i+l]+=y[:l,None]*np.sqrt([1-p,1+p])
def ease(x):return .5-.5*np.cos(pi*np.clip(x,0,1))
def env(q,a,d):return ease(q/a)*np.exp(-q/d)*ease((q[-1]-q)/min(.1,q[-1]*.28))
def filt(q,l,h):
 y=sosfilt(butter(3,[l,h],fs=R,btype='bandpass',output='sos'),rng.normal(size=len(q)))
 return y/y.std()
def note(ts,m,a=.04,kind=0,p=0,d=1.3):
 q=timeline(d)
 f=440*2**((m-69)/12)
 ph=q*2*pi*f
 if kind==0: # woody short string
  y=sum((1/k**1.18)*np.sin(k*ph*np.sqrt(1+.00024*k*k))*np.exp(-q*4*k/d) for k in range(1,10))
  y+=.11*filt(q,1700,4600)*np.exp(-q*99)
  y*=ease(q/.004)*ease((d-q)/.06)
 elif kind==1: # bass
  y=(np.sin(ph)+.59*np.sin(2*ph+.32)+.26*np.sin(3*ph+1.1)+.15*np.sin(4*ph))*env(q,.018,d*.24)
 elif kind==2: # felt piano
  y=(np.sin(ph)+np.sin(ph*1.003)*.5+.31*np.sin(2.001*ph)*np.exp(-q*5)+.19*np.sin(ph*3.007)*np.exp(-q*7))*env(q,.009,d*.29)
 elif kind==3: # bowed texture
  y=(np.sin(ph+.057*np.sin(q*32))+.52*np.sin(ph*.996)+.31*np.sin(2*ph)+.21*np.sin(ph*3.003))*ease(q/.31)*ease((d-q)/.48)
 elif kind==4: # mallet
  y=(np.sin(ph)+.25*np.sin(ph*3.996)*np.exp(-q*19)+.077*np.sin(ph*9.94)*np.exp(-q*31))*env(q,.004,d*.24)
 lay(ts,a*y,p,mu)
def whoosh(ts,d,l,h,a,p=0):
 q=timeline(d);lay(ts,a*filt(q,l,h)*np.sin(pi*q/d)**2,p)
def sound(ts,d,l,h,a,fall,p=0):
 q=timeline(d);lay(ts,a*filt(q,l,h)*env(q,.001,fall),p)
def strike(at,hz,a,d,p):
 q=timeline(d)
 y=sum(np.sin(hz*2*pi*i*q)*w*env(q,.0016,d/(4+i)) for i,w in [(1,.82),(1.54,.31),(2.61,.46),(3.984,.243),(5.48,.12)])
 lay(at,y*a,p)
def beat(ts,a):
 q=timeline(.31);lay(ts,a*np.sin(2*pi*(68*q+2.9*(1-np.exp(-28*q))))*env(q,.002,.08),0,mu)
# A repeating minor six-note question with a major-key return
def phrase(at,root,chord,notes,dur=2.4,force=1):
 b=dur/8
 note(at,root,.078*force,1,-.035,dur*1.44)
 for k,m in enumerate(chord):
  note(at+k*.016,m,.011*force,3,.53*(-1)**k,dur+.32)
 for j in range(8):
  if j in (0,3,4,6):
   note(at+j*b,chord[[0,2,1,2][[0,3,4,6].index(j)]],.034*force,0,.18*(-1)**j,b*2.84)
  if j in (0,4) and force>=.9:beat(at+j*b,.033)
  if j<len(notes) and notes[j]>0:note(at+j*b,notes[j],.043*force,2,.24,dur*.98)
dm=[50,57,65];bb=[50,53,57];gm=[50,55,58];am=[52,57,60];a=[52,57,61];f=[48,53,57];c=[48,55,64]
for idx,(rt,k,nm) in enumerate([(38,dm,[69,0,65,64,62]),(34,bb,[0,65,0,62,0,0,60]),(33,a,[61,0,0,64]),(38,dm,[74,0,0,69,72,0,0,69]),(36,c,[67,0,64,0,0,60]),(34,bb,[65,0,62,0,69]),(31,gm,[67,0,0,65,62]),(33,a,[64,0,61,0,0,57]),(38,dm,[62,0,0,64,65]),(34,bb,[0,62,0,0,60]),(33,a,[64,0,61,0,0,0,57])]):
 phrase(.04+idx*2.37,rt,k,nm,2.37,.73 if idx in (1,2,7,8) else 1)
for a0,pit in [(26,38),(26.37,57),(27.05,65),(27.63,64),(28.31,62),(30.56,38),(30.67,50)]:
 note(a0,pit,.038,2,0,2.9)
for idx,(rt,k,nm) in enumerate([(38,dm,[62,0,65,0,69,0,0,67]),(34,bb,[65,0,62,60]),(36,c,[64,0,67,0,72]),(38,dm,[69,0,65,0,62]),(31,gm,[58,0,0,62]),(36,c,[60,0,64,0,67]),(41,f,[69,0,72,0,77,0,76]),(34,bb,[74,0,72,0,69]),(33,am,[64,0,0,60,0,57]),(31,gm,[62,0,0,65]),(33,a,[64,0,61,0,57]),(38,dm,[62])]):
 phrase(34.22+idx*2.36,rt,k,nm,2.36,.63 if idx in (3,4,8,9,10,11) else 1)
note(61.85,69,.019,2,.36,1.8)
for i in range(2):
 q=timeline(1.43);ir=filt(q,170,5800)*env(q,.015,.235);ir*=.24/np.linalg.norm(ir)
 mu[:,i]+=fftconvolve(mu[:,i],ir)[:n]
# Prop engine with throttle, Doppler, and layer of wind
def aircraft(at,d,vol,pan):
 q=timeline(d);u=q/d
 rate=36+5.2*np.tanh((.52-u)*6)+.45*np.sin(q*8)
 ph=np.cumsum(rate*2*pi/R)
 motor=sum(np.sin(k*ph+.17*k+.16*np.sin(24*q))*w for k,w in [(1,.43),(2,.58),(3,.41),(4,.27),(6,.13),(9,.07),(13,.052)])
 y=(motor*(.89+.12*np.sin(39*q))+.31*filt(q,56,334)+.093*filt(q,820,3900))*ease(u/.27)*ease((1-u)/.39)*vol
 lay(at,y*(1-u),-pan);lay(at,y*u,pan)
for a0,d0,vol in [(6.86,3.82,.021),(37.89,3.71,.016),(47.89,3.81,.018),(53.54,2.1,.014)]:
 aircraft(a0,d0,vol,.58)
for at in [1.18,3.015,7.06,10.08,10.99,11.75,12.46,13.79,17.29,20.44,23.17,34.01,37.94,41.14,45.89,48.17,49.77,51.37,53.73,57.21,60.43]:
 whoosh(at,.328,110,1240,.0037,.27*np.cos(at))
for at in [1.91,21.49,36.86,47.81,61.32]:
 strike(at,837,.009,.52,.24)
 strike(at+.079,1254,.005,.43,-.24)
for at,p in [(10.45,-.36),(11.305,.17),(12.062,.22),(12.89,-.36),(12.994,.41),(13.18,.28),(13.22,-.44),(13.33,-.26),(47.642,.14),(47.754,-.35)]:
 strike(at,318+rng.random()*176,.027,.28,p);sound(at,.19,295,2950,.014,.025,p);strike(at+.007,114,.032,.24,p)
for at in [.36,3.7,5.16,14.23,16.61,18.37,20.12,23.48,26.36,31.35,50.22,52.66,58.92]:
 whoosh(at,.25,910,5900,.00227,-.19)
for at,d in [(41.38,5.02),(55.34,2.29)]:
 q=timeline(d);lay(at,(.006*filt(q,41,227)+.0014*filt(q,236,622))*ease(q/.34)*ease((d-q)/.36))
 for _ in range(int(6*d)):
  q=timeline(.123);hz=150+rng.random()*440
  lay(at+rng.random()*(d-.21),.0058*np.sin(2*pi*hz*q*(1+q*1.87))*env(q,.014,.031),rng.uniform(-.7,.7))
for at in [30.42,41.4,55.36]:
 q=timeline(1.9);lay(at,.031*np.sin(2*pi*q*(48+42*np.exp(-q*6.6)))*env(q,.08,.46))
for k in range(2):
 amb[:,k]=filt(t,96,690)*.00081+filt(t,1400,5700)*.00036
for at in [3.38,4.27,5.36,31.59,32.56,33.51,58.1,59.11,60.1]:
 strike(at,768,.00346,.12,-.45);sound(at,.12,800,3800,.0026,.015,-.45)
whoosh(46.39,1.2,196,2340,.0054,.22)
lev=np.interp(t,t[::480],np.sqrt(gaussian_filter1d((v.reshape(-1,480)**2).mean(1),10)))
v*=np.clip((.087/(lev+.0005))**.50,.68,2.27)
mu*=((1-.35*ease(lev/.072))*np.interp(t,[0,3,14,25.6,26.43,28.1,30.34,31,31.69,33.89,34.62,41.3,44,47,51.12,53.4,59.92,61.16,62.22,62.96],[.88,.79,.96,.9,.56,.27,.18,.32,.065,0,.98,1,.79,1.18,.99,.79,.66,.47,.62,0]))[:,None]
mu*=v.std()*.16/mu.std()
fx=(fx+amb)*(ease(t/.08)*ease((63-t)/.72))[:,None]
master=v[:,None]+mu+fx
print(v.std(),mu.std(),fx.std(),abs(master).max())
mix=.975*np.tanh(1.49*master)
with wave.open("mix.wav","wb") as out:
 out.setparams((2,2,R,0,"NONE","NONE"));out.writeframes((mix*32767).astype('<i2').tobytes())
