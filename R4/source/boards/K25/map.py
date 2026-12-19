from audit import *
R=list(read(sys.argv[1]))
x0,y0,l=map(float,sys.argv[2:5])
chars='123456789ABCDEFGHJKLMNPQRSTUVWXYZabcdefgijklmnpqrstuvwxyz'
g=[['.']*112 for _ in range(80)]
def ij(p):return round(p%W-(x0-114)*20),round(p%S//W-(y0-79)*20)
used={}
for i,(n,ps,hs) in enumerate(R):
 for p in ps+hs:
  x,y=ij(p)
  if x<0 or y<0 or x>=len(g[0]) or y>=len(g) or p//S!=l and p not in hs:continue
  if i not in used:used[i]=chars[len(used)]
  g[y][x]=used[i] if p not in hs else '*'
for n,r,k,L,x,y,w,h,s,d,*_ in json.load(open('pads.json')):
 u,v=round((x-x0)*20),round((y-y0)*20)
 if L==l and 0<=u<112 and 0<=v<len(g):g[v][u]='@'
for i,row in enumerate(g):
 print('%6.2f '%(y0+i*.05)+''.join(row))
print(' '.join(v+':'+str(i)+' '+N[R[i][0]] for i,v in used.items()))
