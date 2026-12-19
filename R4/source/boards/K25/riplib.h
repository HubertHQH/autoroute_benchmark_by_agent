#define OPT
#include "opt.cpp"
int netcount[10000];
bool locked(Route&r){
 if(r.n<=2||r.n==4||r.n==414||r.n==422||r.n==423||r.line.empty())return true;
 if(netcount[r.n]==1)return false;
 if(r.line.size()<2)return true;
 auto a=r.line.front(),b=r.line.back();
 if(!((a==r.a&&b==r.b)||(a==r.b&&b==r.a)))return true;
 for(int p:r.line)cost[p]=1;
 for(int h:r.holes)for(int l=0;l<L;l++)cost[h+l*S]=1;
 bool lock=false;
 for(auto&u:R)if(u.n==r.n&&u.id!=r.id&&u.line.size()){
 for(int p:{u.line.front(),u.line.back()})if(cost[p]&&p!=a&&p!=b)lock=true;
 }
 for(int p:r.line)cost[p]=0;
 for(int h:r.holes)for(int l=0;l<L;l++)cost[h+l*S]=0;
 return lock;
}
void setRoute(Route&r,const Route&x){paint(r,-1);r=x;paint(r,1);}
bool tryRoute(Route&r,Route&x,int pass){
 if(!holeOK(x.holes))return false;
 int cnt=int(r.holes.size())-int(x.holes.size());
 int gain=quality(r)-quality(x);
 if(cnt<0||gain+cnt*950<10||x.line.size()>r.line.size()*1.21+10)return false;
 if(r.n>=105&&r.n<=136&&x.line.size()>r.line.size()+25)return false;
 vector<Route> backup{r};
 setRoute(r,x);penalty=500000;viaCost=710;weight=118;layerCount=5;bend=25;
 bool ok=true;
 for(auto&u:R)if(u.id!=r.id&&conflict(u,0)){
 if(locked(u)||backup.size()>4){ok=false;break;}
 backup.push_back(u);
 int old=quality(u);
 auto holes=u.holes.size();
 paint(u,-1);
 bool success=false;
 for(int k=0;k<3;k++){
 Route z=u;
 if(k==2){if(!search(z,60000,rng()%2))continue;}
 else if(!local(z,k?100:35,true))continue;
 if(z.holes.size()>holes||!holeOK(z.holes))continue;
 if(quality(z)>old+450||z.line.size()>u.line.size()*1.22+8)continue;
 u=move(z);success=true;break;
 }
 paint(u,1);
 if(!success||conflict(u,0)){ok=false;break;}
 cnt+=int(holes)-int(u.holes.size());gain+=old-quality(u);
 }
 if(conflict(r,0)||gain+cnt*830<0)ok=false;
 if(!ok)for(auto&z:backup)setRoute(R[z.id],z);
 else{ viaSave+=cnt;optLen+=gain;}
 return ok;
}
