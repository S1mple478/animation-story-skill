"""Generate time-based facial and body controls for the three ink rigs."""
from math import isfinite
from bisect import bisect_right
import sys

CHANNELS='glance down blink arch open laugh smile tilt lean dip show shrug lift inspect hat question'.split()
LIMITS={name:(0,1) for name in CHANNELS}
LIMITS.update(glance=(-1.35,1.35),down=(-.8,.8),tilt=(-.32,.32),lean=(-.12,.12),dip=(-.1,.1),hat=(0,.08))

def curve(t,keys):
    if t<=keys[0][0]: return keys[0][1]
    if t>=keys[-1][0]: return keys[-1][1]
    i=bisect_right([k[0] for k in keys],t)
    (a,x),(b,y)=keys[i-1:i+1]
    u=(t-a)/(b-a)
    return x+(y-x)*u**3*(10+u*(6*u-15))

def track(role,frames,keys,blinks=(),fps=60):
    """Yield one pose each frame. Keys are lists of (seconds, value) per channel."""
    if role not in ('01','04','13') or fps not in (30,60) or type(frames)!=int or frames<1:
        raise ValueError('Expected 01, 04 or 13, positive integer frame count and 30 or 60 fps')
    for name,pairs in keys.items():
        if name not in LIMITS or not pairs: raise ValueError('Invalid channel '+name)
        low,high=LIMITS[name]
        prev=-1
        for t,x in pairs:
            if not (isfinite(t) and t>=0 and t>prev and low<=x<=high):
                raise ValueError('Check time and value in '+name)
            prev=t
    blinks=list(blinks)
    if any(not isfinite(s) or s<0 for s in blinks): raise ValueError('Check blink times')
    for f in range(frames):
        t=f/fps
        p={name:curve(t,keys[name]) if name in keys else 0.0 for name in CHANNELS}
        for start in blinks:
            dt=t-start
            if 0<=dt<=.136:
                p['blink']=max(p.get('blink',0),curve(dt,[(0,0),(.052,1),(.136,0)]))
        yield p

def rows(role,frames,keys,blinks=(),fps=60):
    for f,p in enumerate(track(role,frames,keys,blinks,fps)):
        yield ' '.join([role,f'{f/fps:.6f}']+[f'{p.get(k,0):.6f}' for k in CHANNELS])

if __name__=='__main__':
    # One two-second silent reaction, from an initial look to a held presentation.
    keys={'glance':[(0,0),(.22,0),(.31,.48),(1.35,.48),(1.45,0)],
          'arch':[(0,0),(.32,0),(.43,.65),(1.36,.65),(1.57,0)],
          'dip':[(0,0),(.4,0),(.54,-.044),(.83,.03),(1.03,0)],
          'tilt':[(0,0),(.5,0),(.87,.085),(1.11,.046)],
          'lift':[(0,0),(.51,0),(.91,1),(1.68,1),(1.99,0)],
          'smile':[(0,.24),(.74,.24),(1.,.91)],
          'hat':[(0,0),(.78,0),(.93,.021),(1.12,0)]}
    for row in rows('01',120,keys,[.61]): print(row)
