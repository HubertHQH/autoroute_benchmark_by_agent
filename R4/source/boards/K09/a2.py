from fixed import *
def base():
 T=rf()+[t for t in initial() if t[0]>=27]
 pins={p[-1]:p[:2] for a in P.values() for p in a}
 def path(n,*pts,w=.254,l=0):
  Q=[pins[a] if type(a)==str else a for a in pts]
  for a,b in zip(Q,Q[1:]):
   if math.dist(a,b)>.00001:T.append((n,l,w,*a,*b))
 def via(n,a):
  T.append((n,4,.6858,*a,*a))
 def power(x,y,*ps,l=0):
  via(2,(x,y))
  for ref in ps:
   a,b=pins[ref]
   dx=x-a;dy=y-b
   if abs(dx)>abs(dy):
    if abs(dy)<.135:b=y
    path(2,(a,b),(x-math.copysign(abs(y-b),dx),b),(x,y),l=l)
   else:
    if abs(dx)<.135:a=x
    path(2,(a,b),(a,y-math.copysign(abs(x-a),dy)),(x,y),l=l)
 for n in (28,30,31,32,35,37,38,39):
  x,y=P[n][0][:2]
  X=61.67 if x<65 else 178.33
  Y=round((y+P[n][1][1])/2,4)
  path(n,(x,Y),(X,Y),w=.1778);via(n,(X,Y))
 for n in (29,33,36,40):
  for x,y,*a in P[n][:4]:
   X=65.2 if x<66 else 174.8
   path(n,(x,y),(X,y),w=.1778);via(n,(X,y))
 for x,X in [(62.463,61.813),(177.537,178.187)]:
  path(2,(x,167.05),(X,167.7));via(2,(X,167.7))
 power(115.1,128.975619,'C23.2','U6.5')
 power(115.1,123.975619,'C28.2','U7.5')
 power(115,133.975619,'C33.2','U16.5')
 power(118.336777,127.5,'U6.3')
 power(118.336777,122.5,'U7.3')
 power(125.5,110.2096,'U8.5','C24.2')
 power(136.7,108.8278,'U9.5','C29.2')
 power(127.95504,115.7,'C25.2','U10.5')
 power(127.83312,121.9,'C26.2','U12.5')
 power(128.65,129.1,'C27.2','U14.5')
 power(132.05968,115.8,'C30.2','U11.5')
 power(132.0546,121.9,'C31.2','U13.5')
 power(132.65,129.0,'C32.2','U15.5')
 path(2,(132.56,129.98196),(132.56,131.38912))
 path(2,(133.725,131.075),(133.41088,131.38912),(132.57276,131.38912))
 power(141,124.925,'C35.2','U5.20')
 power(142.35,128.79324,'R11.2')
 power(131.50596,132.9,'R10.2')
 power(130.738,140.5,'R9.1')
 power(116.574777,137.475619,'R16.2')
 power(125.5,124.238,'R13.2')
 power(137.938,122.7,'R15.2')
 power(136.532,106.8236,'R14.2')
 power(132.532,106.8236,'R12.2')
 power(142.562,168.6,'R8.1')
 power(133.238,167.1,'R7.1')
 power(123.55,125.2,'TP15.1',l=1)
 def gnd(f,x,y,other=None):
  a,b=pins[f]
  if other:path(1,f,other)
  if abs(a-x)<.1:a=x
  if abs(b-y)<.1:b=y
  if abs(x-a)>abs(y-b):path(1,(a,b),(x-math.copysign(abs(y-b),x-a),b),(x,y))
  else:path(1,(a,b),(a,y-math.copysign(abs(x-a),y-b)),(x,y))
  via(1,(x,y))
 gnd('U6.2',119.45,129)
 gnd('U7.2',119.45,124)
 gnd('U8.3',128.7,108.05)
 gnd('U9.3',133.6,111)
 gnd('U10.3',127.3,111.25,'U10.2')
 gnd('U11.3',131.4,111.25,'U11.2')
 gnd('U12.3',126.35,118.6,'U12.2')
 gnd('U13.3',130.55,118.6,'U13.2')
 gnd('U14.3',127.35,125.15)
 gnd('U15.3',131.35,125.15)
 gnd('U16.2',119.45,134,'U16.3')
 gnd('U4.8',139.4,136.925)
 gnd('U5.10',149.1,119.075)
 for i in [23,28,33]:
  a,b=pins[f'C{i}.1'];gnd(f'C{i}.1',a,b+(.85 if i!=28 else -.85))
 for i in [24,25,26,27,29,30,31,32,34,35]:
  a,b=pins[f'C{i}.1']
  if i==34:path(1,'C34.1',(131.50596,129.98196));continue
  if i==29:gnd('C29.1',138.7,b)
  elif i==24:gnd('C24.1',a-.85,b)
  else:gnd(f'C{i}.1',a+(.85 if i in (31,35) else -.85),b)
 return T
if __name__=='__main__':check(base(),'fans')
