#define main repair_main
#include "repair.cpp"
#undef main
struct Metric{
 int via=0,bend=0,sharp=0;
 double length=0;
 Metric(const Path &p){
  int prev=0;
  for(int k=0;k<p.size();k++){
   int q=p[k];
   if(q>=2*A){via++;prev=0;continue;}
   if(!k||p[k-1]>=2*A)continue;
   int d=q-p[k-1];
   length+=(abs(d)==1||abs(d)==W?1:sqrt(2.))/S;
   if(prev&&prev!=d){
    bend++;
    if((X(q)-X(q-d))*(X(q-d)-X(q-d-prev))+(Y(q)-Y(q-d))*(Y(q-d)-Y(q-d-prev))<=0)sharp++;
   }
   prev=d;
  }
 }
 double cost(double vp){return length+via*vp+.50*bend+sharp*1.5;}
};
int main(int argc,char**argv){
 init();load(argv[1]);staticLines=fixedLines(argv[1]);
 int seed=argc>3?atoi(argv[3]):1;
 mt19937 rng(seed);
 vector<int> jobs;
 for(int i=0;i<J.size();i++)if(!J[i].lock)jobs.push_back(i);
 for(int r=0;r<4;r++){
  shuffle(jobs.begin(),jobs.end(),rng);int changed=0;long long effort=0;
  for(int i:jobs){
   auto &j=J[i];int n=j.n;Metric m(j.path);
   if(m.via==0&&m.bend<2)continue;
   int rf=(n>=55&&n<=113)||(n>=10&&n<=22)||n==45||n==50||n==149;
   double vp=rf?16.:9.;
   eraseJob(i);
   double best=m.cost(vp);
   for(int rev=0;rev<2;rev++){
    Params p;
    p.penalty=-1;p.bend=r==0?74:r==1?110:r==2?55:90;
    p.via=rf?2900:r==0?1600:r==1?2000:r==2?1250:1650;
    p.hw=(r==1||r==3)?10:11;
    p.lim=(r==1||r==3)?620000:240000;
    if(r>=2&&m.via==0&&m.bend<=3)continue;
    auto cand=::search(i,rev!=0,p);effort+=expanded;
    if(cand.empty())continue;
    auto m2=Metric(cand);
    if(m2.via>m.via)continue;
    if(m2.cost(vp)+.001<best){
     best=m2.cost(vp);j.path=move(cand);
    }
   }
   Metric m2(j.path);
   if(best+.001<m.cost(vp)){
    changed++;
    cerr<<r<<" "<<n<<" "<<j.a<<" "<<j.b<<" "<<m.via<<" "<<m.bend<<" "<<m.length<<" => "<<m2.via<<" "<<m2.bend<<" "<<m2.length<<"\n";
   }
   stamp(i);
  }
  cerr<<"iter "<<r<<" "<<spent()<<" "<<effort<<" changes "<<changed<<"\n";
  save(string(argv[2])+to_string(r)+".txt");
 }
 conflicts(0,true);
}
