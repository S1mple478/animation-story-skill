"""Sample a continuous 3D cubic camera rail. No external dependencies."""
from math import dist, isfinite
from bisect import bisect_right

def ease(t):
    t = max(0., min(1., t))
    return t**3 * (10 + t * (6*t - 15))

def blend(a, b, t):
    return tuple(x + t*(y-x) for x,y in zip(a,b))

def cubic(points, t):
    p = list(points)
    while len(p)>1:
        p = [blend(a,b,t) for a,b in zip(p,p[1:])]
    return p[0]

def rail(points, frames, *, stops=True, samples=512):
    """Return positions including endpoints. For a moving cut, use stops=False."""
    if len(points)!=4 or any(len(p)!=3 or not all(map(isfinite,p)) for p in points):
        raise ValueError("Supply four finite xyz triples")
    if frames < 2 or samples < 4:
        raise ValueError("Use at least 2 frames and 4 rail subdivisions")
    pts=[cubic(points,k/samples) for k in range(samples+1)]
    lengths=[0.]
    for a,b in zip(pts,pts[1:]):
        lengths.append(lengths[-1]+dist(a,b))
    path=[]
    for f in range(frames):
        t=f/(frames-1)
        d=(ease(t) if stops else t)*lengths[-1]
        i=min(samples-1,bisect_right(lengths,d)-1)
        u=(d-lengths[i])/max(1.e-12,lengths[i+1]-lengths[i])
        path.append(cubic(points,(i+u)/samples))
    path[0],path[-1]=tuple(points[0]),tuple(points[-1])
    return path

def aim_camera(camera, positions, targets, first=1):
    """Bake world-space transforms on a fresh, unconstrained Blender camera."""
    from mathutils import Vector
    if camera.parent or camera.constraints or camera.animation_data:
        raise ValueError("Use a new unparented camera without keys or constraints")
    if len(positions)!=len(targets) or not len(positions):
        raise ValueError("One aim point per frame required")
    camera.rotation_mode='QUATERNION'
    last=None
    for f,(p,t) in enumerate(zip(positions, targets),first):
        direction=Vector(t)-Vector(p)
        if direction.length<1.e-6 or abs(direction.normalized().z)>.9999:
            raise ValueError("Use a separate locked overhead rig near the vertical pole")
        q=direction.to_track_quat('-Z','Y')
        if last is not None:
            if last.dot(q)<0: q.negate()
            if last.dot(q)<.995:
                raise ValueError("Large angular step at frame "+str(f))
        camera.location=p
        camera.rotation_quaternion=q
        for prop in ('location','rotation_quaternion'):
            camera.keyframe_insert(data_path=prop,frame=f)
        last=q.copy()
