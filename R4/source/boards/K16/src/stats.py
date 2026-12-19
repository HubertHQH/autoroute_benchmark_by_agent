from extract import *
import sys
def breakdown(fn):
 ns=collections.defaultdict(lambda:[0,0,0,0,0])
 for s in open(fn):
  n,z,a,b,c,d,*wt=map(float,s.split())
  row=ns[int(n)];row[3]+=z==3;row[4]+=1
  if z!=3:row[int(z)]+=math.hypot(a-c,b-d)
 return ns
if __name__=='__main__':
 ns=breakdown(sys.argv[1])
 for pred in (lambda n:True,lambda n:n==192,lambda n:n in (218,219),lambda n:n in (159,161,114,115,315),lambda n:221<=n<=278 or n in (39,40,41,206,216,314)):
  print([round(sum(row[i] for n,row in ns.items() if pred(n)),2) for i in range(5)])
 for n,row in sorted(ns.items(),key=lambda t:-sum(t[1][:3]))[:28]:print(n,nets[n],*(round(v,1) for v in row))
