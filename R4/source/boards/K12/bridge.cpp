#define main solve_main
#include "finish.cpp"
#undef main
const int MX=50000;
int parentID[MX],sizeID[MX],copper[N],nz;
bool pin[MX];
int root(int x){return parentID[x]==x?x:parentID[x]=root(parentID[x]);}
void combine(int x,int y){
 x=root(x);y=root(y);if(x==y)return;
 if(sizeID[x]<sizeID[y])swap(x,y);
 parentID[y]=x;sizeID[x]+=sizeID[y];pin[x]|=pin[y];
}
int newgroup(bool contact=false){int t=++nz;parentID[t]=t;sizeID[t]=0;pin[t]=contact;return t;}
void place(int i,int t){
 if(copper[i])combine(t,copper[i]);else{copper[i]=t;sizeID[root(t)]++;}
}
int sign(int x){return (x>0)-(x<0);}
void addpiece(int n,vector<int>p){
 Edge e{-1,-1,0};e.path=move(p);e.n=n;occupy(e);bynet[n].push_back(edges.size());edges.push_back(move(e));
}
void readtr(string fn){
 ifstream f(fn+".tr");int n,l;double x1,y1,x2,y2;
 string str;
 while(getline(f,str)){
  if(sscanf(str.c_str(),"%d%d%lf%lf%lf%lf",&n,&l,&x1,&y1,&x2,&y2)!=6)continue;
  int i=xy(x1,y1),j=xy(x2,y2);
  if(l<0){addpiece(n,{i,i+3*S});continue;}
  int h=sign(x(j)-x(i))+W*sign(y(j)-y(i));
  vector<int> p;
  for(int t=i;;t+=h){
   p.push_back(t+l*S);if(t==j)break;
   if(p.size()>W)abort();
  }
  addpiece(n,move(p));
 }
}
void polygons(string fn,int net){
 ifstream f(fn+".poly");int n,k;
 while(f>>n>>k){
  vector<double> px(k),py(k);
  for(int i=0;i<k;i++){f>>px[i]>>py[i];px[i]=(px[i]*1e-6-X0)/G;py[i]=(py[i]*1e-6-Y0)/G;}
  if(n!=net)continue;
  int id=newgroup();
  vector<vector<double>> row(H);
  for(int i=0,j=k-1;i<k;j=i++){
   if(py[i]==py[j])continue;
   for(int r=int(ceil(min(py[i],py[j])));r<max(py[i],py[j]);r++){
    double u=px[i]+(px[j]-px[i])*(r-py[i])/(py[j]-py[i]);
    row[r].push_back(u);
   }
  }
  int z=net==1?1:2;
  for(int y=0;y<H;y++){
   auto &v=row[y];sort(v.begin(),v.end());
   for(int j=1;j<v.size();j+=2)for(int x=int(ceil(v[j-1]));x<v[j];x++)place(z*S+W*y+x,id);
  }
 }
}
void conductor(Edge&e,int id){
 change(e,-1);
 pathitems(e,[&](int i){
  if(i<N)place(i,id);
  else{
   for(int l=0;l<4;l++)place(i-N+l*S,id);
   ownVia[i-N]=1;
   for(int t:hs)sameHole[i-N+t]=1;
  }
 });
}
int viaFee=205,avoid=150;
void connect(string fn,int n,ostream &out){
 fill(copper,copper+N,0);fill(ownVia,ownVia+S,0);fill(sameHole,sameHole+S,0);
 nz=0;polygons(fn,n);
 cerr<<n<<" polys "<<nz;
 for(auto&pad:a)if(pad.n==n){
  int id=newgroup(true);
  for(int l=0;l<4;l++)if(pad.l>>l&1)place(pad.i+l*S,id);
 }
 for(int k:bynet[n])conductor(edges[k],newgroup());
 cerr<<" "<<nz<<" parts"<<endl;
 int z=n==1?1:2;
 vector<int> skip;
 for(int loop=0;loop<150;loop++){
  int id=0,num=0;
  for(int j=1;j<=nz;j++)if(parentID[j]==j&&pin[j]){
   num++;
   if(find(skip.begin(),skip.end(),j)==skip.end()&&(!id||sizeID[j]<sizeID[id]))id=j;
  }
  if(num<=1||!id){cerr<<"groups left "<<num<<endl;break;}
  tick++;q.clear();
  auto add=[&](int i,int d,int prev){
   if((blk[i]&&blk[i]!=n)||b[i].occ||closed[i]==tick||(seen[i]==tick&&g[i]<=d))return;
   g[i]=d;seen[i]=tick;pre[i]=prev;
   q.push({d,d,i});
  };
  for(int i=0;i<N;i++)if(copper[i]&&root(copper[i])==id)add(i,0,-1);
  int goal=-1;
  while(!q.empty()){
   auto [f,d,i]=q.top();q.pop();
   if(g[i]!=d||closed[i]==tick)continue;
   closed[i]=tick;
   int l=i/S,r=i%S;
   if(copper[i]&&root(copper[i])!=id&&pin[root(copper[i])]){goal=i;break;}
   int dir=pre[i]>=0?i-pre[i]:0;
   for(int k=0;k<8;k++){
    int h=dx[k]+dy[k]*W;
    int step=10+4*(k%2)+(l&&l!=3&&l!=z?avoid:0)+(dir&&dir!=h&&abs(dir)<S?20:0);
    add(i+h,d+step,i);
   }
   if(!ownVia[r]&&!sameHole[r]&&(!vb[r]||vb[r]==n)&&!b[N+r].occ)
    for(int j=0;j<4;j++)if(j!=l)add(j*S+r,d+viaFee,i);
  }
  if(goal<0){cerr<<"stuck "<<id<<" size "<<sizeID[id]<<endl;if(sizeID[id]<20000)for(int k:ns[n]){
    auto&p=a[k];
    if(root(copper[p.i+S*(p.l==8?3:0)])==id)cerr<<" "<<k<<" "<<p.name<<" "<<p.x<<","<<p.y<<"\n";
   }
   skip.push_back(id);continue;}
  vector<int> p;
  for(int i=goal;i>=0;i=pre[i])p.push_back(i);
  cerr<<"bridge "<<id<<" sz "<<sizeID[id]<<" cost "<<g[goal]<<" ("<<X(p.front())<<","<<Y(p.front())<<") - ("<<X(p.back())<<","<<Y(p.back())<<")"<<endl;
  for(int j=0;j+1<p.size();){
   int i=j++;
   while(j+1<p.size()&&p[j+1]-p[j]==p[j]-p[j-1])j++;
   int t=p[i],u=p[j];
   if(t/S==u/S)out<<n<<" "<<t/S<<" "<<X(t)<<" "<<Y(t)<<" "<<X(u)<<" "<<Y(u)<<"\n";
   else out<<n<<" -1 "<<X(t)<<" "<<Y(t)<<" 0 0\n";
  }
  addpiece(n,p);conductor(edges.back(),id);
 }
 for(int k:bynet[n])change(edges[k],1);
}
int main(int argc,char**argv){
 string fn=argv[1],to=argv[2];
 init();stencils();readtr(fn);
 ofstream out(to+".tr");
 ifstream f(fn+".tr");out<<f.rdbuf();out<<fixed<<setprecision(6);
 if(argc>3)viaFee=atoi(argv[3]);
 if(argc>4)avoid=atoi(argv[4]);
 connect(fn,1,out);connect(fn,5,out);
}
