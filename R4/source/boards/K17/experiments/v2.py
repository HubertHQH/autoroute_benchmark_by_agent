from pathlib import Path
p=Path('router.cpp')
s=Path('p1.cpp').read_text().replace('parent[u]=w;nets','parent[u]=w;if(P[a].l==P[b].l && dis(pos(P[a]),pos(P[b]))<=20)continue;nets')
s=s.replace('int penalty,iter;', 'int penalty,iter;bool hard=false;unsigned char closed[V];')
s=s.replace('if(v[i]&&v[i]!=n','if((hard&&cell[i+V].cnt)||v[i]&&v[i]!=n')
s=s.replace('if(abs(w.cost)<=g)return;', 'if(closed[i]||abs(w.cost)<=g)return;')
s=s.replace('if(abs(work[i].cost)!=g)continue;', 'if(abs(work[i].cost)!=g)continue;closed[i]=1;')
s=s.replace('if(t[j]&&t[j]!=n)continue;', 'if((hard&&cell[j].cnt)||t[j]&&t[j]!=n)continue;')
s=s.replace('for(int i:touched)work[i].cost=0;', 'for(int i:touched){work[i].cost=0;closed[i]=0;}')
s=s.replace('extra=16','extra=250').replace('viaprice=360','viaprice=310').replace('int weight=14','int weight=16').replace('layer==4?6:9','layer==4?4:6').replace('if(!solve(e,e.b<0?10000:90000))fail++;','''hard=true;
 bool ok=solve(e,e.b<0?4000:46000);
 hard=false;
 if(!ok){
 weight=15;
 if(!solve(e,e.b<0?12000:140000))fail++;
 weight=16;
 }''')
s=s.replace('penalty=min(130,18+iter*3);','''penalty=min(165,40+iter*5);
 if(iter==0)stable_sort(order.begin(),order.end(),[](int x,int y){
 auto f=[](int n){
 auto &e=nets[n].edges.back();return e.b==-1?0:dis(pos(P[e.a]),pos(P[e.b]));};return f(x)<f(y);});''')
s=s.replace('for(int side=0;side<=!power;side++)','for(int side=0;side<(power?1:2);side++)')
p.write_text(s)
