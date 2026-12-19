#define FINALIZE
#include "vtune.cpp"
#undef main
int lid(int bit){for(int j=0;j<L;j++)if(layers[j]==bit)return j;return 0;}
void loadpaths(string file){
 ifstream in(file);
 string s;
 int j=-1;
 bool viaEnd=false;
 auto finish=[&](){
 if(j>=0&&viaEnd){
 auto &p=jobs[j].p;
 int lastLayer=(pads[jobs[j].b].l==2?1:0);
 if(p.back()/N!=lastLayer)p.push_back(p.back()%N+lastLayer*N);
 }
 viaEnd=false;};
 while(getline(in,s)){
 istringstream ss(s);
 if(s[0]=='#'){
 finish();++j;char h;int n,a,b,c;ss>>h>>n>>a>>b>>c;
 if(j>=jobs.size()||jobs[j].a!=a||jobs[j].b!=b){cerr<<"mismatch "<<j<<endl;exit(1);}
 jobs[j].hits=c;continue;
 }
 int n,l;double w;Point p,q;
 ss>>n>>l>>p.x>>p.y>>q.x>>q.y>>w;
 Path &path=jobs[j].p;
 int u=loc(p)+lid(l)*N,v=loc(q)+lid(l)*N;
 viaEnd=l<=0;if(l<=0){
 if(path.empty())path.push_back(loc(p)+(pads[jobs[j].a].l==2?N:0));
 continue;
 }
 if(path.empty()||path.back()!=u)path.push_back(u);
 int dx=(v%W>u%W)-(v%W<u%W),dy=(v%N/W>u%N/W)-(v%N/W<u%N/W);
 for(int i=u;i!=v;){
 if(path.size()>8000)exit(3);
 i+=dx+dy*W;path.push_back(i);}
 }
 finish();if(j+1!=jobs.size())exit(2);
}
void selectjobs(){
 vector<int> order(jobs.size());
 iota(order.begin(),order.end(),0);
 stable_sort(order.begin(),order.end(),[](int a,int b){return jobs[a].hits<jobs[b].hits;});
 vector<int> todo;
 for(int j:order){
 auto &job=jobs[j];int n=job.n;
 Path test=move(job.p);job.p.clear();
 if(test.empty()){todo.push_back(j);continue;}
 for(int d:bynet[n])if(d!=j&&jobs[d].hits<0)update(jobs[d].p,-1);
 bool accept=conflicts(test,false)==0;
 for(int d:bynet[n])if(d!=j&&jobs[d].hits<0)update(jobs[d].p,1);
 if(accept){job.p=move(test);job.hits=-1;update(job.p,1);}
 else todo.push_back(j);
 }
 cerr<<"repair "<<todo.size()<<endl;
 for(int j:todo){
 auto &job=jobs[j];int n=job.n;
 updateNet(n,-1);
 bool success=bidir(job,190000,1.22,0,false);
 updateNet(n,1);
 }
}
void exportjobs(string name){
 out.open(name);out.precision(10);
 ifstream in("fixed4.txt");out<<in.rdbuf();
 int missing=0;double len=0;int count=0;
 for(auto &job:jobs){
 if(job.p.empty()){
 cerr<<"open "<<job.n<<" "<<job.a<<" "<<job.b<<"\n";missing++;continue;
 }
 updateNet(job.n,-1);
 job.hits=conflicts(job.p,false);
 updateNet(job.n,1);
 if(job.hits){cerr<<"invalid "<<job.n<<endl;exit(5);}
 writepath(job.p,job.n,.075,false);
 for(int j=1;j<job.p.size();j++){
 len+=(pos(job.p[j])-pos(job.p[j-1])).len();
 count+=abs(job.p[j]-job.p[j-1])>=N;}
 }
 out.close();
 cerr<<"open total "<<missing<<" length "<<len<<" vias "<<count<<" cpu "<<clock()<<endl;
}
#include "chain.h"
#ifndef RESUME
int main(int argc,char**argv){
 freopen("chain11.log","w",stderr);
 setup();finishPower();stencils();tasks();
 extra();loadpaths(argv[1]);
 if(atoi(argv[2])==0)selectjobs();else for(auto &j:jobs)update(j.p,1);
 repair(atoi(argv[3]));
 exportjobs(argv[4]);save(2001);
}

#endif

