#define INCLUDE_OPT
#include "opt.cpp"
vector<Edge> bridges;
int zone[B],sz[B],parent[B];
int findroot(int p){while(p!=parent[p])p=parent[p]=parent[parent[p]];return p;}
void join(int i,int j){
 i=findroot(i);j=findroot(j);
 if(i==j)return;
 if(sz[i]<sz[j])swap(i,j);
 parent[j]=i;sz[i]+=sz[j];
}
vector<int> terminals;
int mainid,hits;
double grow=.302;
void raster(int n){
 int layer=4-n;terminals.clear();
 for(int p=0;p<B;p++)zone[p]=x(p)<8||x(p)>W-9||y(p)<8||y(p)>H-9?-1:0;
 for(auto&t:P)if(t.m==15){
 if(t.n==n){terminals.push_back(t.p);continue;}
 for(int j=max(0,y(t.p)-int(8+t.h/2/S));j<=min(H-1,y(t.p)+int(8+t.h/2/S));++j)
 for(int k=max(0,x(t.p)-int(8+t.w/2/S));k<=min(W-1,x(t.p)+int(8+t.w/2/S));++k){
 int p=j*W+k;
 double a=max(0.,abs(xx(p)-t.a)-t.w/2+t.r),b=max(0.,abs(yy(p)-t.b)-t.h/2+t.r);
 double dis=sqrt(a*a+b*b)-t.r;
 if(dis<grow)zone[p]=-1;
 }
 }
 vector<int> masks[600];
 for(int w:{200,250,300,350,400,450,V})for(int j=-8;j<=8;++j)for(int k=-8;k<=8;++k)
 if(hypot(j,k)*S<grow+w*.0005)masks[w].push_back(j*W+k);
 for(auto*es:{&E,&bridges})for(auto&e:*es)visit(e,[&](int p,bool v){
 if(e.n==n){if(v)terminals.push_back(p);return;}
 if(v||z(p)==layer)for(int d:masks[v?V:e.width])zone[p%B+d]=-1;
 });
 int id=0;mainid=0;
 vector<int> buf;
 for(int p=0;p<B;p++)if(zone[p]==0){
 ++id;buf.clear();buf.push_back(p);zone[p]=id;
 for(int k=0;k<buf.size();++k){
 int u=buf[k];
 for(int j:{u-1,u+1,u-W,u+W})if(!zone[j])zone[j]=id,buf.push_back(j);
 }
 sz[id]=buf.size();parent[id]=id;
 if(sz[id]>sz[mainid])mainid=id;
 }
 for(auto&e:bridges)if(e.n==n){
 int u=zone[e.r[0]%B],v=zone[e.r.back()%B];
 if(u>0&&v>0)join(u,v);
 }
 mainid=findroot(mainid);
 for(int p=0;p<B;p++)if(zone[p]>0)zone[p]=findroot(zone[p]);
 hits=0;
 for(int p:terminals)if(zone[p]!=mainid)hits++;
 fprintf(stderr,"plane %d size %d regions %d out %d %.1f\n",n,sz[mainid],id,hits,sec());
}
void staticall(int width){
 setup(width);
 for(int i=first;i<E.size();i++)fix(E[i],width);
 for(auto&e:bridges)fix(e,width);
}
int needle[B];
bool accessible(int p){return !T[p].pad&&x(p)>=10&&x(p)<=W-11&&y(p)>=10&&y(p)<=H-11;}
bool link(int start,int n,int width,bool extra){
 int lid=zone[start],pl=4-n;
 if(lid<=0)return false;
 for(int p:seen)D[p]=0;seen.clear();q.clear();
 auto push=[&](int p,int g,int prev){
 if(D[p]&&D[p]<=g)return;
 if(!D[p])seen.push_back(p);
 D[p]=g;prevp[p]=prev;q.push({g,g,p});
 };
 for(int p:terminals)if(zone[p]==lid){
 for(int l=0;l<4;l++)if(l!=pl)push(p+l*B,l<2?1:700,-1);
 }
 if(extra)for(int p=0;p<B;p++)if(zone[p]==lid&&accessible(p)){
 for(int l=0;l<4;l++)if(l!=pl)push(p+l*B,l<2?550:1250,-2);
 }
 int best=3000,end=-1;bool endvia=false;
 int lim=450000;
 while(!q.empty()&&lim--){
 auto [f,g,p]=q.top();q.pop();if(g!=D[p])continue;
 if(g>=best)break;
 D[p]=-1;
 int u=p%B;
 if(zone[u]==mainid){
 if(needle[u]){best=g;endvia=false;end=p;break;}
 if(g+430<best&&accessible(u)){best=g+430;endvia=true;end=p;}
 }
 int pre=prevp[p];
 for(int i=0;i<8;i++){
 int v=p+delta[i];
 if(block(C[v].pad,n)||x(v)<10||x(v)>W-11||y(v)<10||y(v)>H-11)continue;
 push(v,g+10+i%2*4+(pre>=0&&p-pre!=delta[i]?30:0),p);
 }
 }
 if(end<0)return false;
 Path r;if(endvia)r.push_back(end%B+pl*B);
 int p=end;
 while(p>=0){r.push_back(p);p=prevp[p];}
 if(p==-2)r.push_back(r.back()%B+pl*B);
 if(p==-2&&endvia&&dist(end,r.back())<75)return false;
 Edge br={0,0,0,n,r,width};
 bridges.push_back(br);fix(br,width);
 fprintf(stderr,"bridge %d %d %.2f,%.2f %.2f,%.2f %d steps %d new\n",n,width,xx(r.front()),yy(r.front()),xx(r.back()),yy(r.back()),(int)r.size(),endvia+(p==-2));
 for(int t:terminals)if(zone[t]==lid)needle[t]=1;
 for(int u=0;u<B;u++)if(zone[u]==lid)zone[u]=mainid;
 return true;
}
int connectplane(int n,int width,bool extra){
 raster(n);
 if(!hits)return 0;
 for(int p:terminals)needle[p]=zone[p]==mainid;
 int failed=0;
 for(int p:terminals)if(zone[p]!=mainid){
 if(!link(p,n,width,extra)){
 fprintf(stderr,"island %d %.2f,%.2f size %d\n",n,xx(p),yy(p),zone[p]>0?sz[zone[p]]:0);failed++;
 }
 }
 for(int p:terminals)needle[p]=0;
 return failed;
}
void solve(){
 staticall(350);
 int a=connectplane(1,350,true),b=connectplane(2,350,true);
 if(a||b||bridges.size()){
 staticall(200);connectplane(1,200,true);connectplane(2,200,true);
 }
 connectplane(1,200,true);connectplane(2,200,true);raster(1);raster(2);
}
#ifndef INCLUDE_PLANES
int main(int argc,char**argv){
 init();load(argv[1]);if(argc>3)grow=atof(argv[3]);
 solve();
 for(auto&e:bridges)E.push_back(e);
 save(argv[2]);
}
#endif

