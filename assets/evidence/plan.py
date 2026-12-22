import json, math, re
s=open("brief.h").read()+open("film.cpp").read()
clips=sorted([(float(a),float(b)) for a,b in re.findall(r' span\(([.0-9]+),([.0-9]+),',s)])
clips=[(20.6 if a==20 else a,min(63,b)) for a,b in clips]
acts='Point at clean engine|Engine ring|Puzzled stares|Shrug|Return from sea|Wing|Tail|Fuselage|See all strikes|General demands armor|Council|Confident retort|Head shake|No|Inspect engine|General responds|Second officer listens|Statistician responds|Quiet conclusion|Fall silent|Silence continues|Damage survey|Return intact|Damaged engine|Seabed|Protection fitted|Formation|Crews return|Reconsider|Above sea|Below surface|Think again|Survivorship bias'.split('|')
shots=[]
for i,(a,b) in enumerate(clips):
 t=.5*(a+b)
 ids='57' if a in (0,17.43,19.42,26.17,28.15,57.4) else '82 84' if a in (3.15,24.35,30.74) else '82' if a in (4.76,13.95,16.4,23.35,51.54) else '57 82 84' if a in (15.34,32.6) else '86 85' if a==49.94 else ''
 assert not i or a==clips[i-1][1]
 shots.append({'frames':math.ceil(60*b-1e-7)-math.ceil(60*a-1e-7),'ids':ids.split(),'action':acts[i],'camera':'Reaction tracking' if ids else 'Moving aerial or detail insert','in':f'S{i:02}','out':f'S{i+1:02}'})
json.dump(dict(mode='episode',fps=60,seconds=63,language="en",cast={"57":"Statistician, measured","82":"Senior general, emphatic","84":"Second officer, silent","86":"Pilot","85":"Crewman"},speaking=["57","82"],shots=shots),open('plan.json','w'))
print(len(shots))
