#include "fine.h"
void initgrid(){
 setup();load("fn5");
 for(string file:{"br.bridge","extra.bridge","newbr.bridge"}){
   ifstream f(file);string line;
   while(getline(f,line)){
     int n,i,j,p;stringstream st(line);
     if(!(st>>n>>i>>j))continue;
     Edge e{i,j};
     while(st>>p)e.path.push_back(p);
     paint(nets[n],-1);nets[n].edges.push_back(e);place(nets[n]);
   }
 }
}
void output(string name){
 for(int n:{87,99}){
   auto&v=nets[n].edges;while(v.back().i==-1)v.pop_back();
 }
 dump(name);
}


int nv(vector<int>&v){return count_if(v.begin(),v.end(),[](int p){return p>=V;});}

int lengthcost(const vector<int>&v){
 static int depth[]={0,47,143,190,110,80};
 int res=0;
 for(int i=1;i<v.size();i++)if(v[i]>=V&&i+1<v.size())res+=abs(depth[z(v[i+1])]-depth[z(v[i-1])]);else if(v[i]<V&&v[i-1]<V)res+=dist(v[i-1],v[i]);
 return res;
}
int netcost(Net&t,vector<int>&v){
 int s=scorepath(v,t.pair);
 if(!t.pair)return s+nv(v)*420;
 int old=0,other=0;
 for(auto&e:t.edges)old+=lengthcost(e.path);
 for(auto&e:nets[t.pair].edges)other+=lengthcost(e.path);
 if(t.edges.size()==1&&nets[t.pair].edges.size()==1){
   auto&b=nets[t.pair].edges.front().path;
   s+=abs(lengthcost(v)-lengthcost(b))*6+200*abs(nv(v)-nv(b));
 }
 for(int p:v)if(pref[p])s-=4;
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
 if(v.size()<4||e.j<0||v.size()<160&&nv(v)<2&&!t.pair)return 0;
 Net&o=nets[t.pair];
 bool diff=t.pair;
 vector<int> old=v;
 mergevias(t,v);
 tighten(t,v);
 auto accept=[&](vector<int>&alt){
  if(alt.empty()||!valid(t,alt))return;
  if(netcost(t,alt)>=netcost(t,v))return;
  if(nv(alt)>nv(v))return;
  if(!diff&&lengthcost(alt)>lengthcost(v)*1.10+280)return;
  if(diff&&t.edges.size()==1&&nets[t.pair].edges.size()==1){
   int goal=lengthcost(nets[t.pair].edges[0].path);
   if(abs(goal-lengthcost(alt))>abs(goal-lengthcost(v))+60)return;
  }
  v.swap(alt);
 };
 limited=true;
 weight=round%3==0?11:round%3==1?13:10;
 viaFee=round%3==0?1050:round%3==1?1900:750;
 bendfee=round%2==0?25:37;bond=diff?8:0;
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
 if(nv(v)>1||diff)attempt(0,v.size()-1,round%3==2?490000:275000);
 vector<int> vv;
 for(int i=0;i<v.size();i++)if(v[i]>=V)vv.push_back(i);
 for(int j=vv.size()-1;j>=0;j--){
   int l=max(0,vv[max(0,j-1)]-int(6+rng()%54)),r=min(int(v.size())-1,vv[j]+int(6+rng()%54));
   if(l>=r)continue;
   if(j&&z(v[l])==z(v[r]))attempt(l,r,33000);
   else if(j)attempt(l,r,18000);
 }
 if(v.size()>120){
  for(int i=0;i+30<v.size();i+=30+rng()%45){
   int r=min((int)v.size()-1,(int)i+int(58+rng()%90));
   if(z(v[i])==z(v[r])&&dist(v[i],v[r])>10*(r-i)-20)continue;
   attempt(i,r,8400);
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
   if(!plane(n)&&n!=761&&n!=766&&n!=310&&n!=197&&n!=200&&n!=256&&n!=257){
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
