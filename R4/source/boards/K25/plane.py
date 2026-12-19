exec(open('islands.py').read().split('for z in b.Zones()')[0])
for z in b.Zones():
 if z.GetNetname()!='+3V3':continue
 a=z.GetFilledPolysList(10)
 idx=max(range(a.OutlineCount()),key=lambda i:a.Outline(i).PointCount())
 w=a.Outline(idx)
 with open('target','w') as f:
  for x in range(1730,1860):
   for y in range(944,1040):
    if w.PointInside(k.VECTOR2I(x*100000,y*100000)): print((x-1140)*2+1960*(y-790)*2,file=f)
