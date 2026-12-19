exec(open('info.py').read().split("print('board'")[0])
for p in b.GetPads():
 f=p.GetParentFootprint().GetReference()
 if p.GetOrientationDegrees()%90 or f in ['SP8','U36','U10','J7'] and p.GetNetCode()==1:
  print(f,p.GetNumber(),box(p),list(p.GetSize()),p.GetOrientationDegrees(),p.GetRoundRectCornerRadius(),p.GetShape())
