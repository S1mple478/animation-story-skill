"""Original 15-second instrumental demonstration cue. Python 3 and NumPy."""
import numpy as np,wave
R=48000
mix=np.zeros((15*R,2))
rand=np.random.default_rng(717)
def add(at,v,p=0):
 a=int(at*R);b=min(a+len(v),len(mix));mix[a:b]+=v[:b-a,None]*np.sqrt([1-p,1+p])
def tt(d):return np.arange(int(R*d))/R
def pluck(at,n,loud=.16,pan=0):
 t=tt(2.4);f=440*2**((n-69)/12)
 a=np.exp(-t*3.2)*(1-np.exp(-t*312))
 v=sum(np.sin(2*np.pi*f*t*k*(1+.00009*k*k))*q*np.exp(-t*k) for k,q in [(1,1),(2,.45),(3,.28),(4,.22),(6,.1)])
 add(at,a*v*loud,pan)
def air(at,d,v,low=43,p=0):
 t=tt(d);noise=np.convolve(rand.standard_normal(len(t)),np.ones(low)/np.sqrt(low),mode='same')
 add(at,v*noise*np.sin(t*np.pi/d)**2,p)
def kick(at,v):
 t=tt(.8);add(at,v*np.exp(-t*9)*np.sin(6.283*(57*t+2*(1-np.exp(-t*46)))))
for i,ns in enumerate([[50,57,62,65],[46,53,58,62],[48,55,60,64],[43,50,55,58],[50,57,62,65],[46,53,58,62],[48,55,60,64],[50,57,62,65]]):
 at=i*1.875
 for j,n in enumerate(ns):
  t=tt(2.8);f=440*2**((n-69)/12)
  v=.053*np.sin(t*np.pi/2.8)**2*(np.sin(6.283*f*t)+.63*np.sin(6.283*f*1.003*t)+.19*np.sin(12.566*f*t))
  add(at,v,.45*(1-j%2*2))
 pluck(at,ns[0]-12,.22)
 if i>0:
  kick(at,.21);kick(at+.9375,.16)
  for k in range(8):
   air(at+k*.234375,.074,.021 if k%2 else .011,2,.36)
for j,n in enumerate([74,0,81,77,76,74,69,0,70,0,77,74,69,0,65,0,67,72,74,76,79,81,77,74,72,0,69,72,74,0,62,0]):
 if n:pluck(.46875*j,n,.172,.23*np.cos(j))
for a in [1.14,2.5,3.58,4.86,7.28,8.77,11.11,12.68,13.82]:air(a,.46,.061)
air(5.37,.31,.172,9);kick(5.59,.42)
t=tt(1.75)
for f in (928,1558,2521):add(5.59,.079*np.sin(6.283*f*t)*np.exp(-t*4.3))
t=tt(2.28);add(8.97,.045*np.sin(np.pi*t/2.28)**2*np.sin(6.283*(77*t+18*t**2)))
for i in range(15):
 a=11.3+.245*i;air(a,.16,.052,38,.21);kick(a,.122)
t=tt(1.3)
for f in (392,494,587):
 add(12.86,.051*np.sin(np.pi*t/1.3)**2*np.sin(6.283*f*(t-.002*np.sin(t*8))))
for d,g in [(.094,.13),(.168,.09),(.357,.079)]:
 k=int(d*R);mix[k:]+=g*mix[:-k,::-1]
mix[-R//2:]*=np.linspace(1,0,R//2)[:,None]
mix=np.tanh(mix*1.5)
with wave.open('mix.wav','wb') as h:
 h.setparams((2,2,R,0,'NONE',''));h.writeframes((mix*(29000/abs(mix).max())).astype('<i2').tobytes())
