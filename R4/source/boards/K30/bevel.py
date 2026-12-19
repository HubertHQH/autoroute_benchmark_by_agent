from pathlib import Path
s=Path('polish.py').read_text()
s=s.replace('if math.dist(a,b)<=math.dist(a,q)+.01 or math.dist(a,c)<=math.dist(a,p)+.01:continue','''if math.dist(a,b)<math.dist(a,q)-.001 or math.dist(a,c)<math.dist(a,p)-.001:
    step*=.5
    p=addp(a,vs[j],step)
    q=addp(a,vs[i],t*.5)
    if math.dist(a,b)<math.dist(a,q)-.001 or math.dist(a,c)<math.dist(a,p)-.001:continue''')
s=s.replace('if l<0:via.add((n,a))','if a==b:raise ValueError((a,b))\n  if l<0:via.add((n,a))').replace('if a==b:raise ValueError((a,b))','if a==b and l>=0:raise ValueError((a,b))')
s=s.replace('erase(ed[j]);erase(ed[i]);insert(n,l,a,q);insert(n,l,q,b);insert(n,l,p,q);insert(n,l,p,c)','''erase(ed[j]);erase(ed[i]);insert(n,l,a,q);insert(n,l,p,q)
   if p!=c:insert(n,l,p,c)
   if q!=b:insert(n,l,q,b)''')
s=s.replace(' print(count)',''' for key in list(ends):
  n,l,a=key;ed=sorted(ends[key])
  if len(ed)!=2 or (n,a) in via:continue
  i,j=ed
  b=other(i,a);c=other(j,a)
  if off(a,b) or off(a,c):continue
  d=units(a,b);e=units(a,c);ang=dot(d,e)
  if ang<0:continue
  if any(n==geo[-t-1][0] and math.dist(geo[-t-1][1:3],a)<.6 for u in cells(a,a,.7) for t in index[u] if t<0):continue
  for step in [.4,.2,.15]:
   if ang==0:
    p=addp(a,d,step);q=addp(a,e,step)
   else:
    if dot(d,d)<dot(e,e):p=addp(a,d,step);q=addp(a,e,step)
    else:q=addp(a,e,step);p=addp(a,d,step)
   if math.dist(a,b)<math.dist(a,p)+.09 or math.dist(a,c)<math.dist(a,q)+.09:continue
   if not clear(n,l,p,q):continue
   if math.dist(p,q)<.13:continue
   erase(i);erase(j);insert(n,l,b,p);insert(n,l,p,q);insert(n,l,q,c);count['chamfer']+=1;break
 for key in list(ends):
  n,l,a=key;ed=sorted(ends[key])
  if len(ed)!=2 or (n,a) in via:continue
  i,j=ed;b=other(i,a);c=other(j,a)
  if units(a,b)==units(c,a) and b!=c:
   erase(i);erase(j);insert(n,l,b,c);count['collinear']+=1
 print(count)''')
Path('finish.py').write_text(s)
