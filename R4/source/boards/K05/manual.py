from base import *
import math
fixed=[]
def line(n,pts,w=.125,z=0):
 length=0
 for (x,y),(u,v) in zip(pts,pts[1:]):
  assert min(abs(x-u),abs(y-v),abs(abs(x-u)-abs(y-v)))<1e-6,(x,y,u,v)
  fixed.append([n,x,y,u,v,z,w])
  length+=math.hypot(x-u,y-v)
 return length
def via(n,x,y,w=.35):
 fixed.append([n,x,y,x,y,-1,w])
def usbpaths():
 a=line(34,[(124.34,104.23),(126.46,104.23),(127.2025,104.9725),(129.9,104.9725),(131.4725,103.4),(137.05,103.4),(138.28,104.63),(138.28,105.6925)])
 b=line(37,[(124.34,105.73),(126.48,105.73),(127.383125,106.633125),(128.161875,106.633125),(129.3225,105.4725),(129.91,105.4725),(131.6325,103.75),(136.89,103.75),(137.88,104.74),(137.88,105.6925)])
 print('USB trunk',a,b,a-b)
 line(34,[(125.405,105.23),(124.64,105.23),(124.34,104.93),(124.34,104.23)])
 line(37,[(125.405,104.73),(126.18,104.73),(126.48,105.03),(126.48,105.73)])
 for n,y,t in [(34,104.23,103.78),(37,105.73,106.18)]:
  via(n,124.34,y)
  line(n,[(124.34,y),(122.85,y),(122.4,t)],z=1)
usbpaths()
def save():
 with open('fixed','w') as f:
  for a in fixed:print(*a,file=f)
if __name__=='__main__':
 save()
 check(build(fixed,''),'manual')


