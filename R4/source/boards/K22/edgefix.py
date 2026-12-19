def edgefix(d,base):
 for i,viaX,viaY in [(367,131.39,207.1),(368,145.8,207.25)]:
  rows=d[i];n=rows[0][0];x,y=rows[-1][4:6]
  off=next(k for k in reversed(range(len(rows))) if rows[k][1]==-1)
  x0,y0=rows[off-1][2:4]
  dx=min(viaY-y0,viaX-x0)
  dx2=x-viaX
  d[i]=rows[:off-1]+[[n,6,x0,y0,x0+dx,y0+dx,.1],[n,6,x0+dx,y0+dx,viaX,viaY,.1],[n,-1,viaX,viaY,viaX,viaY,.45],[n,0,viaX,viaY,x,viaY+dx2,.1],[n,0,x,viaY+dx2,x,y,.1]]
 out=[]
 for r in base:
  n,l,x,y,u,v,w=r
  if n==1 and y==209 and l==0 and int(x) in (128,131,136,137,140,141,144):
   shift=.22 if int(x) in (137,141) else -.22
   out.extend([[n,0,x,y,x,208.35,w],[n,0,x,208.35,x+shift,208.13,w],[1,-1,x+shift,208.13,x+shift,208.13,.45]])
  elif not (n==1 and l==-1 and y==207.94 and int(x) in (128,131,136,137,140,141,144)):out.append(r)
 return out
