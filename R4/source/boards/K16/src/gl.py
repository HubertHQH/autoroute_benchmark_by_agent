from pathlib import Path
s=Path('local.h').read_text()
s=s.replace('int cost=increment(pa[p],p,v,i)+(occ[v]?toll:0);','int cost=increment(pa[p],p,v,i)+(occ[v]?toll:0)+hist[v];').replace('(occ[N+u]?toll*6:0)','(occ[N+u]?toll*6:0)+hist[N+u]')
s=s.replace('dot<=0?70','dot<=0?55')
Path('gl.h').write_text(s)
