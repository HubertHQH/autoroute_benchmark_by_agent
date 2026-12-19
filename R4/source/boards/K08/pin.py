from pathlib import Path
s=Path('outer.cpp').read_text().replace('rng.seed(','''for(int n:{79,19,20,100}){
 for(auto &r:sol[n].paths){
  for(int p:r.pts)fixedObj(n,x(p),y(p),0,0,rad[r.g],1<<(p/S),clr[r.g]);
  for(int p:r.vs)fixedObj(n,x(p),y(p),0,0,.25,7,clr[r.g],1);
 }
}
 rng.seed(''').replace('iter<160','iter<245').replace('min(195,77+iter*2)','min(340,125+iter)').replace('vprice=iter%5==2?365:550','vprice=iter%6==0?385:610')
Path('pinned.cpp').write_text(s)
