#include "finbase.h"
#include <sstream>
mt19937 rng(174);
void place(Net&t){
 for(Edge&e:t.edges){
  e.self.clear();
  for(int p:e.path)e.self.push_back(occ[t.k][p].used);
 }
 paint(t,1);
 for(Edge&e:t.edges)for(int j=0;j<e.path.size();j++)e.self[j]=occ[t.k][e.path[j]].used-e.self[j];
}
int temp1,temp2;
void setup(){
 init();
 temp1=pads.size();temp2=temp1+1;
 pads.resize(temp2+1);pads[temp1].mask=pads[temp2].mask=1;
}
bool clash(int k,int p){return occ[k][p].used;}
int energy(vector<int>&v,int k,int &bad){
 int g=0,last=0;
 bad=0;
 for(int i=0;i<v.size();i++){
   int p=v[i];g+=hist[p];
   if(p>=V)g+=viaFee,last=0;
   else if(i&&v[i-1]<V){
     int d=p-v[i-1];g+=10+4*(abs(d)!=1&&abs(d)!=W)+(last&&last!=d?22:0);
     last=d;
   }
   if(clash(k,p))g+=p>=V?vcost:tcost,bad++;
 }
 return g;
}
int changes,localchanges;
bool local(Net&t,Edge&e,int first,int last,int margin,bool strict){
 auto&v=e.path;int left=first-margin,right=last+margin;
 while(left>=0&&(v[left]>=V||clash(t.k,v[left])))left--;
 while(right<v.size()&&(v[right]>=V||clash(t.k,v[right])))right++;
 left=max(0,left);right=min(right,(int)v.size()-1);
 if(left>=right||v[right]>=V||clash(t.k,v[left])||clash(t.k,v[right])||v[left]==v[right])return false;
 pads[temp1].p=v[left];pads[temp2].p=v[right];
 Edge seg{temp1,temp2};
 limited=true;int w=weight;weight=12;
 bool ok=search(t,seg,margin>29?16000:4800,strict);
 limited=false;weight=w;
 if(!ok)return false;
 vector<int> res(v.begin(),v.begin()+left);
 res.insert(res.end(),seg.path.begin(),seg.path.end());
 res.insert(res.end(),v.begin()+right+1,v.end());
 int a,b;
 int g1=energy(v,t.k,a),g2=energy(res,t.k,b);
 if(g2>=g1&&b>=a)return false;
 v.swap(res);localchanges++;return true;
}
void localfix(Net&t,Edge&e,bool strict){
 int m=7+rng()%28;
 int k=t.k;
 auto&v=e.path;
 if(v.size()<12||v.empty())return;
 for(int i=0;i<v.size();){
  if(!clash(k,v[i])){i++;continue;}
  int last=i;
  while(last+1<v.size()&&clash(k,v[last+1]))last++;
  if(last-i<100&&local(t,e,i,last,m,strict))i+=m+1;
  else i=last+1;
 }
}
int capsoft=160000;
void fix(Net&t,bool strict,bool start=false){
 int k=t.k,n=t.n;
 favor(t,true);
 t.fail=0;
 vector<int> existing;
 if(plane(n)){
  for(int i:t.pts)if(pads[i].mask==255&&pads[i].ref!="SP8")ownpad(i),existing.push_back(i);
 }
 for(auto&e:t.edges){
  auto&v=e.path;
  bool skip=false;
  if(e.j<0){
    for(int u:existing)if(joint(e.i,u)){skip=true;break;}
  }else skip=joint(e.i,e.j);
  if(skip)v={pads[e.i].p};
  else{
   bool lost=v.empty()||(!owner[v.back()]&&(e.j<0?v.back()<V:
       (v.back()!=pads[e.j].p&&!(pads[e.j].mask==255&&v.back()%S==pads[e.j].p))));
   bool prob=false;
   for(int p:v)if(p>=V&&ownvia[p-V])lost=true;
   for(int p:v)if(clash(k,p))prob=true;
   if(!lost&&prob&&e.j>=0){
     localfix(t,e,strict);
     prob=false;for(int p:v)if(clash(k,p))prob=true;
   }
   if(lost||prob){
    vector<int> old;old.swap(v);
    changes++;
    bool ok=false;
    if(strict)ok=search(t,e,e.j<0?20000:310000,true);
    else{
      if(start)ok=search(t,e,e.j<0?4000:32000,true);
      if(!ok){
       limited=!lost&&e.j>=0&&old.size()>110;
       ok=search(t,e,e.j<0?24000:lost?650000:(rng()%5==0?75000:12000),false);
       limited=false;
      }
    }
    if(!lost&&!strict){
     int a,b;
     if(!ok||energy(old,k,a)<energy(v,k,b)&&b>=a)old.swap(v);
    }
   }
  }
  if(v.empty()){t.fail++;if(e.j>=0)ownpad(e.i);continue;}
  ownpad(e.i);if(e.j>=0)ownpad(e.j);
  for(int p:v)own(p);existing.push_back(e.i);
 }
 favor(t,false);clearown();
}
vector<int> work;
int scan(bool bump){
 int total=0,count=0,fail=0;
 work.clear();
 for(int n:order){
  auto&t=nets[n];t.conf=0;
  for(auto&e:t.edges){
    e.bad=0;
    for(int j=0;j<e.path.size();j++){
      int p=e.path[j];
      if(occ[t.k][p].used>e.self[j]){
        if(bump)history(p,p>=V?230:30);
        e.bad++;count++;
      }
    }
    if(e.bad)t.conf++,total++;
  }
  if(t.fail||t.conf)work.push_back(n);
  fail+=t.fail;
 }
 cerr<<iteration<<" pending "<<work.size()<<" cf "<<total<<" cells "<<count<<" fail "<<fail<<" changes "<<changes<<" local "<<localchanges<<" visited "<<visits<<" ms "<<clock()<<endl;
 return total;
}
void dump(string name){
 ofstream f(name+".raw");
 for(int n:order)for(auto&e:nets[n].edges){
   f<<n<<" "<<e.i<<" "<<e.j;
   for(int p:e.path)f<<" "<<p;
   f<<"\n";
 }
}
void load(string name){
 ifstream f(name+".raw");
 for(int n:order)for(auto&e:nets[n].edges){
   string line;getline(f,line);stringstream s(line);
   int a,b,c,p;
   if(!(s>>a>>b>>c)||a!=n||e.i!=b||e.j!=c)abort();
   e.path.clear();
   while(s>>p)e.path.push_back(p);
   if(!e.path.size())nets[n].fail++;
 }
 for(int n:order)place(nets[n]);
}
void legal(string name){
 vector<Net> backup;
 vector<int> seq=work;
 sort(seq.begin(),seq.end(),[](int a,int b){return nets[a].len>nets[b].len;});
 for(int n:seq){
   Net&t=nets[n];backup.push_back(t);
   paint(t,-1);
   if(check(t,false))fix(t,true);
   check(t,false);
   place(t);
 }
 dump(name+"legal");
 save(name);
 for(auto&t:backup){
   paint(nets[t.n],-1);
   nets[t.n]=move(t);paint(nets[t.n],1);
 }
}
int oldmain(int argc,char**argv){
 int rounds=atoi(argv[1]);
 string name=argv[2];setup();
 weight=15;viaFee=395;
 work=order;
 if(argc>3){load(argv[3]);scan(false);}
 for(iteration=0;iteration<rounds;iteration++){
  visits=changes=localchanges=0;
  tcost=min(850,170+iteration*9);vcost=tcost*5;
  for(int n:work){
    Net&t=nets[n];
    if(iteration||argc>3)paint(t,-1);
    if(!iteration||check(t,false))fix(t,false,!iteration&&argc<4);
    place(t);
  }
  int cf=scan(true);
  if(iteration%15==4||iteration+1==rounds||!cf){
    string fn=name+to_string(iteration);
    dump(fn);legal(fn);
  }
  if(!cf&&work.empty())break;
  shuffle(work.begin(),work.end(),rng);
 }
}
