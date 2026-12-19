from cap import *
def polish(v):
 v=[o for o in v if not(o.n==54 and o.b!=(88.3,75.1) and o.a in [(88.8,75.6),(89,75.4),(89.4,75.4),(88.8,76)])]
 v.extend([Obj(54,1,(85.4,74),(88.8,77.4),.23),Obj(54,1,(88.8,77.4),(88.8,78.1),.23)])
 for o in v:
  if o.n==38 and o.a==(87.8,75.6) and o.b==(88.5,76.3):o.a=(88,75.8)
 return v
if __name__=='__main__':
 widen_plane()
 v=polish(capacity())
 export(v,'s2')
 fill('s2plane')
