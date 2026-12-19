from extract import *
import sys
S=1220*770
def xy(u):return (round(59.05+u%1220/10,2),round(99+u%S//1220/10,2))
def grid(x,y):return round((x-59.05)*10)+1220*round((y-99)*10)
def routes(file):return [list(map(int,s.split())) for s in open(file+'.paths')]
def comp(file,n):
 paths=routes(file)
 father={};via=set();edges=set();nodes=set()
 def find(u):
  v=u
  while v in father:v=father[v]
  if u!=v:father[u]=v
  return v
 def join(a,b):
  a,b=find(a),find(b)
  if a!=b:father[b]=a
 for nn,i,j,k,*path in paths:
  if n!=nn:continue
  for a,b in zip(path,path[1:]):
   if a%S==b%S:via.add(a%S)
   elif a<S and b<S:
    join(a,b)
    edges.add(tuple(sorted((a,b))))
  nodes.update(u for u in path if u<S)
 groups=collections.defaultdict(list)
 for u in via:groups[find(u)].append(xy(u))
 for p in pads:
  if p[0]==n:
   u=grid(p[1],p[2])
   groups[find(u)].append(p[-1])
 for k,l in groups.items():
  if sum(isinstance(u,tuple) for u in l)>1:print(n,*l)
 return groups
if __name__=='__main__':
 for n in [192,218,219]:comp(sys.argv[1],n)
