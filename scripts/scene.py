"""Call from a Blender scene builder on a working copy before rendering."""
import bpy
from mathutils import Vector
from math import radians

def cameras(scene):
    cams=[o for o in scene.objects if o.type=='CAMERA']
    cams.extend(m.camera for m in scene.timeline_markers if m.camera)
    if scene.camera: cams.append(scene.camera)
    return set(cams)

def prepare(scene, fps=60):
    if fps not in (30,60): raise ValueError("Use the plan's 30 or 60 fps")
    r=scene.render
    r.fps=fps
    r.fps_base=1.0
    r.resolution_x,r.resolution_y,r.resolution_percentage=1080,1920,100
    r.pixel_aspect_x=r.pixel_aspect_y=1
    for c in cameras(scene):
        c.data.dof.use_dof=False
    for owner in (r,getattr(scene,'eevee',None)):
        if hasattr(owner,'use_motion_blur'): owner.use_motion_blur=False
    # Bypass post and strip effects on the clean scene pass. Keep the master free of text overlays.
    r.use_compositing=False
    r.use_sequencer=False
    options=scene.view_settings.bl_rna.properties['view_transform'].enum_items
    if 'AgX' in options: scene.view_settings.view_transform='AgX'
    scene.view_settings.gamma=1.
    check(scene,fps)

def check(scene,fps=60):
    r=scene.render
    if not cameras(scene) or not scene.camera: raise ValueError('Assign a shot camera')
    if any(c.data.dof.use_dof for c in cameras(scene)): raise ValueError('Camera depth blur active')
    if any(getattr(o,'use_motion_blur',False) for o in (r,getattr(scene,'eevee',None))):
        raise ValueError('Motion blur active')
    if r.use_compositing or r.use_sequencer: raise ValueError('Clean pass must bypass post effects')
    if (r.fps/r.fps_base,r.resolution_x,r.resolution_y,r.resolution_percentage)!=(fps,1080,1920,100):
        raise ValueError('Check render rate and size')
    if r.pixel_aspect_x!=r.pixel_aspect_y: raise ValueError('Use square pixels')

# Scene-linear RGB input. The key material property is surface response.
SURFACES={'canvas':(.79,0.),'rubber':(.62,0.),'leather':(.40,0.),
          'oak':(.48,0.),'brass':(.28,1.),'paper':(.72,0.),'paint':(.36,0.)}
def material(name, surface, rgb):
    rough,metal=SURFACES[surface]
    m=bpy.data.materials.new(name)
    m.use_nodes=True
    shader=next(n for n in m.node_tree.nodes if n.type=='BSDF_PRINCIPLED')
    shader.inputs['Base Color'].default_value=(*rgb,1.)
    shader.inputs['Roughness'].default_value=rough
    shader.inputs['Metallic'].default_value=metal
    return m

def finish_edges(obj,width_m):
    if obj.type!='MESH' or any(abs(s-1)>.0001 for s in obj.scale):
        raise ValueError('Use a mesh with applied scale')
    if not 0<width_m<min(obj.dimensions)*.25: raise ValueError('Check edge width against thickness')
    bevel=obj.modifiers.new('Edge highlight','BEVEL')
    bevel.width=width_m
    bevel.segments=3
    bevel.limit_method='ANGLE'
    bevel.angle_limit=radians(32)
    bevel.harden_normals=True
    return bevel

def studio(scene,center,scale=1.,watts=550.):
    """Create once in a fresh meter-scale set. Front is -Y, up is Z."""
    if scale<=0 or watts<=0: raise ValueError('Use a positive size and key power')
    lamps=[]
    for label,offset,tint,power,size in [
        ('Window',(-2.8,-3.2,3.7),(1.,.87,.72),1.,3.6),
        ('Sky',(3.1,-3.4,2.9),(.70,.84,1.),.40,4.4),
        ('Edge',(1.6,3.,3.5),(1.,.91,.80),.25,2.1)]:
        data=bpy.data.lights.new(label,'AREA')
        data.energy=watts*power*scale**2
        data.shape='DISK'
        data.size=size*scale
        data.color=tint
        obj=bpy.data.objects.new(label,data)
        scene.collection.objects.link(obj)
        obj.location=Vector(center)+scale*Vector(offset)
        obj.rotation_euler=(Vector(center)-obj.location).to_track_quat('-Z','Y').to_euler()
        lamps.append(obj)
    return lamps
