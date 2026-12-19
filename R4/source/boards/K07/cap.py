from swap import *
def capacity():
 v=variant(7)
 # Move CC1 transition west and leave the regulator to socket path clear.
 v=[o for o in v if not(o.n==96 and o.hi[0]>106)]
 def add(n,k,*pts):
  if k<0:v.append(Obj(n,-1,pts[0],pts[0],.45));return
  for a,b in zip(pts,pts[1:]):v.append(Obj(n,k,a,b))
 add(96,1,(126.2,64.7),(125,64.7),(124.65,65.05),(112.9,65.05))
 add(96,-1,(112.9,65.05))
 add(96,2,(112.9,65.05),(112.55,65.4),(105.8,65.4))
 v=[o for o in v if not(o.n in (100,77) and o.k>=2)]
 add(77,3,(100.1,48.15),(125.5,48.15),(126.775,49.425),(129.725,49.425),(130.1,49.8))
 add(100,3,(128.55,48.95),(121.9,42.3),(104.55,42.3))
 return v
def clashes(v,ids):
 for t in v:
  if t.n not in ids:continue
  for o in pads+v:
   if o.n==t.n or o.k!=t.k and min(o.k,t.k)>=0:continue
   d=gap(t,o)-t.w/2
   if d<max(t.cl,o.cl)-1e-6:print(t.text(),o.text(),round(d,3))
if __name__=='__main__':
 widen_plane()
 v=capacity()
 clashes(v,[96,100,77])
 export(v,'s1')
 fill('s1plane')
