from collections import Counter,defaultdict
import math,sys
names={int(a):b for a,b in (l.rstrip().split(" ",1) for l in open("nets") if l.strip()!="0")}
def xy(i):return (107.5+(i%1601)*.05,81.2+i//1601*.05)
def dist(a,b):return math.dist(xy(a),xy(b))
if __name__=='__main__':
 c=Counter()
 v=Counter()
 ll=defaultdict(Counter)
 for l in open(sys.argv[1]):
  n,i,j,z,*w=map(int,l.split())
  if z<0:v[n]+=1
  else:
   q=dist(i,j)
   ll[n][z]+=q
   c[n]+=q
 print('total',sum(c.values()),sum(v.values()),[round(sum(cl[l] for cl in ll.values())) for l in range(6)])
 for n,len_ in c.most_common(40):
  print(n,names[n],round(len_,1),v[n],[round(ll[n][l]) for l in range(6)])
