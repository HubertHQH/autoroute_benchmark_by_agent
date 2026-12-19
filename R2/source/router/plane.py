from geometry import *
from check import drc
def both(d,kind,ls):
 r=d/(kind+'fill'+str(len(ls)));src=d/kind
 dst=r/'pcb'
 for name in ['paths.txt','search.log','attempts.tsv','profile.json','geometry.txt']:
  r.mkdir(exist_ok=True);shutil.copyfile(src/name,r/name)
 if (r/'finish.json').exists():return
 t=time.perf_counter();stamp=now()
 copy(src/'pcb',dst);p=board(dst)
 b=k.LoadBoard(str(p))
 n=next(p.GetNetCode() for p in b.GetPads() if p.GetNetname()=='GND')
 outline=k.SHAPE_POLY_SET()
 assert b.GetBoardPolygonOutlines(outline,False)
 m=load(d/'rules.json')['minima']
 for layer in ls:
  z=k.ZONE(b);z.SetLayer(layer);z.SetNetCode(n);z.SetPadConnection(k.ZONE_CONNECTION_FULL)
  z.SetLocalClearance(round(max(.15,m['c'])*1e6));z.SetMinThickness(round(max(.15,m['w'])*1e6));z.AddPolygon(outline.COutline(0));b.Add(z)
 assert k.ZONE_FILLER(b).Fill(b.Zones());b.BuildConnectivity()
 assert k.SaveBoard(str(p),b,True)
 dump(r/'route.json',dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=['ground plane addition'],parent=kind,exe='plane.py'))
 a=drc(r,'pcb');dump(r/'finish.json',dict(start=stamp,seconds=time.perf_counter()-t,done=now(),passes=[load(r/'pcb.time.json')],board=sha(p)))
if __name__=='__main__':
 both(root/'K10','polish42',[k.B_Cu,k.F_Cu])
 both(root/'K10','polish42',[k.B_Cu])
 os._exit(0)
