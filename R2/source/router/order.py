from round2 import *
import random
def tune(n,mode,grids,tries,goal=0):
 d=root/('K%02d'%n);rng=random.Random(n+42)
 best=10000;star=None;weights={};bestw={}
 last=d/('standard' if mode.startswith('standard') else 'flexible')
 for j in range(tries):
  miss=[l.split() for l in (last/'attempts.tsv').read_text().splitlines() if l.startswith('2\t') and l.split()[4]=='0']
  if j%5==4 and star:weights=bestw.copy()
  rate=[.6,.35,.7,.4,.23][j%5]
  for net in sorted(set(l[1] for l in miss)):
   weights[net]=max(.01,weights.get(net,1.)*rate)
  if j%7==6:weights={k:v**.68 for k,v in weights.items()}
  grid=grids[(j//5)%len(grids)]
  r=config(d,mode+str(j),grid)
  (r/'priority.txt').write_text(''.join(f'{k} {v}\n' for k,v in weights.items()))
  solve(r)
  score=int(load(r/'route.json')['stages'][-1].split()[3])
  if score<best:best=score;star=r;bestw=weights.copy()
  if best<=goal:break
  last=r
 finish(star)
if __name__=='__main__':
 for args in [(3,'standardT',[.1,.08,.127],10),(4,'standardT',[.127,.1,.08],12),(4,'order',[.127,.15875,.1],24),(9,'order',[.0953,.08,.0635],15),(11,'order',[.0789,.08],16),(6,'order',[.1,.08,.0625],15),(10,'order',[.1016,.08],10),(5,'order',[.05,.04],10),(7,'order',[.0719,.06],10)]:
  tune(*args)
