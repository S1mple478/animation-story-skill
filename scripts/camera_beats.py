"""Print a camera path relative to a moving aim point in scene coordinates."""
import argparse,json,math,pathlib
def preset(film,beat,reference_span=False):
    path=pathlib.Path(__file__).resolve().parent.parent/'references'/'blocking.json'
    rows=json.loads(path.read_text(encoding='utf8'))[str(film)]
    if not 1<=beat<=len(rows): raise ValueError(f'Choose beat 1..{len(rows)}')
    row=rows[beat-1]
    if reference_span: row['span']=row.get('reference_span',row['span'])
    return row
def samples(p,frames=None,travel=(0.,0.,0.),origin=(0.,0.,0.),lens=False,speed=None,acceleration=0.,radius=None,spokes=None):
    """Y up, +Z front. Pass travel in head diameters. Add the subject to aim and eye."""
    n=p['frames60'] if frames is None else frames
    if n<2:raise ValueError('Need at least two frames')
    if speed is not None:
        if any(travel):raise ValueError('Supply either travel or speed')
        end=speed+acceleration*(n-1)/60
        if not all(map(math.isfinite,[speed,end])) or min(speed,end)<0 or max(speed,end)==0:
            raise ValueError('Use a forward speed with no reversal')
        if radius is not None and (radius<=0 or not math.isfinite(radius)):raise ValueError('Invalid rolling radius')
        if spokes is not None and (not radius or spokes<1 or max(speed,end)*spokes/(60*radius)>=math.pi):
            raise ValueError('Check rolling radius, speed and spoke count for visible reversal')
    elif acceleration or radius is not None or spokes is not None:
        raise ValueError('Provide speed for a vehicle path')
    lo,hi=p['focus_fraction']
    for i in range(n):
        u=i/(n-1)
        k=min(1,max(0,(u-lo)/(hi-lo)))
        k=.1*u+.9*k*k*k*(10-15*k+6*k*k)
        a,b=p['span']
        w=a*(b/a)**k
        h1,h2=p['elevation_deg']
        h=h1+(h2-h1)*k
        y=p['yaw_deg']
        d=max(1.55,a*1.85) if lens else max(1.55,w*1.85)
        move=u if p['view'] in ('follow','vehicle','axis','side') else k
        aim=[v+move*x for v,x in zip(origin,travel)]
        extra={}
        if speed is not None:
            t=i/60
            dist=t*(speed+.5*acceleration*t)
            aim[2]+=dist
            extra['forward_distance']=dist
            if radius is not None:extra['wheel_radians']=dist/radius
        v,r=math.radians(h),math.radians(y)
        eye=[f+d*g for f,g in zip(aim,(math.sin(r)*math.cos(v),math.sin(v),math.cos(r)*math.cos(v)))]
        yield dict(frame=i,aim=aim,eye=eye,width=w,range=d,yaw=y,high=h,roll=0.,**extra)
if __name__=='__main__':
    q=argparse.ArgumentParser(description=__doc__)
    q.add_argument('film',type=int,choices=[3,4,5,6])
    q.add_argument('beat',type=int)
    q.add_argument('--frames',type=int)
    q.add_argument('--travel',nargs=3,type=float,default=(0,0,0))
    q.add_argument('--origin',nargs=3,type=float,default=(0,0,0))
    q.add_argument('--lens',action='store_true')
    q.add_argument('--reference-span',action='store_true')
    q.add_argument('--speed',type=float)
    q.add_argument('--acceleration',type=float,default=0.)
    q.add_argument('--radius',type=float)
    q.add_argument('--spokes',type=int)
    a=q.parse_args()
    for row in samples(preset(a.film,a.beat,a.reference_span),a.frames,a.travel,a.origin,a.lens,a.speed,a.acceleration,a.radius,a.spokes):
        print(json.dumps(row))
