from run import *
from math import hypot
lines=[]
def line(n,k,*pts,w=.13):
 for (x,y),(u,v) in zip(pts,pts[1:]):
  if hypot(u-x,v-y)<.0001:continue
  assert min(abs(u-x),abs(v-y),abs(abs(u-x)-abs(v-y)))<.0001,(n,x,y,u,v)
  lines.append(f'{n} {k} {x:.5f} {y:.5f} {u:.5f} {v:.5f} {w}')
def via(n,x,y):
 lines.append(f'{n} -1 {x:.5f} {y:.5f} {x:.5f} {y:.5f} 0.45')
def dphy():
 for j,n in enumerate([171,158,177,166,175,165,172,167,168,169]):
  i,s=divmod(j,2)
  a=41.875+i*1.5+s*.5
  b=49.1+i*1.2+s*.4
  x=104+i*.72
  y=b+(2*s-1)*.15
  t=a+(.05 if s==0 else -.05)
  # tangent on diagonal
  d=112.8+i*1.25+s*.16
  line(n,0,(126.15,a),(125.1,a),(125.1-abs(t-a),t),(d,t),(d-y+t,y),(x,y))
  via(n,x,y)
  line(n,1,(x,y),(x-.55,y),(x-.7,b),(95.29,b))
def hdmi():
 for j,n in enumerate([179,178,180,183,184,186,187,182]):
  i,s=divmod(j,2)
  a=98.35+i*1.5+s*.5
  h=98.09+i*1.5+s
  b=63.9-i*1.2-s*.4
  x=93.55-i*.7
  x=93.35+(3-i)*.0
  y=b+(.15 if s==0 else -.15)
  # offset via on alternating rows
  x+=.45*s
  line(n,0,(h,71.34),(h,69.55),(a,69.55-abs(h-a)),(a,66.91))
  t=66.15-i*.55-.06*s
  line(n,0,(a,66.91),(a,t),(a-t+y,y),(x,y))
  via(n,x,y)
  line(n,1,(x,y),(x-.3,y),(x-.45,b),(92.21,b))
def ether():
 for n,a,b in [(104,32.58,33.12298),(11,33.6,33.62298),(102,34.62,34.62298),(14,35.64,35.12298),(103,36.66,37.19798),(13,37.68,37.69798),(101,38.7,38.69798),(12,39.72,39.19798)]:
  v=b+(-.11 if n>100 else .11)
  line(n,0,(98.212,a),(99.4,a),(99.4+abs(a-v),v),(100.15,v))
  via(n,100.15,v)
  line(n,1,(100.15,v),(100.45,v),(100.56,b),(101.93,b))
 def e(n,a,x,t,*pts):
  line(n,1,(101.93,a),(x,a),(x+t-a,t),*pts)
 # rightmost approach
 e(104,33.12298,118,45.52298,(130.4,46.7),(130,47.1),(129.29,47.1))
 e(11,33.62298,117.94,45.68298,(130,46.4),(129.7,46.7),(129.29,46.7))
 e(102,34.62298,116.3,45.82298,(127.5,47.45),(127.95,47.9),(129.29,47.9))
 e(14,35.12298,116.24,45.98298,(127.1,47.65),(127.75,48.3),(129.29,48.3))
 # crossover on one lane
 e(103,37.19798,110.57,46.7,(122.5,46.7))
 e(13,37.69798,110.51,47.1,(121.5,47.1))
 via(13,121.5,47.1)
 line(13,0,(121.5,47.1),(122.3,47.1),(123.1,46.3))
 via(13,123.1,46.3)
 line(13,1,(123.1,46.3),(123.5,46.7),(126.21,46.7))
 line(103,1,(122.5,46.7),(122.9,47.1),(126.21,47.1))
 e(101,38.69798,109.95,47.9,(126.21,47.9))
 e(12,39.19798,109.89,48.3,(126.21,48.3))
def pcie():
 for j,n in enumerate([152,150,153,146]):
  i,s=divmod(j,2)
  x=114.35+i*1.5+s*.5
  y=26.95
  vx=x+(2*s-1)*.1
  line(n,0,(x,25.45),(x,26.5),(vx,26.6),(vx,y))
  via(n,vx,y)
  b=49.1+i*1.2+s*.4
  u=93.15+s*.55
  v=b
  via(n,u,v)
  line(n,1,(u,v),(92.21,b))
  shift=v+u-(vx+y)
  line(n,3,(vx,y),(vx,y+.45),(vx-.25,y+.70),(vx-.25,y+.25+shift),(u,v),w=.14)
 # clk
 for n,x,b,u in [(154,117.35,48.3,93.7),(151,117.85,47.9,93.15)]:
  s=n==151
  v=26.85+.7*s
  line(n,0,(x,25.45),(x,v))
  via(n,x,v)
  via(n,u,b)
  line(n,1,(u,b),(92.21,b))
  line(n,2,(x,v),(u+x+v-u-b,b),(u,b),w=.14)
def make():
 lines.clear()
 dphy();hdmi();ether();pcie()
 Path("fixed.txt").write_text('\n'.join(lines)+'\n')
if __name__=='__main__':
 make()
 gen(lines,[])
 a=check('fixed')
