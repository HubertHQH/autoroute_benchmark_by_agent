#define SUB
#include "legal.cpp"
vector<int> holesOf(const vector<int>& path){
 vector<int> h;
 for(int i=1;i<path.size();i++)if(path[i]/S!=path[i-1]/S)h.push_back(path[i]%S);
 return h;
}
bool holeOK(vector<int>&holes){
 for(int i=1;i<holes.size();i++)for(int j=0;j<i;j++)if(hypot(X(holes[i])-X(holes[j]),Y(holes[i])-Y(holes[j]))<9)return false;
 return true;
}
int score(int n,const vector<int>&p,const vector<int>&holes){
 int x=0,last=0;
 for(int i=0;i<p.size();i++){
 int a=p[i];
 if(i){
 int b=p[i-1];
 if(a/S==b/S){
 x+=((abs(a-b)==1||abs(a-b)==W)?10:14)+(a/S==4?4:0)+(last&&last!=a-b?bend:0);
 last=a-b;
 }else last=0;
 }
 if(collision(a,n))x+=penalty;
 x+=spaceMap[a].hist*hscale;
 }
 for(int a:holes)x+=vc(a,n)+viaCost;
 return x;
}
bool patch(Route&r,int l,int u,int lim,bool rev,bool accept){
 Route z(-1,r.n,r.line[l],r.line[u],0);
 if(!search(z,lim,rev))return false;
 if(!rev)reverse(z.line.begin(),z.line.end());
 vector<int> line(r.line.begin(),r.line.begin()+l);
 line.insert(line.end(),z.line.begin(),z.line.end());
 line.insert(line.end(),r.line.begin()+u+1,r.line.end());
 // remove backtracks and closed loops
 vector<int> clean;
 for(int p:line){
 if(cost[p]){
 while(clean.back()!=p){cost[clean.back()]=0;clean.pop_back();}
 }else clean.push_back(p),cost[p]=1;
 }
 for(int p:clean)cost[p]=0;
 auto h=holesOf(clean);
 if(!holeOK(h))return false;
 if(!accept&&score(r.n,clean,h)>=score(r.n,r.line,r.holes))return false;
 r.line.swap(clean);r.holes.swap(h);return true;
}
bool local(Route&r,int budget,bool accept){
 int L=r.line.size(),lo=L,hi=-1;
 for(int i=0;i<L;i++){
 int p=r.line[i];
 if(collision(p,r.n))lo=min(lo,i),hi=i;
 if(i&&p/S!=r.line[i-1]/S&&collision(V+p%S,r.n))lo=min(lo,i-1),hi=i;
 }
 if(hi<0)return true;
 int span=10+rng()%budget;
 int a=max(0,lo-span),b=min(L-1,hi+span);
 if(a<8)a=0;
 if(b>L-9)b=L-1;
 return patch(r,a,b,55000,rng()%2,accept);
}
#ifndef PATCH
int main(int argc,char**argv){
 start();restore(argv[1]);
 int best=99999;
 layerCount=5;
 int times=atoi(argv[3]);
 rng.seed(atoi(argv[4]));
 for(int iter=0;iter<times;iter++){
 vector<int> order;
 for(auto&r:R)if(r.line.empty()||conflict(r,0))order.push_back(r.id);
 shuffle(order.begin(),order.end(),rng);
 penalty=min(670,200+iter*6);weight=121+rng()%43;
 int m=0;
 for(int id:order){
 auto&r=R[id];
 if(r.line.size()&&!conflict(r,0))continue;
 paint(r,-1);
 bool ok=false;
 if(r.b>=0&&r.line.size()&&rng()%6>0){
 ok=local(r,rng()%3?65:150,false);
 if(!ok&&rng()%2)ok=local(r,120,false);
 }
 if(!ok){
 Route x=r;
 if(search(x,120000,rng()%2)){
 if(!r.line.size()||score(r.n,x.line,x.holes)<score(r.n,r.line,r.holes)||rng()%9==0)swap(x,r),ok=true;
 }}
 m+=ok;
 paint(r,1);
 }
 int k=0,c=0;
 for(auto&r:R){
 int n=conflict(r,12+iter%14);
 if(n||!r.line.size())k++;c+=n;
 }
 cerr<<iter<<" "<<clock()/1000.<<" changes "<<m<<" conflict "<<k<<" cells "<<c<<endl;
 if(k*10+c<best||iter%20==0||iter+1==times){
 save(string(argv[2])+to_string(iter));best=min(best,k*10+c);
 }
 if(!k)break;
 }}
#endif
