#include "tune.h"
int edgecost(const Path&p){
 int val=0,dir=0,pr=-1;
 for(int u:p){
 if(pr>=0){
 int dd=u-pr;
 if(abs(dd)>=S){
 int pt=u%S;
 val+=(ownVia[pt]?8:viaCost+vip[pt]*55)+charge(N+pt)*6;dir=0;
 }else{
 val+=(own[u]?4:10)+((abs(dd)!=1&&abs(dd)!=W)?4:0)+(dd!=dir&&dir?turnCost:0)+layerfee[u/S];dir=dd;
 }}
 val+=charge(u);pr=u;
 }
 return val;
}
void normalize(Job&t){
 auto&p=t.p;
 if(!p.size())return;
 if(p.front()%S!=A[t.i].p&&p.back()%S==A[t.i].p)reverse(p.begin(),p.end());
}
bool safe(const Path&p){
 vector<int>holes;int pr=-1;
 for(int u:p){
 if(pr>=0&&abs(pr-u)>=S){
 int a=u%S;
 for(int b:holes)if(a!=b){
 int x=a%W-b%W,y=a/W-b/W;if(x*x+y*y<31)return false;}
 holes.push_back(a);}
 pr=u;}
 return true;
}
vector<int>places(const Path&p){
 vector<int>c;
 for(int k=0;k<p.size();k++){
 int u=p[k];if(occ[u].cnt)c.push_back(k);
 if(k&&abs(p[k-1]-u)>=S&&occ[N+u%S].cnt)c.push_back(k);}
 return c;
}
int reroute(Job&t,int span,int gap,int limit,bool onlybetter){
 auto&p=t.p;
 if(t.j<0||p.empty())return 0;
 vector<int>pos=places(p);int ct=0;
 for(int r=(int)pos.size()-1;r>=0;){
 int j=pos[r],i=j;
 while(r>0&&i-pos[r-1]<gap)i=pos[--r];
 --r;
 i=max(0,i-span);j=min(int(p.size()-1),j+span);
 while(i>0&&abs(p[i]-p[i-1])>=S)--i;
 while(j+1<p.size()&&abs(p[j+1]-p[j])>=S)++j;
 if(i==0&&j==p.size()-1&&p.size()>180)continue;
 cap=limit;mode=0;
 Path a=search(t,i==0?-1:p[i],j==p.size()-1?-1:p[j]);
 if(a.empty())continue;
 Path b(p.begin(),p.begin()+i);
 b.insert(b.end(),a.begin(),a.end());b.insert(b.end(),p.begin()+j+1,p.end());
 if(safe(b)&&(!onlybetter||edgecost(b)<edgecost(p)))p=move(b),ct++;
 }
 return ct;
}
void fix(Job&t,bool all){
 mine(t,-1);
 hfactor=12+rng()%3;
 int span=9+rng()%19;
 reroute(t,span,span*2+3,10000,true);
 if(conflicts(t)){
 if(!all&&t.p.size()>130){
 int span=38+rng()%49;
 reroute(t,span,2*span+7,24000,true);
 }
 if(all||t.p.size()<155||t.j<0){
 hfactor=13+rng()%4;mode=rng()%3;cap=t.p.size()<155?24000:80000;
 auto p=search(t);
 if(p.size()&&safe(p)&&(edgecost(p)<edgecost(t.p)||rng()%12==0))t.p=move(p);
 }}
 mine(t,1);
}
void readall(string path,bool clean){
 load(path);
 for(int i=0;i<T.size();i++){
 auto&t=T[i];normalize(t);
 if(clean&&t.drop)put(i,{});
 }
}
#ifndef LIB
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);
 int best=9999;
 for(iter=0;iter<iters;iter++){
 layerfee[1]=3;expd=0;
 int added=0,r=0;
 if(iter==0||iter%9==0){
 for(int i=0;i<T.size();i++)if(T[i].p.empty()){
  hard=false;cap=180000;penalty=iter?42:87;
  Path p=attempt(i,3);
  if(!p.empty()&&safe(p)){put(i,p);added++;}
 }}
 penalty=min(400,60+iter*7);
 shuffle(order.begin(),order.end(),rng);
 for(int n:order){
 unnet(n);
 for(int i:jobs[n]){
 Job&t=T[i];
 if(!t.p.empty()&&conflicts(t)){
 fix(t,rng()%4==0);
 r++;
 }}
 renet(n);
 }
 cerr<<iter<<" add "<<added<<" r "<<r<<" exp "<<expd;
 int cur=score(tag,true);
 if(cur<best){best=cur;dump(tag);}
 if(iter%10==0)dump(tag+to_string(iter));
 cerr<<" time "<<clock()/1000.<<endl;
 if(!cur)break;
 }
}
#endif

void clean(Job&t){
 Path b;map<int,int>seen;
 for(int u:t.p){
 if(seen.count(u)){
 int a=seen[u];
 while(b.size()>a+1){seen.erase(b.back());b.pop_back();}
 }else{seen[u]=b.size();b.push_back(u);}
 }
 if(!b.size())return;
 t.p=move(b);
}
