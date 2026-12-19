#include "fine.h"
#include "loader.h"
int nv(vector<int>&v){return count_if(v.begin(),v.end(),[](int p){return p>=V;});}
int netcost(Net&t,vector<int>&v){
 int s=scorepath(v,t.pair);
 if(!t.pair)return s;
 if(t.edges.size()==1&&nets[t.pair].edges.size()==1){
  auto&other=nets[t.pair].edges.front().path;
  auto len=[](vector<int>&v){
    int res=0;for(int j=1;j<v.size();j++)if(v[j]>=V)res+=194;else if(v[j-1]<V)res+=dist(v[j-1],v[j]);return res;
  };
  s+=abs(len(v)-len(other))*2+140*abs(nv(v)-nv(other));
 }
 return s;
}
bool valid(Net&t,vector<int>&v){
 if(!viaok(v))return false;
 for(int p:v){
  if(!room(t.k,t.n,p))return false;
  if(p>=V&&hypot(xx(p)-74.95,yy(p)-109.26)<.58)return false;
 }
 return true;
}
int improve(Net&t,Edge&e,int round){
 auto&v=e.path;
 if(v.size()<4||e.j<0)return 0;
 Net&o=nets[t.pair];
 bool diff=t.pair;
 vector<int> old=v;
 mergevias(t,v);
 tighten(t,v);
 auto accept=[&](vector<int>&alt){
  if(alt.empty()||!valid(t,alt))return;
  if(netcost(t,alt)>=netcost(t,v))return;
  if(diff&&nv(alt)>nv(v))return;
  v.swap(alt);
 };
 limited=true;
 weight=round%3==0?13:round%3==1?16:11;
 viaFee=round%2==0?870:1300;
 bendfee=round%2==0?25:37;bond=diff?6:0;
 auto attempt=[&](int l,int r,int cap){
   if(l>=r||v[r]>=V||v[l]>=V||v[l]==v[r])return;
   pads[temp1].p=v[l];pads[temp2].p=v[r];
   Edge q{temp1,temp2};
   if(search(t,q,cap,true)){
     vector<int> w(v.begin(),v.begin()+l);
     w.insert(w.end(),q.path.begin(),q.path.end());
     w.insert(w.end(),v.begin()+r+1,v.end());
     if(w.size()>v.size()*1.3+4&&nv(w)>=nv(v))return;
     mergevias(t,w);tighten(t,w);
     accept(w);
   }
 };
 if(v.size()>30)attempt(0,v.size()-1,40000);
 vector<int> vv;
 for(int i=0;i<v.size();i++)if(v[i]>=V)vv.push_back(i);
 for(int j=vv.size()-1;j>=0;j--){
   int l=max(0,vv[max(0,j-1)]-int(6+rng()%54)),r=min(int(v.size())-1,vv[j]+int(6+rng()%54));
   if(l>=r)continue;
   if(j&&z(v[l])==z(v[r]))attempt(l,r,11000);
   else if(j)attempt(l,r,8000);
 }
 if(round%2==0&&v.size()>60){
  for(int i=0;i+30<v.size();i+=30+rng()%45){
   int r=min((int)v.size()-1,(int)i+int(58+rng()%90));
   if(z(v[i])==z(v[r])&&dist(v[i],v[r])>10*(r-i)-20)continue;
   attempt(i,r,3000);
  }
 }
 limited=false;
 if(!valid(t,v)||netcost(t,v)>netcost(t,old)&&viaok(old))v=old;
 return v!=old;
}
void savefile(string fn){
 ofstream f(fn+".raw");
 for(int n:order)for(auto&e:nets[n].edges)if(e.i>=0){
   f<<n<<" "<<e.i<<" "<<e.j;
   for(int p:e.path)f<<" "<<p;
   f<<"\n";
 }
}
int main(int argc,char**argv){
 initgrid();auto seq=order;
 int nr=atoi(argv[1]);
 for(int step=0;step<nr;step++){
  visits=0;int vc=0,nc=0,tot=0;
  shuffle(seq.begin(),seq.end(),rng);
  for(int n:seq){
   auto&t=nets[n];
   if(!plane(n)&&n!=310&&n!=197&&n!=200&&n!=256&&n!=257){
    auto orig=t.edges;
    paint(t,-1);favor(t,true);
    bool broken=false;
    for(auto&e:t.edges){
     auto&v=e.path;
     if(v.empty()){broken=true;break;}
     if(v.size()>1&&e.j>=0&&!owner[v.back()]&&v.back()!=pads[e.j].p&&!(pads[e.j].mask==255&&v.back()%S==pads[e.j].p)){
       broken=true;break;
     }
     nc+=improve(t,e,step);
     if(!viaok(v)){broken=true;break;}
     ownpad(e.i);if(e.j>=0)ownpad(e.j);
     for(int p:v)own(p);
    }
    if(broken)t.edges.swap(orig);
    favor(t,false);clearown();place(t);
   }
   for(auto&e:t.edges){vc+=nv(e.path);tot+=scorepath(e.path);}
  }
  cerr<<"round "<<step<<" vias "<<vc<<" cost "<<tot<<" changed "<<nc<<" visited "<<visits<<" ms "<<clock()<<endl;
  savefile(string(argv[2])+to_string(step));
 }
}
