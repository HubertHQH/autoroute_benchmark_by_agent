from wide import *
def reduce_grid(path):
 # Break at all T nodes, pad centers and vias. Use the union of collinear edges.
 vertices=defaultdict(set);via_sites=defaultdict(set)
 items=list(merge(path))
 for n,i,j,z,w in items:
  if z<0:via_sites[n].add(i)
  else:vertices[n,z].update((i,j))
 for t in open('pads'):
  n,l,x,y=t.split()[:4]
  p=round((float(x)-107.5)*20)+1601*round((float(y)-81.2)*20)
  if l=='2':via_sites[int(n)].add(p)
  else:vertices[int(n),int(l)].add(p)
 for n,i,j,z,w in items:
  if z<0:yield [n,i,j,z,w];continue
  d=(j-i)//max(abs(j%1601-i%1601),j//1601-i//1601)
  a=i
  for k in range(i+d,j,d):
   if k in vertices[n,z] or k in via_sites[n]:
    yield [n,a,k,z,w];a=k
  yield [n,a,j,z,w]
def check_leaves(items):
 # Identify mechanical overshoots at merged junctions.
 deg=Counter();vias=set();pads=set()
 for n,i,j,z,w in items:
  if z<0:vias.add((n,i))
  else:
   deg[n,i,z]+=1;deg[n,j,z]+=1
 for t in open('pads'):
  n,l,x,y,*other=t.split()
  p=round((float(x)-107.5)*20)+1601*round((float(y)-81.2)*20)
  if l=='2':vias.add((int(n),p))
  else:pads.add((int(n),p,int(l)))
 for (n,i,z),c in deg.items():
  if c==1 and (n,i,z) not in pads and (n,i) not in vias:print('leaf',n,xy(i),z)
if __name__=='__main__':
 t=list(reduce_grid(sys.argv[1]))
 check_leaves(t);write(wide(t),sys.argv[2])
