exec(open('extract.py',encoding='utf-8-sig').read().split('print(box(b)')[0])
with open('copper.dat','w') as out:
 for f in b.GetFootprints():
  q=collections.defaultdict(list)
  for g in f.GraphicalItems():
   if g.GetLayer() in (0,2) and g.GetClass() not in ['PCB_FIELD']:
    q[g.GetLayer()].append(box(g))
  for l,boxes in q.items():
   u,v,a,c=zip(*boxes)
   x=min(u);y=min(v);w=max(i+j for i,j in zip(u,a))-x;h=max(i+j for i,j in zip(v,c))-y
   print(f.GetReference(),l,len(boxes),x,y,w,h)
   print(int(l==2),x+w/2,y+h/2,w/2,h/2,file=out)
 for g in b.GetDrawings():
  if g.GetLayer() in (0,2):
   x,y,w,h=box(g)
   print('drawing',x,y,w,h)
   print(int(g.GetLayer()==2),x+w/2,y+h/2,w/2,h/2,file=out)

