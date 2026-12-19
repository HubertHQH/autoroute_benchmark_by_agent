#include "geom.h"
#include "feeds.h"
int main(int argc,char**argv){
 readpads();ifstream f(string(argv[1])+".txt");
 int n,l;P a,b;double w;
 while(f>>n>>l>>a.x>>a.y>>b.x>>b.y>>w){
 if(l==ALL)via(n,a);
 else track(n,l,a,b,w*.5);
 }
 feeds();ofstream out(string(argv[2])+".txt");out<<fixed<<setprecision(6);
 int wide=0,splits=0;
 for(int k=np;k<obs.size();k++){
 auto&g=obs[k];int n=g.n;P a=g.a,b=g.b;
 if(g.type==2){out<<n<<" "<<ALL<<" "<<a<<" "<<a<<" "<<g.r*2<<"\n";continue;}
 if((n<=42&&n!=5)||n==51||n==53||n==54||n==55||n==602){
 double maxw=(n==1||n==3||n==6||n==8||n==13||n==16||n==15||n==23||n==51)?.254:.18;
 if(n==9||n==22||n==27||n==29||n==40||n==42)maxw=.7; if(g.r>.045)maxw=0; for(double w:{.635,.508,.4064,.32,.254,.2032,.17,.1524,.127,.10668}){
 if(w<=maxw&&ok(n,g.l,a,b,w/2)){g.r=w/2;wide++;break;}
 }
 }
 vector<pair<double,P>> split;
 each(a,b,0,[&](auto &v){
 for(int m:v)if(m>=np&&obs[m].n==n&&(obs[m].l&g.l)&&m!=k)
 for(P p:{obs[m].a,obs[m].b})
 if(pointseg(p,a,b)<1e-10&&(p-a).norm()>1e-9&&(p-b).norm()>1e-9)split.push_back({(p-a).norm(),p});
 return false;
 });
 sort(split.begin(),split.end(),[](auto u,auto v){return u.first<v.first;});
 split.push_back({0,b});
 for(auto [d,p]:split)if((a-p).norm()>1e-12){
 out<<n<<" "<<g.l<<" "<<a<<" "<<p<<" "<<2*g.r<<"\n";a=p;if(d)splits++;
 }
 }
 cerr<<"wide "<<wide<<" splits "<<splits<<endl;
}
