from clean import *
def revise(v):
 # Reconnect ground to the closest via at the CM5 and trim a redundant branch.
 v[:]=[o for o in v if not(o.n==1 and (o.a in [(93.6,53.6),(93.6,53),(94.5,52.1),(94.1,54.8)]))]
 v.extend([Obj(1,1,(94.5,51),(94.5,50.2),.28),Obj(1,0,(94.2,54.2),(93.6,54.8),.21),Obj(1,0,(93.6,54.8),(93.3,54.8),.21)])
 # The six adjacent supply pads use a common local copper pour with two feeders.
 v[:]=[o for o in v if not(o.n==97 and o.k==1 and o.lo[0]>128)]
 def add(n,k,w,*pts):
  for a,b in zip(pts,pts[1:]):v.append(Obj(n,k,a,b,w))
 add(97,0,.45,(87.9,52.4),(87.9,54.1),(87.8,54.2))
 add(97,0,.45,(84.4,52.4),(84.4,54.2),(84.5,54.3))
 # Remove an acute corner in USB bus power routing
 v[:]=[o for o in v if not(o.n==98 and (o.a in [(84.535,65.55),(87.1,65.55),(84.4,65.415),(84.4,63.1)]))]
 add(98,0,.4,(84.4,63.1),(84.4,65.55),(82.685,67.265),(82.55,67.265))
 add(98,0,.4,(87.1,65.55),(84.4,65.55))
 # Expand the long supply feed where possible
 for t in v:
  if t.n==54 and t.k>=0 and dist(t.a,t.b)>1.4:
   t.w=max(t.w,min(.45,floor(limit(t,pads+v,.46)*20)/20))
 return v
zones=[(1,'GND','In1.Cu',76,20,136,85),(1,'GND','In4.Cu',76,20,136,85),(97,'+5V','In3.Cu',76,20,136,85),(130,'M2_3V3','In2.Cu',98,24,132,75),(97,'+5V','B.Cu',128.05,60.95,130.2,63.68)]
def export(v,tag):
 Path(tag+'.txt').write_text(''.join(t.text()+'\n' for t in v))
 gen(open(tag+'.txt'),zones)
 a=check(tag)
 print(len(v),sum(o.k==-1 for o in v),sum(dist(t.a,t.b) for t in v))
 print(a['unconnected_items'][:2])
 return a
if __name__=='__main__':
 v=revise(read('p4.txt'))
 export(v,'p5')
