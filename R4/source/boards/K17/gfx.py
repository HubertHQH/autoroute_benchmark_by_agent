exec(open('ex.py').read().split("with open")[0])
with open('gfx','w') as f:
 for fp in b.GetFootprints():
  for g in fp.GraphicalItems():
   if g.GetLayer() in [k.F_Cu,k.B_Cu,k.Edge_Cuts]:
    z=g.GetBoundingBox()
    print(fp.GetReference(),g.GetLayerName(),z.GetX()/1e6,z.GetY()/1e6,z.GetWidth()/1e6,z.GetHeight()/1e6,file=f)
os._exit(0)
