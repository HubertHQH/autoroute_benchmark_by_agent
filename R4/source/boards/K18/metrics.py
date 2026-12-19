import collections,math,sys
net={int(x.split()[0]):x.split()[-1] for x in open('pads.txt')}
def analyze(f):
 d=collections.defaultdict(lambda:[0,0.,0,collections.Counter()])
 for line in open(f):
  t=line.split();n,l=map(int,t[:2]);a=d[n]
  if l<0:a[0]+=1
  else:
   x,y,u,v=map(float,t[2:6]);length=math.hypot(x-u,y-v)
   a[1]+=length;a[2]+=1;a[3][l]+=round(length,2)
 return d
if __name__=='__main__':
 d=analyze(sys.argv[1])
 print(len(d),sum(v[0] for v in d.values()),sum(v[1] for v in d.values()))
 for n,(c,s,t,l) in sorted(d.items()):
  if n in {5,6,7,38,42,55,66,224,273,459,460,461,463,465,493,498,550,602,641} or 44<=n<=51 or 332<=n<=353 or 519<=n<=527 or 648<=n<=651 or 663<=n<=670 or s>70:
   print(n,net[n],c,round(s,2),t,' '.join(f'{z}={x:.1f}' for z,x in l.items()))
