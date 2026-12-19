from pathlib import Path
s=Path('finish.py').read_text()
block=""" # Optimize tiny SMD terminations using two 45-degree compatible segments
 for j,line in enumerate(lines[:]):
  if not line or not lines[j]:continue
  n,l,a,b=line
  if l or len(ends[n,l,b])!=1 or (n,b) in via or len(ends[n,l,a])!=2 or (n,a) in via:continue
  k=next(iter(ends[n,l,a]-{j}));z=other(k,a)
  if not off(a,b) and dot(units(a,b),units(a,z))<=0:continue
  targets=[v for (m,h),v in terms.items() if m==n and math.dist(v,b)<.101]
  if not targets:continue
  t=targets[0];opts=[]
  for rad in [0,.03,.065,.08,.09,.096,.0985]:
   for i in range(48 if rad else 1):
    r=addp(t,(math.cos(i*math.pi/24),math.sin(i*math.pi/24)),rad)
    dx,dy=dirs(z,r)
    h=min(abs(dx),abs(dy))
    v=math.copysign(h,dx),math.copysign(h,dy)
    for p in (addp(z,v,1),addp(r,v,-1)):
     d1,d2=math.dist(z,p),math.dist(p,r)
     if min(d1,d2)<.036:continue
     if (n,z) not in via and any(dot(units(z,p),units(z,other(m,z)))>0 for m in ends[n,l,z] if m!=k):continue
     if not clear(n,l,p,r) or not clear(n,l,z,p):continue
     opts.append((rad*3+d1+d2+max(0,.09-min(d1,d2))*3,p,r))
  if opts:
   _,p,r=min(opts)
   erase(j);erase(k);insert(n,l,z,p);insert(n,l,p,r);count['tip']+=1
"""
s=s.replace(' print(count)',block+' print(count)')
Path('finish2.py').write_text(s)
