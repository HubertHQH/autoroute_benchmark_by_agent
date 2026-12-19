from pathlib import Path
s=Path('route.cpp').read_text().replace('bool run(','''vector<int> tree[3000];
int owner[3000];
int dest[2*L];
int id=0;
bool run(''')
s=s.replace('priority_queue<Q>', '''++id;
 int src=e.i,tgt=e.j;
 if(!plane){
 if(tree[owner[src]].size()>tree[owner[tgt]].size()){swap(src,tgt);swap(a,b);}
 for(int k:tree[owner[tgt]])dest[k]=id;
 }
 priority_queue<Q>''').replace('if(a.l&1)push(a.pos(),1,-1);if(a.l&2)push(a.pos()+L,1,-1);','for(int k:tree[owner[src]])push(k,1,-1);')
s=s.replace('(k%L==b.pos()&&(b.l&(1<<(k/L))))','dest[k]==id').replace('*12/10','*15/10').replace('g+360','g+410')
s=s.replace('g+(i%2?14:10)', 'g+(i%2?15:10)+((k<L&&i%4==0)||(k>=L&&i%4==2)?3:0)')
s=s.replace('if(plane)addvia(end);','''if(plane)addvia(end);
 else{
 auto &t=tree[owner[tgt]];
 int o=owner[src];
 t.insert(t.end(),tree[o].begin(),tree[o].end());
 for(int i:groups[n])if(owner[i]==o)owner[i]=owner[tgt];
 }''').replace('for(int d:st4)','if(!plane)tree[owner[tgt]].push_back(k);for(int d:st4)')
s=s.replace('init();out=fopen("res","w");','''init();
 for(int i=0;i<pads.size();i++){
 P p=pads[i];owner[i]=i;
 if(p.l&1)tree[i].push_back(p.pos());if(p.l&2)tree[i].push_back(p.pos()+L);}
 out=fopen("res2","w");''').replace('run(e,60000)','run(e,250000)').replace('printf("done', '''printf("stage %d/%d %.2f\\n",ok,cnt,clock()*.001);fflush(stdout);fflush(out);
 for(auto e:fail)if(run(e,1500000))ok++;else printf("failed %d %d %d %d\\n",pads[e.i].n,e.i,e.j,e.d);
 printf("done''')
Path('v2.cpp').write_text(s)

