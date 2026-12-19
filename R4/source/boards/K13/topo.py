from build import *
for i,n in enumerate(nets):
 a=[f'{ref}.{pin}@{x:g},{y:g}'+('b' if ll[0]==2 else '') for ref,pin,net,x,y,w,h,t,s,ll,*_ in pads if ll and net==n]
 if len(a)>1 and i and i!=219:print(i,n.split('/')[-1],' '.join(a))
