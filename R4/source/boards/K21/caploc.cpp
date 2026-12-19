#define main oldmain
#include "cap.cpp"
#undef main
// Only touch nets in the local conflict set.
struct Change {int id;vector<int> before;};
vector<Change> undo;
void setpath(int id,vector<int> p){
 auto&t=tasks[id];
 paint(t,-1);
 undo.push_back({id,move(t.path)});
 t.path=move(p);
 paint(t,1);
}
void revert(int start){
 while(undo.size()>start){
  auto &c=undo.back();auto&t=tasks[c.id];
  paint(t,-1);t.path=move(c.before);paint(t,1);undo.pop_back();
 }
}
int visiting[2000],displace=0,calls=0;
int badness[2000];
vector<int> conflicts(int self){
 vector<int> res;
 for(int i:order)if(i!=self&&!tasks[i].path.empty()&&check(tasks[i]))res.push_back(i);
 return res;
}
void punish(Task&t,int v){
 walk(t,[&](int p){
  for(int k:tdist)tr[p+k].hist+=v;
  for(int k:vdist)vi[p%A+k].hist+=v;
 },[&](int p){
  for(int k:bdist)vi[p+k].hist+=v*5;
  for(int k:vdist)for(int j=0;j<4;j++)tr[p+k+A*j].hist+=v*2;
 });
}
int steps,swapid;
bool attempt(int id,int depth,bool exchange){
 if(--steps<0)return false;
 calls++;
 auto&t=tasks[id];
 int start=undo.size();
 weight=12+rng()%6;vcost=260+rng()%160;bend=16+rng()%12;
 hard=true;hscale=0;
 auto p=route(t,depth==0?160000:85000);
 if(!p.empty()){setpath(id,move(p));return true;}
 hard=false;pen=250+rng()%550;hscale=10;
 if(depth>=3)return false;
 auto r=route(t,160000);
 if(r.empty())return false;
 setpath(id,move(r));
 auto bad=conflicts(id);
 if(bad.empty())return true;
 if(bad.size()>6-depth*2){revert(start);return false;}
 for(int b:bad)if(visiting[b]){revert(start);return false;}
 visiting[id]=1;
 shuffle(bad.begin(),bad.end(),rng);
 for(int b:bad)setpath(b,{});
 displace+=bad.size();
 punish(t,120);
 vector<int> missing;
 for(int b:bad){
  if(!attempt(b,depth+1,false))missing.push_back(b);
  if(missing.size()>int(exchange))break;
 }
 punish(t,-120);
 visiting[id]=0;
 if(missing.empty())return true;
 if(missing.size()==1&&exchange&&rng()%10<8){
  swapid=missing[0];return true;
 }
 revert(start);return false;
}
int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 string name=argv[2];
 int todo=0;
 for(int i=0;i<tasks.size();i++){order.push_back(i);todo+=tasks[i].path.empty();}
 assess(0);cout<<endl;
 for(int iter=0;iter<atoi(argv[3]);iter++){
  shuffle(order.begin(),order.end(),rng);
  visited=0;calls=0;displace=0;int swaps=0;
  vector<int> empty;
  for(int id:order)if(tasks[id].path.empty())empty.push_back(id);
  for(int id:empty){
   steps=20;swapid=-1;
   if(attempt(id,0,true)){
    undo.clear();
    if(swapid<0){todo--;cout<<clock()<<" solved "<<id<<" remain "<<todo<<endl;}
    else swaps++;
   }
  }
  cout<<iter<<" "<<calls<<" calls "<<displace<<" displaced "<<swaps<<" swaps ";
  int err=assess(0);cout<<endl;
  if(err!=todo)break;
  if(iter%5==0||!todo||iter+1==atoi(argv[3]))save(name+to_string(iter),tasks);
  if(!todo)break;
 }
}
