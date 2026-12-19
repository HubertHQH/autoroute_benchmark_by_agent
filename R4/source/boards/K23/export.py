exec(open('info.py').read().split("print('board'")[0])
L=[0,4,6,8,10,12,14,2]
F=open('pads.txt','w')
for p in b.GetPads():
 mask=sum(1<<i for i,l in enumerate(L) if p.IsOnLayer(l))
 if p.GetAttribute()==3: mask=255
 if not mask: continue
 x,y=p.GetPosition()
 print(p.GetNetCode(),mask,p.GetShape(),*[v+(-1 if i<2 else 1)*(.38 if p.GetParentFootprint().GetReference().startswith('FID') else .13 if p.GetAttribute()==3 else 0) for i,v in enumerate(box(p))],x/1e6,y/1e6,p.GetNetClassName(),p.GetParentFootprint().GetReference(),p.GetNumber() or '_',p.GetNetname().replace(' ','_') or '_',file=F)
for z in list(b.Zones())+[z for f in b.GetFootprints() for z in f.Zones()]:
 mask=sum(1<<i for i,l in enumerate(L) if z.IsOnLayer(l))
 if z.GetDoNotAllowTracks() or z.GetDoNotAllowVias():print(-1,mask,1,*box(z),0,0,'none - - -',file=F)
print(collections.Counter(p.GetNetClassName() for p in b.GetPads()))
print(set((p.GetNetCode(),p.GetNetname()) for p in b.GetPads() if p.GetNetname() in ['+3V3','+5V','VCC','+1V8']))
print([(p.GetNetname(),box(p)) for p in b.GetPads() if p.GetAttribute()==3])

for g in list(b.GetDrawings())+[g for f in b.GetFootprints() for g in f.GraphicalItems() if f.GetReference()=='REF**']:
 if g.GetLayer() in (0,2,k.F_Mask,k.B_Mask):
  print(0,1 if g.GetLayer()<2 else 128,1,*box(g),0,0,'Default - - -',file=F)
F.close()
