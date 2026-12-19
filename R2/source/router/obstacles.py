from geometry import *
for n in range(1,31):
 d=root/('K%02d'%n);b=k.LoadBoard(str(board(d/'input')));layers=list(b.GetEnabledLayers().CuStack())
 lines=[]
 for f in b.GetFootprints():
  for s in f.GraphicalItems():
   if s.GetLayer() not in layers or s.GetClass()!='PCB_SHAPE':continue
   bb=s.GetBoundingBox();sz=bb.GetSize();pos=bb.GetCenter()
   if max(sz.x,sz.y)>5000000:continue
   mask=1<<layers.index(s.GetLayer())
   lines.append(f'P 0 {mask} {mm(pos.x)} {mm(pos.y)} {mm(sz.x)} {mm(sz.y)} 0 0 0 0 0')
 (d/'obstacles.txt').write_text('\n'.join(lines)+'\n')
os._exit(0)
