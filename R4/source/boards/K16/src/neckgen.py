from pathlib import Path
s=Path('widen.py').read_text()
s=s[:s.index(' opts=')]+'''
 opts=[.508,.4572,.4064,.3429,.3048,.254,.2286,.2032,.1778,.1524,.127]
 with open(out,'w')as f:
  for s,e in tracks:
   length=abs(e.b-e.a)
   width=pref(e.n)
   if e.z>1 or length<2.4 or e.r*2>=width-.02 or e.n not in rf|power:
    print(s,file=f)
    continue
   nearby={t for cell in e.cells() for t in bins[cell] if t.n!=e.n and t.z in (3,e.z) and seg(e.a,e.b,t.a,t.b)-t.r-t.c<=width/2+.005}
   steps=math.ceil(length/.23)
   ps=[e.a+(e.b-e.a)*i/steps for i in range(steps+1)]
   ws=[]
   for a,b in zip(ps,ps[1:]):
    limit=min([width]+[2*(seg(a,b,t.a,t.b)-t.r-t.c-.0015) for t in nearby])
    ws.append(max([e.r*2]+[w for w in opts if w<limit+.00001]))
   dp=[(0,[])]
   for i in range(1,steps+1):
    best=(-1e6,[])
    w=width
    for j in reversed(range(i)):
     w=min(w,ws[j])
     if i-j<3:continue
     v=dp[j][0]+(i-j)*length/steps*w/width-(.40 if j else 0)
     if v>best[0]:best=v,dp[j][1]+[(ps[j],ps[i],w)]
    dp.append(best)
   for a,b,w in dp[-1][1]:print(e.n,e.z,*[round(i,6) for i in (a.real,a.imag,b.real,b.imag,w)],file=f)
 Path(out+'.plane').touch()
if __name__=='__main__':expand(sys.argv[1],sys.argv[2]);verify(sys.argv[2])
'''
Path('neck.py').write_text(s)
