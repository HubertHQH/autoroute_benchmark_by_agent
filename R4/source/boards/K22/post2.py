from edgefix import edgefix
from rails import *
import subprocess
def desired(n,l,x,y,u,v,w):
 if l<0:return w
 c=classes[n];name=nets[n];outer=l in (0,11)
 if n in [11,38,595,596,597,78,66]:return .8 if n!=11 else .62
 if 'SEN' in name or n in [75,63,225,67,36]:return .13
 if n==1:return .24
 if name.endswith('_local') or n in [227,200,206,188,199,226,187,201,41]:return .38
 if c=='Supply' or n in [2,6,8,42]:return .28
 if 'DQ' in c:
  if 'diff' in c:return .26 if outer else .13
  return .38 if outer else .148
 if 'PCIe' in c:return .22 if outer else .1
 if '100Ohm' in c:return .16 if outer else .1
 if '90Ohm' in c:return .20 if outer else .1
 if '50Ohm' in c:return .256 if outer else .1
 return .12
def cleanup(routes):
 seen=set()
 final=[]
 for n,l,x,y,u,v,w in routes:
  key=n,l,tuple(sorted(((x,y),(u,v))))
  if key in seen:continue
  seen.add(key)
  if n==11 and l==11 and y>=208.29 and v==209 and abs(x-u)>.5:continue
  if n==11 and l==11 and x==116.575 and y==209 and v==205.5:y=208.3
  if l>=0 and hypot(u-x,v-y)<.081 and any(q[2]==n and hypot(x-q[5],y-q[6])<.09 and min(q[7],q[8])>.32 for q in p):continue
  final.append([n,l,x,y,u,v,w])
 return final
def tail(d):
 for i,j in [(78,80),(82,90),(84,92),(86,97),(88,94)]:
  for a,sign in [(i,1),(j,-1)]:
   n=d[a][0][0]
   src=next(q for q in p if q[2]==n and q[0]=='J9')
   cap=next(q for q in p if q[2]==n and q[0].startswith('C'))
   X,Y=cap[5:7];x=src[5]
   u=x+sign*.31
   pts=[(x,209.),(x,208.59),(u,208.28),(u,206+abs(X-u)),(X,206),(X,Y)]
   d[a]=[[n,11,s,t,b,c,.22] for (s,t),(b,c) in zip(pts,pts[1:])]
def grow(a):
 makegeo([])
 g=open('geom').readlines()
 with open('sizes','w') as f:
  print(len(g),file=f);f.writelines(g)
  for r in a:print(*r,max(r[-1],desired(*r)),.2 if classes[r[0]]=='12V' else .1,file=f)
 subprocess.run(['./size.exe'],check=True)
 return results('sized')
def post(key,path='tuned',save=True):
 d=results(path);tail(d)
 a=cleanup(edgefix(d,json.load(open('base.json')))+[row for value in d.values() for row in value])
 json.dump(a,open(key+'thin.json','w'))
 b=grow(a)
 widths=Counter();l=0;routes=[];ids=[]
 for i,t in b.items():
  for r in t:
   n,z,x,y,u,v,w=r
   widths[w]+=round(hypot(x-u,y-v),3)
   l+=hypot(x-u,y-v);routes.append(r);ids.append(i)
 print(len(a),len(routes),l,sorted((w,round(v))for w,v in widths.items()))
 if save:writeboard(key,routes,ids,power())
 return routes,ids
if __name__=='__main__':post(sys.argv[1])
