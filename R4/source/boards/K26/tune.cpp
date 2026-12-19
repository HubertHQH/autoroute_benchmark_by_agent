#define RESUME
#include "ctune.cpp"
struct Measure{
 int vias=0,bends=0,vips=0,blind=0;
 double len=0;
 Measure(const Path &p){
 int last=0;
 for(int j=1;j<p.size();j++){
 int d=p[j]-p[j-1];
 if(abs(d)>=N){vias++;blind+=thin(p[j],p[j-1]);vips+=vip[p[j]%N];last=0;}
 else{if(last&&d!=last)bends++;len+=(pos(p[j])-pos(p[j-1])).len();last=d;}
 }
 }
 double score(){return vias*5.8+vips*12+blind*1.2+len+bends*.29;}
};
int main(int argc,char**argv){
 freopen("tune.log","w",stderr);
 setup();finishPower();stencils();tasks();extra();
 loadpaths("pathsf2001.txt");for(auto&j:jobs)update(j.p,1);
 for(string f:{"fpow.txt","locks.txt"}){
 ifstream in(f);int n,l;double w;Point a,b;
 while(in>>n>>l>>a.x>>a.y>>b.x>>b.y>>w)draw(n,l>0?l:0,a,b,w,false);
 }
 for(int r=0;r<3;r++){
 int changes=0,removed=0;
 double shortened=0;
 vector<int> order(jobs.size());iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rnd);
 for(int j:order){
 auto &job=jobs[j];int n=job.n;
 if(job.p.empty()||plane(n)||nets[n].size()!=2||n>=800&&n<845||n==571)continue;
 Measure a(job.p);
 if(!a.vias&&a.bends<4)continue;
 if(r==1&&a.vias<2&&a.bends<10)continue;
 updateNet(n,-1);
 Path old=move(job.p);job.p.clear();
 bool ok=bidir(job,125000,r==0?1.045:r==1?1.18:1.09,0,false);
 Measure b(job.p);
 if(!ok||b.vips>a.vips||b.vias>a.vias||b.score()+.05>=a.score()||b.len>a.len+min(1.7,.06*a.len+.1))job.p=move(old);
 else{changes++;removed+=a.vias-b.vias;shortened+=a.len-b.len;}
 updateNet(n,1);
 }
 cerr<<"pass "<<r<<" cpu "<<clock()<<" changes "<<changes<<" vias cut "<<removed<<" length reduction "<<shortened<<endl;
 save(4000+r);
 }
 exportjobs("tuned.txt");
}
