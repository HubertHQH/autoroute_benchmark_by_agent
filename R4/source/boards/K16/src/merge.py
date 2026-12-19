from widen import *
def merge(fn,out):
 lines=collections.defaultdict(list)
 avoid=[]
 for s in Path(fn).read_text().splitlines():
  n,z,a,b,c,d,*w=map(float,s.split())
  if z==3 or w:avoid.append(s);continue
  a,b,c,d=[round(x*100) for x in (a,b,c,d)]
  if (a,b)>(c,d):a,b,c,d=c,d,a,b
  k=2 if a==c else (d-b)//(c-a)
  r=a if k==2 else b-k*a
  lines[int(n),int(z),k,r].append((b if k==2 else a,d if k==2 else c))
 with open(out,'w') as f:
  for s in dict.fromkeys(avoid):print(s,file=f)
  for (n,z,k,r),spans in lines.items():
   spans.sort()
   slots=[]
   for a,b in spans:
    if slots and a<=slots[-1][1]:slots[-1][1]=max(b,slots[-1][1])
    else:slots.append([a,b])
   for a,b in slots:
    pts=(r,a,r,b) if k==2 else (a,r+k*a,b,r+k*b)
    print(n,z,*(x/100 for x in pts),file=f)
if __name__=='__main__':
 merge(sys.argv[1],'merged');expand('merged',sys.argv[2]);verify(sys.argv[2])
