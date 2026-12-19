from round2 import *
def run(n,grid,seed,budget,kind='polish'):
 d=root/('K%02d'%n);r=config(d,kind+str(seed),grid)
 if not (r/'route.json').exists():
  t=time.perf_counter();stamp=now()
  with (r/'geometry.txt').open('rb') as fp,(r/'search.log').open('wb') as log:
   subprocess.run([root/'deep.exe',str(budget),str(seed)],cwd=r,stdin=fp,stderr=log,check=True,timeout=budget+180)
  dump(r/'route.json',dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=(r/'search.log').read_text().splitlines(),exe='deep.exe',code=sha(root/'deep.cpp')))
 score=int(load(r/'route.json')['stages'][-1].split()[3]);print(n,r.name,score,flush=True)
 return score,r
def sweep(n,grids,maxsec,kind='polish'):
 best=5000
 for i,grid in enumerate(grids):
  score,r=run(n,grid,41+i,maxsec,kind)
  if score<best:best=score;winner=r
  if best==0:break
 finish(winner)
if __name__=='__main__':
 sweep(3,[.127,.08],8,'standardP')
 sweep(4,[.127,.14,.1,.127,.127,.15,.1,.127,.127,.1],9)
 sweep(9,[.0953,.08,.0762,.065,.1],10)
 sweep(11,[.08,.0789,.065,.1,.09],12)
 sweep(6,[.1,.125,.08,.0625],10)
 sweep(10,[.1,.08,.12,.125],10)
 sweep(12,[.08,.05],50)
