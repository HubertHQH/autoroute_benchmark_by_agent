from fine import *
def around(f,box,exclude=(),layer=1):
 B=Board(f)
 x,y,u,v=box
 for l in B.lines:
  if l[3]!=2 and l[3]!=layer or l[0] in exclude:continue
  a,b,c,d=axis(l)
  if min(a,c)>u or min(b,d)>v or max(a,c)<x or max(b,d)<y:continue
  if not (x<=a<=u and y<=b<=v or x<=c<=u and y<=d<=v or any(sd((a,b,c,d),edge)<.001 for edge in [(x,y,u,y),(x,y,x,v),(u,y,u,v),(x,v,u,v)])):continue
  print(l[0],*(axis(l) if l[3]!=2 else l[1:3]),l[-2],l[-1])
if __name__=='__main__':around(sys.argv[1],[float(x) for x in sys.argv[2:6]],layer=int(sys.argv[6]))
