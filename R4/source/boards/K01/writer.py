from geometry import *
import uuid, sys, json, time, os
tracks=[]
def route(layer,width,*pts):
    nets={P[k][2] for k in pts if type(k)==str}
    assert len(nets)==1
    n=nets.pop()
    pts=[P[k][:2] if type(k)==str else k for k in pts]
    for a,b in zip(pts,pts[1:]):
        assert math.dist(a,b)>0.001
        tracks.append((n,layer,width,a,b))

def board(zone=''):
    txt=''
    for n,l,w,(x,y),(u,v) in tracks:
        txt+=f'\t(segment (start {x} {y}) (end {u} {v}) (width {w}) (layer "{l}.Cu") (net {n}) (uuid "{uuid.uuid4()}"))\n'
    idx=raw.rindex(b'\t(embedded_fonts no)')
    return raw[:idx]+(txt+zone).encode()+raw[idx:]

def plane(gap=1.2,thermal=.55,bridge=.6):
    return f''' (zone (net 1) (net_name "GND") (layer "F.Cu") (uuid "{uuid.uuid4()}")
 (hatch edge 0.5)
 (connect_pads (clearance {gap}))
 (min_thickness 0.3)
 (fill yes (thermal_gap {thermal}) (thermal_bridge_width {bridge}))
 (polygon (pts (xy 122.5 91.4) (xy 172.14 91.4) (xy 172.14 135.3) (xy 122.5 135.3)))
 )
'''
def save(tag,zone=''):
    data=board(zone)
    info={}
    for n,l,w,a,b in tracks:info[n]=info.get(n,0)+math.dist(a,b)
    print(tag,'length',sum(info.values()),'segments',len(tracks),info)
    Path(tag+'.pcb').write_bytes(data)
    Path(tag+'.log').write_text(str(json.loads(Path('feedback/clock.json').read_text()))+'\n'+str(info)+'\n'+'\n'.join(map(str,tracks)))
    if tag.isdigit() and len(tag)==3:
        dest=Path('submit')/(tag+'.kicad_pcb')
        assert not dest.exists()
        os.rename(tag+'.pcb',dest)
