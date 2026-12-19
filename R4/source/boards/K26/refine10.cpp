#define RESUME
#include "chain10.cpp"
int safeValue(Path &p,int pen){
 if(p.empty())return 1000000000;
 vector<Point> holes;
 for(int j=1;j<p.size();j++)if(abs(p[j]-p[j-1])>=N){
 Point q=pos(p[j]);for(auto t:holes)if((q-t).len()<.45)return 1000000001;
 holes.push_back(q);}
 return value(p,pen);
}
Path localfix(Task &job,Path &p,int pen){
 int lo=-1,hi=-1;int u=-1;
 for(int k=0;k<p.size();k++){
 int i=p[k];
 if(cost[i].occ||(u>=0&&abs(u-i)>=N&&(thin(i,u)?bc:vc)[i%N].occ)){
 if(lo<0)lo=k;
 if(hi!=-1&&k-hi>=30)break;
 hi=k;}
 u=i;}
 if(lo<0)return {};
 lo=max(0,lo-int(14+rnd()%80));hi=min(int(p.size())-1,hi+int(14+rnd()%80));
 int a=int(pads.size());
 for(int idx:{lo,hi})pads.push_back({pos(p[idx]),0,0,0,job.n,layers[p[idx]/N],.1,0});
 Task part{job.n,a,a+1,0};
 bool ok=bidir(part,40000,1.13,pen);
 pads.resize(a);
 if(!ok)return {};
 Path fresh(p.begin(),p.begin()+lo);
 fresh.insert(fresh.end(),part.p.begin(),part.p.end());
 fresh.insert(fresh.end(),p.begin()+hi+1,p.end());
 return fresh;
}
void refine(int rounds){
 vector<int> order(jobs.size());iota(order.begin(),order.end(),0);
 int low=1000000;
 for(int iter=0;iter<rounds;iter++){
 shuffle(order.begin(),order.end(),rnd);
 int pen=min(420,105+iter*4);
 int changed=0,bad=0,clashes=0,miss=0;
 pops=0;
 for(int j:order){
 Task &job=jobs[j];
 if(iter&&job.hits==0)continue;
 updateNet(job.n,-1);
 if(!job.p.empty()&&conflicts(job.p,false)==0){updateNet(job.n,1);continue;}
 auto old=move(job.p);job.p.clear();
 if(!old.empty()&&rnd()%4!=0)job.p=localfix(job,old,pen);
 if(job.p.empty()||safeValue(job.p,pen)>=value(old,pen)){
 job.p.clear();
 bidir(job,125000,1.10+double(rnd()%35)/100,pen);
 }
 if(safeValue(job.p,pen)>=value(old,pen))job.p=move(old);else changed++;
 updateNet(job.n,1);
 }
 for(auto &job:jobs){
 if(job.p.empty()){miss++;job.hits=0;continue;}
 updateNet(job.n,-1);job.hits=conflicts(job.p,true);updateNet(job.n,1);
 bad+=job.hits>0;clashes+=job.hits;
 }
 cerr<<iter<<" cpu "<<clock()<<" changed "<<changed<<" miss "<<miss<<" bad "<<bad<<" hits "<<clashes<<" pops "<<pops<<endl;
 if(bad*10+clashes/10<low){save(3100);low=bad*10+clashes/10;}
 if(iter%10==0)save(3200+iter);
 if(bad==0)break;
 }
}
int main(int argc,char**argv){
 freopen("refine10.log","w",stderr);
 setup();finishPower();stencils();tasks();extra();
 loadpaths(argv[1]);for(auto&j:jobs)update(j.p,1);
 refine(atoi(argv[2]));
}
