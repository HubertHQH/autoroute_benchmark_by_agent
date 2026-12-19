from evolve import *
def custom(n,grid,seed):
 d=root/('K%02d'%n)
 r=config(d,'custom'+str(seed),grid)
 change(d,r,None)
 p=r/'geometry.txt'
 rows=p.read_text().splitlines()
 fmt=load(r/'profile.json')
 if n==13:
  rows.append('P 0 1 97.00056 100.036655 6.395886 5.600172 0 0 0 0 0')
  assert rows[1].startswith('1 ')
  rows[1]='2 0 0'
  rows.insert(3,'0.138 0.125 0.45 0.2')
  names=load(d/'geometry.json')['names']
  for i,row in enumerate(rows):
   if row.startswith('N '):
    data=row.split();key=data[1]
    if 'LTPI' in names[key]:
     fmt['table'][key][0]=.138;data[4]='1';rows[i]=' '.join(data)
 if n==15:
  rows+=(d/'holes.txt').read_text().splitlines()
 p.write_text('\n'.join(rows)+'\n');dump(r/'profile.json',fmt)
 stamp=now();t=time.perf_counter()
 with p.open('rb') as i,(r/'search.log').open('wb') as o:
  subprocess.run([root/'deep.exe','55',str(seed)],cwd=r,stdin=i,stderr=o,check=True,timeout=150)
 stages=(r/'search.log').read_text().splitlines()
 dump(r/'route.json',dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=stages,exe='deep.exe',code=sha(root/'deep.cpp')))
 print(n,seed,stages[-1],flush=True)
 return int(stages[-1].split()[3]),r
for n,grids in [(13,[.08,.09,.075]),(15,[.08,.07,.075])]:
 best=999
 for i,grid in enumerate(grids):
  score,r=custom(n,grid,62+i)
  if score<best:best=score;winner=r
  if not score:break
 finish(winner)
