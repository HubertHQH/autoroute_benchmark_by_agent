void extra(){
 for(auto v:{array<double,5>{144,185.135,91.56,186.135,92.56},array<double,5>{306,192.135,91.56,194.135,91.56}}){
 int a=-1,b=-1,n=int(v[0]);
 for(int j:nets[n]){
 if((pads[j].p-Point{v[1],v[2]}).len()<.01)a=j;
 if((pads[j].p-Point{v[3],v[4]}).len()<.01)b=j;
 }
 bynet[n].push_back(int(jobs.size()));jobs.push_back({n,a,b,2.});
 }
}
void lockpath(Path &p,int delta){
 int u=-1;
 for(int i:p){
 for(int d:tt)guard[i+d]+=delta;
 for(int d:tv)vg[i%N+d]+=delta;
 if(u>=0&&abs(i-u)>=N){
 int k=i%N;
 for(int j=0;j<L;j++)for(int d:tv)guard[k+j*N+d]+=delta;
 for(int d:vv)vg[k+d]+=delta;
 }
 u=i;
 }
}
bool locked(Path &p){
 int u=-1;
 for(int i:p){
 if(guard[i]||(u>=0&&abs(i-u)>=N&&vg[i%N]))return true;
 u=i;
 }
 return false;
}
int budget,roundnum;
bool fixedjob[5000];
vector<pair<int,Path>> undo;
void rollback(int idx){
 while(undo.size()>idx){
 auto [j,p]=move(undo.back());undo.pop_back();
 auto &job=jobs[j];update(job.p,-1);job.p=move(p);update(job.p,1);
 }
}
void assign(int j,Path p){
 auto &job=jobs[j];update(job.p,-1);undo.emplace_back(j,move(job.p));job.p=move(p);update(job.p,1);
}
bool attempt(int j,int depth){
 if(budget<=0)return false;
 Task &job=jobs[j];int n=job.n;
 if(!job.p.empty())return true;
 vector<pair<short*,int>> hist;
 bool success=false;
 for(int trial=0;trial<(depth?4:1)&&budget>0;trial++){
 budget--;
 updateNet(n,-1);
 int pen=trial==0?0:((trial==1?550:250)+rnd()%110);
 bool ok=bidir(job,trial?75000:140000,trial?1.20+0.01*(rnd()%22):1.27,pen,trial>0);
 Path tmp=move(job.p);job.p.clear();
 updateNet(n,1);
 if(!ok){if(!trial)continue;break;}
 if(!trial){assign(j,move(tmp));success=true;break;}
 updateNet(n,-1);
 int u=-1;
 auto bump=[&](short& f,int value){if(f>18000)return;hist.emplace_back(&f,value);f+=value;};
 for(int i:tmp){
 if(cost[i].occ)for(int d:tt)bump(cost[i+d].hist,d?140:390);
 if(u>=0&&abs(i-u)>=N&&vc[i%N].occ)for(int d:tv)bump(vc[i%N+d].hist,1000);
 u=i;}
 updateNet(n,1);
 lockpath(tmp,1);fixedjob[j]=true;
 vector<int> other;
 for(int k=0;k<jobs.size();k++)if(jobs[k].n!=n&&!fixedjob[k]&&locked(jobs[k].p))other.push_back(k);
 int start=int(undo.size());
 if(other.size()<=min(depth+1,4)){
 for(int k:other)assign(k,{});
 assign(j,tmp);
 success=true;
 shuffle(other.begin(),other.end(),rnd);
 for(int k:other)if(!attempt(k,depth-1)){success=false;break;}
 if(!success)rollback(start);
 }
 lockpath(tmp,-1);fixedjob[j]=false;
 if(success)break;
 }
 for(auto &[p,d]:hist)*p-=d;
 return success;
}
void repair(int rounds){
 for(roundnum=0;roundnum<rounds;roundnum++){
 vector<int> order;
 for(int i=0;i<jobs.size();i++)if(jobs[i].p.empty()&&jobs[i].n!=304)order.push_back(i);
 shuffle(order.begin(),order.end(),rnd);int cnt=0;
 for(int i:order){
 budget=roundnum==0?15:40;undo.clear();
 bool ok=attempt(i,roundnum==0?2:4);
 if(ok){cnt++;cerr<<"repaired "<<jobs[i].n<<" "<<i<<" changes "<<undo.size()<<" cpu "<<clock()<<endl;}
 }
 cerr<<"end pass "<<roundnum<<" repaired "<<cnt<<" left "<<order.size()-cnt<<" cpu "<<clock()<<endl;
 save(2010+roundnum);
 }
}
