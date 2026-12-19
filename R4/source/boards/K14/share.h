int owner[V];
struct Choice{
 int k,dep;int gain;vi path;
};
void combine(int n,int maxdist){
 paintnet(n,-1);
 set<int> frozen;
 map<int,int>cnt;
 for(int k:group[n]){
  auto&t=tasks[k];
  for(int j:t.via)cnt[j]++;
 }
 int count=0;
 while(true){
 Choice best{-1,-1,-1};
 for(int k:group[n]){
 auto&t=tasks[k];
 if(t.a<0||t.via.size()!=1||frozen.count(k)||cnt[t.via[0]]>1)continue;
 auto&A=P[t.a];
 if(A.ref=="U1.GND")continue;
 ++stamp;
 bool protect=false;
 for(int h:group[n])if(h!=k){
 auto&u=tasks[h];
 for(int i:u.path)same[i]=stamp,owner[i]=h;
 for(int v:u.via)for(int i=v;i<V;i+=N)same[i]=stamp,owner[i]=h;
 }
 for(int i:t.path)if(same[i]==stamp)protect=true;
 for(int i=t.via[0];i<V;i+=N)if(same[i]==stamp)protect=true;
 if(protect)continue;
 for(int p:nets[n])if(P[p].l==15){
 for(int i=P[p].i();i<V;i+=N)same[i]=stamp,owner[i]=-1;
 }
 int origin=A.i()+(A.l==1?0:3*N);
 int old=(int)t.path.size()*10;
 auto ref=A.ref[0];
 int dmax=min(maxdist*10,old+(ref=='C'||ref=='U'?94:169));
 Bucket pq;it++;
 st[origin]={0,-1,it};pq.push({0,0,origin});
 int end=-1,gain=-1;
 while(!pq.empty()){
 auto [f,g,i]=pq.top();pq.pop();
 if(g>dmax)break;
 if(st[i].g!=g)continue;
 if(same[i]==stamp){
 int bonus=0;
 if(owner[i]==-1)bonus=40;
 else{
 auto&u=tasks[owner[i]];
 if(u.via.empty())continue;
 if(find(u.via.begin(),u.via.end(),i%N)!=u.via.end())bonus=39;
 }
 int score=old-g+bonus+(ref=='R'?35:0)+300;
 if(score>gain)gain=score,end=i;
 continue;
 }
 for(int d=0;d<8;d++){
 int j=i+dirs[d];
 if((blk[j]&&blk[j]!=n)||cell[j].cnt)continue;
 int cost=g+(d>=4?14:10)+(st[i].par>=0&&i-st[i].par!=dirs[d]?11:0);
 if(cost>dmax)continue;
 if(st[j].t!=it||st[j].g>cost){st[j]={cost,i,it};pq.push({cost,cost,j});}
 }
 }
 if(end>=0&&gain>best.gain){
 best={k,owner[end],gain};
 for(int i=end;i>=0;i=st[i].par)best.path.push_back(i);
 }
 }
 if(best.k<0)break;
 auto&t=tasks[best.k];
 cout<<"share "<<n<<" "<<P[t.a].ref<<" "<<t.path.size()<<" -> "<<best.path.size()<<" at "<<xx(best.path.front())<<" "<<yy(best.path.front())<<endl;
 t.path=best.path;build(t);
 frozen.insert(best.dep);frozen.insert(best.k);count++;
 }
 paintnet(n,1);
 cout<<"shared "<<count<<endl;
}
void share(int d){
 combine(2,d);combine(191,d);check(false);
 output(label+".txt");
}
