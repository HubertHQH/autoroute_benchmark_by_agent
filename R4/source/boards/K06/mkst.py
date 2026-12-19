s=open('fast.cpp').read()
s=s.replace('.2,.4,1.2','.29,.4,1.2')
s=s[:s.index('int main()')]+'''
int pa[2*N],has[2*N],nearby[N];
int f(int i){while(pa[i]!=i)i=pa[i]=pa[pa[i]];return i;}
void join(int i,int j){
 i=f(i);j=f(j);if(i==j)return;
 if(i<j)swap(i,j);
 pa[i]=j;has[j]+=has[i];
}
int main(int argc,char**argv){
'''+s.split('int main(){')[1]
s=s[:s.index('  if(b.net<2)')]+r'''
 }
 ifstream r(argv[1]);int n,z;double x,y,u,v,w;
 while(r>>n>>x>>y>>u>>v>>z>>w){
  int steps=max(1,int(round(10*max(abs(x-u),abs(y-v)))));
  for(int j=0;j<=steps;j++){
   double k=double(j)/steps;
   paint({n,x+k*(u-x),y+k*(v-y),w,w,w/2,z,.2},z==2?2:1);
  }
 }
 for(int i=0;i<2*N;i++){
  pa[i]=i;
  if(block(grid[0][i],1))continue;
  for(int d:{1,W,W-1,W+1})if(!block(grid[0][i-d],1))join(i,i-d);
 }
 for(int i=0;i<np;i++)if(a[i].net==1){
  int p=a[i].pos();
  if(a[i].z==2)join(p,p+N);
  has[f(p)]++;
  for(int dx=-80;dx<=80;dx++)for(int dy=-80;dy<=80;dy++){
   int q=p+dx+W*dy;
   if(q>=0&&q<N)nearby[q]=max(nearby[q],12800-dx*dx-dy*dy);
  }
 }
 vector<pair<int,int>> order;
 for(int i=0;i<N;i++)if(!block(vg[i],1)&&f(i)!=f(i+N))order.push_back({-nearby[i],i});
 sort(order.begin(),order.end());
 for(auto [cost,p]:order){
  int i=f(p),j=f(p+N);if(i==j||!has[i]||!has[j]||block(vg[p],1))continue;
  join(i,j);
  paint({1,xx(p),yy(p),.6,.6,.3,2,.2},2);
  cout<<"1 "<<xx(p)<<" "<<yy(p)<<" "<<xx(p)<<" "<<yy(p)<<" 2 0.6\n";
 }
}
'''
open('st.cpp','w').write(s)
