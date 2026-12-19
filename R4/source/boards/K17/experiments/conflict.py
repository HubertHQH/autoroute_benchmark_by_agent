import sys,math
from length import *
S=1601*981
r=[tuple(map(int,l.split())) for l in open(sys.argv[1]+'.snap')]
for n,a,b,h,k,*p in r:
 if not h:continue
 m={}
 for i in p:
  x,y=xy(i%S)
  for dy in range(-10,11):
   for dx in range(-10,11):
    for z in range(7):
     if z!=6 and i//S not in (6,z):continue
     d=math.hypot(dx,dy)*.05-(.2 if i//S==6 else .05)-(.2 if z==6 else .05)
     if d<.0889 and m.get(j:=i%S+dx+dy*1601+S*z,[99])[0]>d:m[j]=(d,x,y,i//S)
 print(n,a,b)
 for u,c,e,hh,t,*q in r:
  if n==u:continue
  f=min([(m[j],xy(j%S),j//S) for j in q if j in m],default=None)
  if f:print(' vs ',u,c,e,f)
