from deep import *
def change(d,r,thin):
 fmt=load(r/'profile.json')
 rows=(r/'geometry.txt').read_text().splitlines()
 L=int(rows[0].split()[0]);nr=int(rows[1].split()[0])
 if thin:
  cfg=load(d/'rules.json')
  for n,v in fmt['table'].items():v[0]=max(cfg['minima']['w'],thin)
  for idx in range(2,nr+2):
   p=rows[idx].split();p[0]=str(max(cfg['minima']['w'],thin));rows[idx]=' '.join(p)
 for j,s in enumerate(rows):
  if s.startswith('P '):
   p=s.split()
   if float(p[9])>0 and p[1]=='0':
    p[2]=str((1<<L)-1);rows[j]=' '.join(p)
 rows+= (d/'obstacles.txt').read_text().splitlines()
 (r/'geometry.txt').write_text('\n'.join(rows)+'\n')
 dump(r/'profile.json',fmt)
def alt(n,kind,grid,seed,budget,engine='polish',thin=None):
 d=root/('K%02d'%n);r=d/kind
 if not (r/'route.json').exists():
  r=config(d,kind,grid);change(d,r,thin)
  t=time.perf_counter();stamp=now()
  exe=engine+'.exe'
  with (r/'geometry.txt').open('rb') as fp,(r/'search.log').open('wb') as log:
   subprocess.run([root/exe,str(budget),str(seed)],cwd=r,stdin=fp,stderr=log,check=True,timeout=budget+180)
  dump(r/'route.json',dict(start=stamp,seconds=time.perf_counter()-t,end=now(),stages=(r/'search.log').read_text().splitlines(),exe=exe,code=sha(root/(engine+'.cpp' if engine!='route' else 'classes.cpp'))))
 score=int(load(r/'route.json')['stages'][-1].split()[3]);print(n,r.name,score,flush=True)
 return score,r
def trial(n,grids,engine,budget,tag='escape',thin=None):
 best=9999
 for i,grid in enumerate(grids):
  score,r=alt(n,tag+str(i),grid,62+i,budget,engine,thin)
  if score<best:best=score;winner=r
  if not score:break
 finish(winner)
if __name__=='__main__':
 trial(7,[.06,.0719,.0625,.075,.05],'deep',16)
 trial(5,[.05,.04,.045,.06],'deep',16,thin=.0762)
 trial(6,[.125,.1,.08,.12],'deep',14,'standardX')
 trial(12,[.08],'polish',100)
 trial(8,[.05],'deep',45)
