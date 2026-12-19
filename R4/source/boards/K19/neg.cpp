#include "base.h"
using Path=vector<int>;
vector<int> same[1000],fringe[9],vfringe[9];
int layers=2,viaCost=350,dirCost=3,turnCost=20,innerCost=5,iter=0,pen=30;
int nbr(int delta){for(int j=0;j<8;j++)if(dirs[j]==delta)return j;return 8;}
void setup(){
 init();
 for(int i=0;i<edges.size();i++)same[edges[i].net()].push_back(i);
 for(int k=0;k<=8;k++){
 for(int r:{4,7})
 for(int y=-r;y<=r;y++)for(int x=-r;x<=r;x++){
 int u=x+(k==8?0:dirs[k]%W),v=y;
 if(k!=8){v+=(dirs[k]+W/2+W)/W-1;u=x+dirs[k]-(v-y)*W;}
 if(x*x+y*y<r*r&&(k==8||u*u+v*v>=r*r))(r==4?fringe[k]:vfringe[k]).push_back(x+y*W);
 }}
}
void occupy(const Path& path,int inc){
 int last=-100000000;
 for(int k:path){
 if(k>=V){
 for(int d:st10)cell[k+d].cnt+=inc;
 for(int z=0;z<layers;z++)for(int d:st7)cell[k-V+z*L+d].cnt+=inc;
 }else{
 int i=nbr(k-last);
 for(int d:fringe[i])cell[k+d].cnt+=inc;
 for(int d:vfringe[i])cell[k%L+V+d].cnt+=inc;
 }
 last=k;
 }
}
void self(const Path& path,int inc){
 for(int k:path){
 if(k>=V)for(int d:st10)cell[k+d].own-=inc;
 else cell[k].own+=inc;
 }
}
struct Q{int k,g;};
const int B=100000;
vector<Q> q[B];vector<int> touched,used;
long long visits=0;
int turn(int d,int i){
 if(!d||d==dirs[i])return 0;
 return (d==dirs[(i+1)&7]||d==dirs[(i+7)&7])?turnCost:turnCost*3;
}
Path solve(Edge &e,int limit,bool rev,int heur,bool hard=false){
 P a=pads[e.i],b=e.j<0?a:pads[e.j];int n=a.n;
 bool plane=e.j<0;
 if(rev&&!plane)swap(a,b);
 int lo=B,hi=-1,end=-1,answer=100000000;
 auto push=[&](int k,int g,int prev){
 auto &c=cell[k];
 if((c.obs&&c.obs!=n)||(c.g&&c.g<=g))return;
 if(c.cnt){if(hard)return;g+=pen+min(3,int(c.cnt)-1)*pen/3;}
 g+=c.hist;
 if(c.g&&c.g<=g)return;
 if(!c.g)touched.push_back(k);
 c.g=g;c.prev=prev;
 int h=0;
 if(!plane){
 int x=abs(k%W-b.x),y=abs(k%L/W-b.y),z=k/L;
 h=(oct(x,y)*heur)/10;
 if(b.l!=3&&!(b.l&(1<<z)))h+=viaCost*9/10;
 }
 int f=min(B-1,(g+h)>>2);
 if(q[f].empty())used.push_back(f);
 lo=min(f,lo);hi=max(f,hi);
 q[f].push_back({k,g});};
 for(int z=0;z<layers;z++)if(a.l==3||a.l&(1<<z))push(a.pos()+z*L,1,-1);
 int count=0;
 while(lo<=hi&&++count<limit){
 if(q[lo].empty()){lo++;count--;continue;}
 if(plane&&lo*4>=answer)break;
 auto [k,g]=q[lo].back();q[lo].pop_back();
 auto &c=cell[k];
 if(c.g!=g)continue;
 c.g=-g;
 int xy=k%L,z=k/L;
 if(!plane&&xy==b.pos()&&(b.l==3||b.l&(1<<z))){end=k;break;}
 int diff=c.prev<0||c.prev>=V?0:k-c.prev;
 for(int i=0;i<8;i++){
 int p=k+dirs[i];auto &t=cell[p];
 if((t.obs&&t.obs!=n)||(t.g&&t.g<=g))continue;
 int cost=(i&1?14:10)+(z==2?innerCost:((z==0&&i%4==0)||(z==1&&i%4==2)?dirCost:0))+turn(diff,i);
 if(t.own)cost=min(cost,6);
 push(p,g+cost,k);
 }
 auto &v=cell[xy+V];
 if((!v.obs||v.obs==n)&&!v.own&&!(hard&&v.cnt)){
 int gv=g+v.hist+(v.cnt?(9+min(3,int(v.cnt)-1)*2)*pen:0);
 if(plane){if(gv<answer)answer=gv,end=k;}
 else if(c.prev<V){
 for(int j=0;j<layers;j++)if(j!=z)push(xy+j*L,gv+viaCost,xy+V+z*L);
 }
 }
 }
 Path res;
 if(end!=-1){
 if(plane)res.push_back(end%L+V);
 for(int k=end;k>=0;){
 res.push_back(k);k=cell[k].prev;
 if(k>=V){res.push_back(k%L+V);k-=V;}
 }}
 visits+=count;
 for(int k:used)q[k].clear();used.clear();
 for(int k:touched)cell[k].g=0;touched.clear();
 return res;
}
void write(FILE*f,int n,const Path&path){
 for(int i=0;i<path.size();){
 int k=path[i];if(k>=V){fprintf(f,"%d 2 %d %d 0 0\n",n,k%W,k%L/W);i++;continue;}
 if(i+1==path.size()||path[i+1]>=V){i++;continue;}
 int diff=path[i+1]-k;
 while(i+1<path.size()&&path[i+1]-path[i]==diff)i++;
 int j=path[i];
 fprintf(f,"%d %d %d %d %d %d\n",n,k/L==2?3:k/L,k%W,k%L/W,j%W,j%L/W);
 }
}
void save(string name,bool partial){
 FILE*f=fopen(name.c_str(),"w");
 FILE*p=fopen((name+".paths").c_str(),"w");
 for(int i=0;i<edges.size();i++){
 Edge&e=edges[i];
 if(!partial||!e.conf)write(f,e.net(),e.path);
 fprintf(p,"%d %d %d",i,e.conf,(int)e.path.size());
 for(int k:e.path)fprintf(p," %d",k);
 fprintf(p,"\n");
 }
 fclose(f);fclose(p);
}
mt19937 rng(272);
void hist(int k,int step){
 if(k>=V){
 for(int y=-5;y<=5;y++)for(int x=-5;x<=5;x++){
 int d=x*x+y*y;if(d>25)continue;
 auto &h=cell[k+x+y*W].hist;h=min(12000,h+step*(26-d)/2);
 }
 }else{
 for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
 int d=x*x+y*y;if(d>4)continue;
 auto &h=cell[k+x+y*W].hist;h=min(2000,h+(step*(5-d)+3)/6);
 }
 }
}
int measure(int step){
 int total=0,nc=0,nv=0,nlen=0,nfail=0;
 vector<int> conflicts;
 for(auto &v:same)if(!v.empty()){
 for(int i:v)occupy(edges[i].path,-1);
 for(int i:v){
 Edge&e=edges[i];e.bad=0;e.conf=0;
 for(int k:e.path){
 if(k>=V)nv++;else nlen++;
 if(cell[k].cnt){
 total++; e.bad+=k>=V?12:1;
 if(step)hist(k,step);
 }
 }
 if(e.path.empty())nfail++,e.bad=1;
 if(e.bad)conflicts.push_back(i);
 }
 for(int i:v)occupy(edges[i].path,1);
 }
 sort(conflicts.begin(),conflicts.end(),[](int i,int j){return edges[i].bad>edges[j].bad;});
 for(int i:conflicts){
 Edge&e=edges[i];auto &v=same[e.net()];
 for(int j:v)if(!edges[j].conf)occupy(edges[j].path,-1);
 for(int k:e.path)if(cell[k].cnt){e.conf=1;break;}
 if(e.path.empty())e.conf=1;
 nc+=e.conf;
 for(int j:v)if(!edges[j].conf)occupy(edges[j].path,1);
 }
 for(int i:conflicts)if(edges[i].conf)occupy(edges[i].path,1);
 printf("%3d %.2f s pen %d missed %d involved %d cell %d unr %d via %d length %d visits %.2fM\n",iter,clock()*.001,pen,nc,(int)conflicts.size(),total,nfail,nv,nlen,visits*1e-6);fflush(stdout);visits=0;
 return nc;
}
int main(int argc,char**argv){
 string name=argv[1];layers=atoi(argv[2]);int rounds=atoi(argv[3]);
 setup();int best=100000;
 vector<int> order;
 for(int i=0;i<edges.size();i++)order.push_back(i);
 for(iter=0;iter<rounds;iter++){
 pen=min(500,12+iter*5);
 if(iter)shuffle(order.begin(),order.end(),rng);
 for(int i:order){
 auto &e=edges[i];int n=e.net();if(iter&&!e.bad)continue;
 auto &v=same[n];
 for(int j:v){occupy(edges[j].path,-1);if(j!=i)self(edges[j].path,1);}
 int h=e.d>6000?14:12;
 auto path=solve(e,iter==0?500000:350000,iter&&rng()%2,h+(iter>0?rng()%3:0));
 if(path.size())e.path=move(path);
 for(int j:v){occupy(edges[j].path,1);if(j!=i)self(edges[j].path,-1);}
 }
 int cnt=measure(3);
 if(cnt<best){save(name,true);best=cnt;}
 if(iter%5==0||iter==rounds-1)save(name+".last",true);
 if(cnt==0)break;
 }
}
