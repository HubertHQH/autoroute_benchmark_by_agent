exec(open('dump.py').read().split('pads=[]')[0].replace('dump.log','graphics.log'))
for f in b.GetFootprints():
 data=[]
 for d in f.GraphicalItems():
  if d.GetLayer() in [k.Edge_Cuts,0,2,4,6,8,10,12,14,16,18,20,22]:
   data.append((d.GetLayer(),box(d)))
 if data:
  print(f.GetReference(),len(data),data[:5], [fn(i) for fn,i in zip([min,min,max,max],zip(*(z[1] for z in data)))])
for d in b.GetDrawings():
 if d.GetLayer() in [0,2,4,6,8,10,12,14,16,18,20,22]:print(d.GetLayer(),box(d))
