exec(open('extract.py').read().split("pads=[]")[0])
P=[]
for f in b.GetFootprints():
 for p in f.Pads():
  if p.GetShape()!=6 or f.GetReference()!='U6':continue
  z=p.GetEffectivePolygon(2)
  a=z.Outline(0)
  P.append([p.GetNetname(),p.GetNumber(),[[a.CPoint(i).x/1e6,a.CPoint(i).y/1e6] for i in range(a.PointCount())]])
json.dump(P,open('poly.json','w'))
