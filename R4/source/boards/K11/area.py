from stats import *
def area(f,left,top,right,bottom,exclude=()):
 for i,p in enumerate(pads):
  n,x,y,z,w,h=p[:6]
  if n in exclude:continue
  if x+w/2>=left and x-w/2<=right and y+h/2>=top and y-h/2<=bottom:print(i,p[-1],n, x,y,w,h)
 for n,x,y,z,u,v,w,a,b in tracks(f):
  if n in exclude or z==1:continue
  if z==2:u=x;v=y
  if max(x,u)>=left and min(x,u)<=right and max(y,v)>=top and min(y,v)<=bottom:print(n,x,y,u,v,a,b)
if __name__=='__main__':area(sys.argv[1],*map(float,sys.argv[2:6]),list(map(int,sys.argv[6:])))
