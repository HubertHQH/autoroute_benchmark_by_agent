from round2 import *
def ng(n,mode,grid,timeout):
 d=root/('K%02d'%n);r=config(d,mode,grid)
 if not (r/'route.json').exists():
  ts=time.perf_counter();stamp=now()
  with (r/'geometry.txt').open('rb') as fp,(r/'search.log').open('wb') as log:
   subprocess.run([root/'ng.exe',str(timeout)],cwd=r,stdin=fp,stderr=log,timeout=timeout+180,check=True)
  run=dict(start=stamp,seconds=time.perf_counter()-ts,end=now(),stages=(r/'search.log').read_text().splitlines(),exe='ng.exe',code=sha(root/'negotiate.cpp'))
  dump(r/'route.json',run);print(n,mode,run['stages'][-1],flush=True)
 finish(r)
if __name__=='__main__':
 for i in [12,4,9,11,6,10,7,5,8,13,14,16,17]:
  ng(i,'negotiated',{4:.127,12:.1,9:.0762,11:.08,6:.0625,10:.075,7:.05,5:.05,8:.05,14:.0625,17:.05}.get(i),35 if i!=12 else 80)
