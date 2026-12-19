#include "hybrid.h"
int scorepath(vector<int>const&v,bool pair=false){
 int sum=0,d=0;
 for(int i=0;i<v.size();i++){
  int p=v[i];
  if(p>=V){sum+=720;d=0;continue;}
  if(!i||v[i-1]>=V)continue;
  int a=p-v[i-1];
  if(!a)continue;
  if(d&&d!=a){
   int dot=(x(p)-x(v[i-1]))*(x(v[i-1])-x(v[i-2]))+(y(p)-y(v[i-1]))*(y(v[i-1])-y(v[i-2]));
   sum+=dot>0?36:dot==0?100:375;
  }
  sum+=abs(a)==1||abs(a)==W?10:14;
  if(z(p)>=4)sum+=3;
  if(pair&&pref[p])sum-=4;
  d=a;
 }
 return sum;
}
bool room(int k,int n,int p){return (!occ[k][p].fixed||occ[k][p].fixed==n)&&!occ[k][p].used;}
bool joinline(int k,int n,int p,int q,vector<int>&v,bool reverse){
 int a=x(q)-x(p),b=y(q)-y(p),sx=a<0?-1:1,sy=b<0?-W:W;
 int diag=min(abs(a),abs(b)),ex=abs(abs(a)-abs(b));
 int e=abs(a)>abs(b)?sx:sy;
 v.clear();v.push_back(p);
 for(int r=0;r<2;r++){
  bool slant=r==reverse;
  for(int c=0;c<(slant?diag:ex);c++){
   p+=slant?sx+sy:e;
   if(!room(k,n,p))return false;
   v.push_back(p);
  }
 }
 return true;
}
bool splice(vector<int>&v,int i,int j,vector<int>const&ins,bool pair){
 if(!ins.size())return false;
 int l=max(0,i-2),r=min((int)v.size(),j+3);
 vector<int> before(v.begin()+l,v.begin()+r);
 vector<int> after(v.begin()+l,v.begin()+i);
 after.insert(after.end(),ins.begin(),ins.end());
 after.insert(after.end(),v.begin()+j+1,v.begin()+r);
 if(scorepath(after,pair)>=scorepath(before,pair))return false;
 v.erase(v.begin()+i,v.begin()+j+1);
 v.insert(v.begin()+i,ins.begin(),ins.end());
 return true;
}
bool close(int a,int b){
 int dx=x(a)-x(b),dy=y(a)-y(b);return (dx*dx+dy*dy)<.45*.45*R*R-1e-8;
}
void tighten(Net&t,vector<int>&v){
 int n=t.n,k=t.k;
 vector<int> buf;
 for(int i=0;i+1<v.size();i++){
  int p=v[i];if(p>=V)continue;
  if(i&&i+1<v.size()&&v[i+1]-p==p-v[i-1]&&i%10)continue;
  bool changed=false;
  for(int j=min((int)v.size()-1,i+240);j>i+1;j--){
   int q=v[j];
   if(z(p)!=z(q))continue;
   if(j+1<v.size()&&q-v[j-1]==v[j+1]-q&&j%12)continue;
   if(abs(x(p)-x(q))==j-i&&abs(y(p)-y(q))==j-i)continue;
   for(bool rev:{false,true}){
    if(joinline(k,n,p,q,buf,rev)&&splice(v,i,j,buf,t.pair)){changed=true;break;}
   }
   if(changed)break;
  }
  if(changed&&i>0)i-=2;
 }
}
bool viaok(vector<int>const&v){
 vector<int> vv;
 for(int p:v)if(p>=V){
  if(ownvia[p-V])return false;
  for(int q:vv)if(close(p,q))return false;
  vv.push_back(p);
 }
 return true;
}
void mergevias(Net&t,vector<int>&v){
 bool more=true;
 while(more){
  more=false;
  for(int i=1;i<v.size()&&!more;i++)if(v[i]>=V)
  for(int j=i+1;j+1<v.size();j++)if(v[j]>=V&&close(v[i],v[j])){
   vector<int> r;
   int a=v[i-1],b=v[j+1];
   for(int x=0;x<4;x++){
    int c=x<2?z(a):z(b);
    if(!joinline(t.k,t.n,a%S+c*S,b%S+c*S,r,x&1))continue;
    if(c!=z(a))r.insert(r.begin(),{a,v[i]});
    if(c!=z(b))r.insert(r.end(),{v[j],b});
    v.erase(v.begin()+i-1,v.begin()+j+2);
    v.insert(v.begin()+i-1,r.begin(),r.end());more=true;break;
   }
   if(more)break;
  }
 }
}
void trim(Net&t,Edge&e,int round){
 auto&v=e.path;
 if(v.empty()||v.size()<3||e.j<0)return;
 tighten(t,v);
 mergevias(t,v);
 viaFee=650;weight=round%2==0?13:11;
 if(v.size()>12){
  Edge cand{e.i,e.j};
  if(search(t,cand,round==0?39000:18000,true)){
   tighten(t,cand.path);
   mergevias(t,cand.path);
   if(scorepath(cand.path,t.pair)<scorepath(v,t.pair)&&viaok(cand.path))v.swap(cand.path);
  }
 }
 if(v.size()>40){
  limited=true;
  for(int i=0;i+1<v.size();){
   if(v[i]>=V){i++;continue;}
   int end=min(int(v.size())-1,i+int(40+rng()%110));
   if(v[end]>=V)end--;
   if(end<=i+5)break;
   if(v[end]==v[i]){v.erase(v.begin()+i,v.begin()+end);continue;}
   pads[temp1].p=v[i];pads[temp2].p=v[end];
   Edge seg{temp1,temp2};
   if(search(t,seg,5600,true)){
    tighten(t,seg.path);
    auto old=v;
    if(splice(v,i,end,seg.path,t.pair)&&!viaok(v))v.swap(old);
   }
   i+=18+rng()%30;
  }
  limited=false;
  mergevias(t,v);tighten(t,v);
 }
}
void refine(Net&t,int step){
 favor(t,true);
 bool bad=false;
 auto copy=t.edges;
 for(auto&e:t.edges){
   auto&v=e.path;
   if(v.empty())continue;
   if(v.size()>1&&e.j>=0&&!owner[v.back()]&&v.back()!=pads[e.j].p&&!(pads[e.j].mask==255&&v.back()%S==pads[e.j].p)){
    bad=true;break;
   }
   trim(t,e,step);
   if(!viaok(v)){bad=true;break;}
   ownpad(e.i);if(e.j>=0)ownpad(e.j);
   for(int p:v)own(p);
 }
 if(bad)t.edges.swap(copy);
 favor(t,false);clearown();
}
#ifndef SHARED
int main(int argc,char**argv){
 setup();load(argv[1]);int rounds=atoi(argv[3]);
 auto seq=order;
 for(int i=0;i<rounds;i++){
  shuffle(seq.begin(),seq.end(),rng);
  int before=0,after=0;
  for(int n:seq){
   auto&t=nets[n];if(plane(n))continue;
   for(auto&e:t.edges)before+=scorepath(e.path);
   paint(t,-1);refine(t,i);place(t);
   for(auto&e:t.edges)after+=scorepath(e.path);
  }
  cerr<<"round "<<i<<" "<<before<<" -> "<<after<<" time "<<clock()<<endl;
  scan(false);
  string fn=string(argv[2])+to_string(i);dump(fn);save(fn);
 }
}
#endif
