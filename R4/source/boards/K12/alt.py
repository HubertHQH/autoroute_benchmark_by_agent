from pathlib import Path
p=Path('r.cpp')
s=Path('r1.cpp').read_text().replace('count++<75000','count++<210000').replace('dist(i,T)*12/10','dist(i,T)*14/10').replace('z==1?6:z==2?2:0','z==1?2:z==2?1:0')
s=s.replace(' stable_sort(edges',''' for(auto &e:edges)if(e.v>=0){
  auto depth=[](int i){return a[i].name.substr(0,3)=="U1."?8-max(abs(a[i].x-138.48),abs(a[i].y-87.8)):-1.;};
  if(depth(e.u)<depth(e.v))swap(e.u,e.v);
  if(depth(e.u)>0&&depth(e.v)<0&&e.d>500)e.d=600+(e.d-500)*.36+depth(e.u)*110;
 }
 stable_sort(edges''')
s=s.replace('int h=plane?0','int h=plane?0').replace('0:210','0:175').replace('?2:265','?2:190')
p.write_text(s)
