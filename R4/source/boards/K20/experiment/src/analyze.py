from netstats import *
def analyze(file):
 counter=collections.Counter()
 cnt=collections.Counter()
 pads=[l.split() for l in open('pad')]
 wcnt=collections.Counter()
 for l in open(file):
  n,x,y,a,X,Y,b,w=l.split()
  if a!=b:
   k='free'
   for m,u,v,rx,ry,c,s,g,h,ref,num in pads:
    if n!=m or s=='3':continue
    dx,dy=abs(float(x)-float(u)),abs(float(y)-float(v))
    d=math.hypot(dx,dy)-float(rx) if c=='1' else math.hypot(max(0,dx-float(rx)),max(0,dy-float(ry)))
    if d<.1:k=ref if ref in ['U1','U2','U3','U5','U17','U14'] else ('passive' if ref.startswith(('C','R')) else 'other')
   counter[k]+=1
   if k!='free':cnt[n]+=1
  else:wcnt[w]+=math.hypot(float(x)-float(X),float(y)-float(Y))
 print(counter,cnt.most_common(10))
 print(wcnt)
if __name__=='__main__':analyze(sys.argv[1])
