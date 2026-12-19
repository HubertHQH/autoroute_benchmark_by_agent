const int W=1024,S=W*W;
int idx(P p){return int(round((p.x-30)*10))+W*int(round((p.y-30)*10));}
P pt(int i){return {30+(i%W)*.1,30+(i/W)*.1};}
int grid[4][S],pre[S],costs[S],seen[S],mark;
void block(int i){
 auto g=obs[i];if(!(g.l&60))return;
 double lim=max(g.r+R+C,g.d?g.d+R+H:0.);
 double r=lim+max(g.h.x,g.h.y)+.02;
 for(int x=max(0,int((min(g.a.x,g.b.x)-30-r)*10));x<=int((max(g.a.x,g.b.x)-30+r)*10);x++)
 for(int y=max(0,int((min(g.a.y,g.b.y)-30-r)*10));y<=int((max(g.a.y,g.b.y)-30+r)*10);y++){
 int k=y*W+x;P p=pt(k);
 if(g.dist(p,p)<sq(lim+.0036))for(int j=0;j<4;j++)if(g.l&(4<<j))grid[j][k]=g.n?g.n:-1;
 }
}
int dx[]={1,W+1,W,W-1,-1,-1-W,-W,1-W};
struct Node{int f,g,k;bool operator<(const Node&b)const{return f>b.f;}};
bool path(int n,int j,int a,int b){
 auto h=[&](int k){int x=abs(k%W-b%W),y=abs(k/W-b/W);return 12*max(x,y)+5*min(x,y);};
 auto &m=grid[j];mark++;priority_queue<Node> q;
 if(m[a]||m[b])return false;
 q.push({0,0,a});seen[a]=mark;costs[a]=0;pre[a]=0;
 int count=0;
 while(!q.empty()&&count++<22000){
 Node t=q.top();q.pop();int k=t.k;
 if(k==b){
 vector<P> v{pt(b)};
 while(k!=a){int d=pre[k];while(k!=a&&pre[k]==d)k-=d;v.push_back(pt(k));}
 for(int i=1;i<v.size();i++)if(!ok(n,4<<j,v[i-1],v[i],R))return false;
 for(int i=1;i<v.size();i++)track(n,4<<j,v[i-1],v[i]);return true;
 }
 if(t.g!=costs[k])continue;
 for(int u=0;u<8;u++){
 int d=dx[u],e=k+d;if(m[e])continue;
 int c=t.g+10+4*(u&1)+(d!=pre[k]?13:0);
 if(seen[e]==mark&&costs[e]<=c)continue;
 costs[e]=c;seen[e]=mark;pre[e]=d;q.push({c+h(e),c,e});
 }
 }return false;
}
int fan(int i,P target){
 auto g=obs[i];int n=g.n;
 vector<pair<double,int>> c;
 int z=idx(g.a);
 for(int x=-15;x<=15;x++)for(int y=-15;y<=15;y++){
 int k=z+x+y*W;P p=pt(k);
 if((p-g.a).norm()<.14||g.dist(p,p)<sq(g.r+.18))continue;
 c.push_back({(p-g.a).len()+.18*(p-target).len()+.2*min({abs(p.x-g.a.x),abs(p.y-g.a.y),abs(abs(p.x-g.a.x)-abs(p.y-g.a.y))}),k});
 }
 sort(c.begin(),c.end());
 for(auto [cst,k]:c){
 P p=pt(k);
 if(!ok(n,ALL,p,p,V,D))continue;
 for(int u=0;u<2;u++){P a=bend(g.a,p,u);
 if(ok(n,g.l,g.a,a,R)&&ok(n,g.l,a,p,R))return k;}
 }return 0;
}
void inner(){for(auto&m:grid)fill(m,m+S,-1);
 for(int i=6;i<955;i++)for(int j=6;j<897;j++)if(inside(pt(i+j*W),R))for(auto&m:grid)m[i+j*W]=0;
 for(int i=0;i<obs.size();i++)block(i);
 vector<tuple<double,int,int>> pairs;
 for(int i=0;i<np;i++)if(obs[i].n&&!plane.count(obs[i].n))for(int j:nets[obs[i].n])if(j<i&&root(i)!=root(j))pairs.push_back({(obs[i].a-obs[j].a).len(),i,j});
 sort(pairs.begin(),pairs.end());
 int done=0;
 for(auto [d,i,j]:pairs){
 if(root(i)==root(j))continue;
 auto a=obs[i],b=obs[j];int n=a.n;
 int u=fan(i,b.a);if(!u)continue;
 int v=fan(j,a.a);if(!v||(pt(u)-pt(v)).norm()<.35)continue;
 if(!ok(n,a.l,a.a,bend(a.a,pt(u),0),R)&&!ok(n,a.l,a.a,bend(a.a,pt(u),1),R))continue;
 int start=obs.size();
 for(int l=0;l<4;l++)if(path(n,(l+n)%4,u,v)){
 link2(n,a.l==ALL?1:a.l,a.a,pt(u),R);link2(n,b.l==ALL?1:b.l,b.a,pt(v),R);
 via(n,pt(u));via(n,pt(v));par[root(i)]=root(j);done++;
 for(int k=start;k<obs.size();k++)block(k);
 break;}
 }
 cerr<<"inner "<<done<<endl;
}
