from raw import *
import math
x0=60;y0=97;w=148;h=100;r=12
a=[[' ']*w for _ in range(h)]
def mark(x,y,c,d=0):
 for j in range(max(0,y-d),min(h,y+d+1)):
  for i in range(max(0,x-d),min(w,x+d+1)):
   if (j-y)**2+(i-x)**2<=d*d:a[j][i]=c
def ptm(x,y):
 return round((x-x0)*r),round((y-y0)*r)
for l in open('pads.txt'):
 p=l.split()
 if int(p[1])&1:
  x,y=ptm(*map(float,p[3:5]));u,v=ptm(*map(float,p[5:7]))
  for i in range(x,u+1):
   for j in range(y,v+1):mark(i,j,{'1':'G','761':'O','766':'F'}.get(p[0],'#'))
for n,i,j,v in read(sys.argv[1]):
 if i in [624,967,604,439,2665]:continue
 for p in v:
  x,y,z=pt(p);x,y=ptm(x/R+29,y/R+68)
  if z==0:mark(x,y,'~' if n==1 else '*')
  if z==6:mark(x,y,'@',3)
for j,row in enumerate(a):print('%6.2f'%(y0+j/r),''.join(row))
