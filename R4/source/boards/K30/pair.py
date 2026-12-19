from pathlib import Path
s=Path('share.cpp').read_text()
body="""int keep[5000],taken[S];
struct Site{int cost;vector<int>path;};
map<int,Site> sites(Link&e,int lim){
 int n=e.n;auto&a=A[e.a];Q.clear();stamp++;
 map<int,Site> result;
 auto push=[&](int p,int c,int par){
 auto&z=node[p];
 if(z.gen==-stamp||z.gen==stamp&&z.c<=c)return;
 if(!pass(T[p],n)||T[p].occ||c>lim)return;
 z={stamp,c,par};Q.push(c,p,c);
 };
 push(a.p,0,-1);
 while(1){
 auto t=Q.pop();int p=t.p;if(p<0)return result;
 auto&u=node[p];if(u.gen!=stamp||t.c!=u.c)continue;
 u.gen=-stamp;
 if(pass(V[p],n)&&!V[p].occ&&!taken[p]&&abs(X(p))<=603&&abs(Y(p))<=860){
 vector<int>q;
 for(int p0=p;p0>=0;p0=node[p0].pre)q.push_back(p0);
 reverse(q.begin(),q.end());q.push_back(-1);result[p]={u.c,q};
 }
 for(int d:inc){
 int q=p+d;
 if(abs(X(q))>604||abs(Y(q))>861)continue;
 push(q,u.c+((abs(d)==1||abs(d)==W)?10:14)+((u.pre<0||p-u.pre==d)?0:11),p);
 }
 }
}
void reservevia(const Link&e,int d){
 for(int x:vv)taken[e.P[e.P.size()-2]+x]+=d;
}
void pairsites(int n){
 vector<tuple<double,int,int>> dist;
 for(int i:bynet[n]){
 auto&e=E[i];
 reservevia(e,1);
 if(refkind[e.a]==2)continue;
 for(int j:bynet[n])if(j>i&&refkind[E[j].a]!=2){
 auto&a=A[e.a];auto&b=A[E[j].a];double d=hypot(a.x-b.x,a.y-b.y);
 if(d<4.0)dist.emplace_back(d,i,j);
 }
 }
 sort(dist.begin(),dist.end());
 int ok=0;
 for(auto [d,i,j]:dist){
 if(keep[i]||keep[j])continue;
 auto&a=E[i];auto&b=E[j];
 reservevia(a,-1);reservevia(b,-1);
 int lim1=refkind[a.a]?157:120;
 int lim2=refkind[b.a]?157:120;
 auto x=sites(a,lim1);auto y=sites(b,lim2);
 int cost=770,r=0;
 for(auto&[p,s]:x)if(y.count(p)){
 int t=y[p].cost;int z=s.cost+t+2*max(s.cost,t);
 if(z<cost){cost=z;r=p;}
 }
 if(r){
 a.P=x[r].path;b.P=y[r].path;keep[i]=keep[j]=1;ok++;
 }
 reservevia(a,1);reservevia(b,1);
 }
 for(int i:bynet[n])reservevia(E[i],-1);
 printf("paired %d %d\\n",n,ok);
}
"""
s=s.replace('void share(int n)',body+'void share(int n)').replace('stable_sort(order.begin()', '''pairsites(n);
 for(int i:bynet[n])if(keep[i]){auto&e=E[i];skip[i]=1;}
 for(int i:order)if(keep[i]){for(int r:vv){(void)r;}}
 for(int r=0;r<S;r++)if(target[r]>0&&keep[target[r]-1])target[r]=0;
 stable_sort(order.begin()''')
Path('pair.cpp').write_text(s)
