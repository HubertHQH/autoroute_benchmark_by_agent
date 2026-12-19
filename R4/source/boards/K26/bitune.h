short guard[N*L],vg[N];
struct State{int time,g,from;};
State state[2][N*L];
static int forbid[N];
bool bidir(Task &job,int limit,double weight,int pen,bool history=true){
 int n=job.n;
 Ob ends[2]={pads[job.a],pads[job.b]};
 int pins[2]={loc(ends[0].p),loc(ends[1].p)};
 int lay[2]={ends[0].l,ends[1].l};
 ++epoch;
 for(int j:bynet[n]){
 int u=-1;
 for(int i:jobs[j].p){
 if(u>=0&&abs(i-u)>=N)for(int d:vv)forbid[i%N+d]=epoch;
 u=i;}
 }
 priority_queue<Q> heap[2];
 int best=1000000000,join=-1,extra=0;
 auto push=[&](int side,int u,int i,int g){
 auto &s=state[side][i];
 if(s.time==-epoch||(s.time==epoch&&s.g<=g))return;
 if(block[i]&&block[i]!=n)return;
 auto c=cost[i];
 if(guard[i]||(!pen&&c.occ))return;
 g+=(history?c.hist:0)+(c.occ?pen:0);
 if(s.time==epoch&&s.g<=g)return;
 s={epoch,g,u};
 int dst=pins[1-side];
 int x=abs(i%W-dst%W),y=abs(i%N/W-dst/W);
 int h=int(weight*(10*max(x,y)+4*min(x,y)));
 if(!(layers[i/N]&lay[1-side]))h+=min(360,(x+y)*5);
 auto &t=state[1-side][i];
 if(abs(t.time)==epoch&&g+t.g<best){
 best=g+t.g;join=i;
 }
 heap[side].push({g+h,g,i});
 };
 for(int side=0;side<2;side++)for(int j=0;j<L;j++)if(lay[side]&layers[j]){
 int i=pins[side]+j*N;push(side,-1,i,0);
 if(block[i]&&block[i]!=n){
 for(int d:dirs)if(ends[side].intersect(pos(i+d),.021))push(side,-1,i+d,2);
 }
 }
 int count=0;
 while(!heap[0].empty()&&!heap[1].empty()&&count<limit){
 int side=(count&1);
 auto [f,g,i]=heap[side].top();heap[side].pop();
 auto &s=state[side][i];
 if(g!=s.g||s.time<0)continue;
 count++;pops++;s.time=-epoch;
 if(join>=0&&++extra>1400)break;
 int last=i-s.from;
 for(int k=0;k<8;k++)push(side,i,i+dirs[k],g+(k<4?10:14)+(last==dirs[k]||abs(last)>=N||s.from<0?0:28));
 int at=i%N;
 if(!vg[at]&&forbid[at]!=epoch&&(i/N==0||i/N==2)&&canblind(at)&&(!bv[at]||bv[at]==n)&&(pen||bc[at].occ==0)){
 int vg2=g+vip[at]*2300+1070+(history?bc[at].hist:0)+(bc[at].occ?pen*4:0);
 push(side,i,at+(2-i/N)*N,vg2);
 }
 if(!vg[at]&&(!via[at]||via[at]==n)&&forbid[at]!=epoch&&(pen||vc[at].occ==0)){
 int vcost=g+vip[at]*2100+930+(history?vc[at].hist:0)+(vc[at].occ?pen*4:0);
 for(int k=0;k<L;k++)if(k!=i/N)push(side,i,at+k*N,vcost);
 }
 }
 if(join<0)return false;
 Path path;
 for(int u=join;u!=-1;u=state[0][u].from)path.push_back(u);
 reverse(path.begin(),path.end());
 for(int u=state[1][join].from;u!=-1;u=state[1][u].from)path.push_back(u);
 vector<Point> holes;
 for(int j=1;j<path.size();j++)if(path[j]/N!=path[j-1]/N){
 Point q=pos(path[j]);for(auto t:holes)if((q-t).len()<.45)return false;
 holes.push_back(q);}
 job.p=move(path);
 return true;
}
int value(Path &p,int pen){
 int u=-1,dir=0,g=0;
 if(p.empty())return 1000000000;
 for(int i:p){
 auto c=cost[i];g+=c.hist+(c.occ?pen:0);
 if(u>=0){
 int d=i-u;
 if(abs(d)>=N){auto c2=(thin(i,u)?bc:vc)[i%N];g+=vip[i%N]*800+(thin(i,u)?450:300)+c2.hist+(c2.occ?pen*4:0);dir=0;}
 else{g+=(abs(d)==W||abs(d)==1?10:14)+(dir&&dir!=d?19:0);dir=d;}
 }
 u=i;
 }
 return g;
}
void solve(int rounds){
 vector<int> order(jobs.size());
 iota(order.begin(),order.end(),0);
 for(iteration=0;iteration<rounds;iteration++){
 penalty=min(315,33+iteration*6);
 int fails=0,routed=0; pops=0;
 if(iteration)shuffle(order.begin(),order.end(),rnd);
 for(int j:order){
 auto &job=jobs[j];
 if(iteration&&!job.hits)continue;
 int n=job.n;
 updateNet(n,-1);
 if(iteration&&conflicts(job.p,false)==0){updateNet(n,1);continue;}
 Path old=move(job.p);job.p.clear();
 bool ok=bidir(job,80000,1.19,penalty);
 if(!ok||value(old,penalty)<=value(job.p,penalty)){
 job.p=move(old);if(!ok)fails++;
 }else routed++;
 updateNet(n,1);
 }
 int clashes=0,bad=0,opens=0;
 for(auto &job:jobs){
 if(job.p.empty()){opens++;continue;}
 updateNet(job.n,-1);
 job.hits=conflicts(job.p,true);
 updateNet(job.n,1);
 clashes+=job.hits;bad+=job.hits!=0;
 }
 cerr<<"round "<<iteration<<" cpu "<<clock()<<" changed "<<routed<<" fail "<<fails<<" opens "<<opens<<" bad "<<bad<<" clashes "<<clashes<<" pops "<<pops<<endl;
 if(iteration%5==0||iteration==rounds-1||!bad)save(iteration);
 if(!bad)break;
 }
}
