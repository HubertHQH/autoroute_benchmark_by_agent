s=open('alt.cpp').read()
s=s[:s.index(' int last=')] +s[s.index(' int last='):] if ' int last=' in s else s
s=s[:s.index(' vector<int> seq;')]+r'''
 mt19937 rng(atoi(argv[3]));
 int loops=atoi(argv[4]);turn=atoi(argv[5]);
 int mode=atoi(argv[6]);
 for(int r:ids)if(edges[r].n==100&&pads[edges[r].a].z==2&&pads[edges[r].b].z==2){
  if(mode==1||mode==2&&(r==126||r==127||r==109||r==131||r==145||r==87)||
     mode==3&&!(r==36||r==38||r==54||r==71||r==56||r==69||r==65||r==127||r==126)){
   paint(r,false);paths[r].clear();
  }
 }
 for(int pass=0;pass<loops;pass++){
  shuffle(ids.begin(),ids.end(),rng);
  int count=0,gain=0;
  for(int r:ids){
   if(paths[r].empty())continue;
   auto e=edges[r];avoid=other[r];
   if(pads[e.b].z!=2 || (pads[e.a].z==2 && (rng()&1)))swap(e.a,e.b);
   auto &p=paths[r];
   if(p.front()%L!=pads[e.a].i)reverse(p.begin(),p.end());
   int old=metric(e,p);
   if(old<=lower(r))continue;
   int v=nvia(p);
   auto q=smooth(e,old,v);
   if(q.empty())continue;
   int val=metric(e,q);
   if(val<old&&nvia(q)<=v){
    gain+=old-val;
    paint(r,false);p=move(q);paint(r,true);
    count++;
   }
  }
  cerr<<"round "<<pass<<" changes "<<count<<" gain "<<gain<<" time "<<clock()<<endl;
  if(count==0)break;
 }
 save(file);
}
'''
idx=s.index('int main(')
s=s[:idx]+r'''
// Dijkstra on headings with an octile lower bound. Disallow right and acute angles.
struct Label{int cost,gen,prev;};
Label lbl[N][9];
int metric(Edge e,const vector<int>&p){
 int sum=0,prev=(pads[e.a].z==2?-1:6);
 for(int j=1;j<p.size();j++){
  int a=0;while(a<10&&d[a]!=p[j]-p[j-1])++a;
  if(a>=8){prev=-1;continue;}
  sum+=a%2?14:10;
  if(prev>=0&&a!=prev)sum+=turn*(min(abs(a-prev),8-abs(a-prev))==1?1:3);
  prev=a;
 }
 return sum;
}
vector<int> smooth(Edge e,int cap,int v){
 int k=kind(e.n),n=e.n;
 Pad src=pads[e.a],dst=pads[e.b];
 int tx=X(dst.i),ty=Y(dst.i);
 priority_queue<Node> heap;
 gen++;
 auto put=[&](int i,int a,int c,int prev){
  auto &l=lbl[i][a];
  if(l.gen==gen&&l.cost<=c)return;
  int u=abs(X(i)-tx),w=abs(Y(i)-ty);
  int f=c+10*max(u,w)+4*min(u,w);
  if(f>=cap)return;
  l.gen=gen;l.cost=c;l.prev=prev;
  heap.push({f,i*9+a,c});
 };
 for(int z=0;z<2;z++)if(src.z==2||src.z==z)put(src.i+z*L,src.z==2?8:6,0,-1);
 while(!heap.empty()){
  auto [f,id,c]=heap.top();heap.pop();
  int i=id/9,a=id%9;
  if(lbl[i][a].cost!=c)continue;
  if(i%L==dst.i){
   vector<int> ans;
   while(id>=0){ans.push_back(id/9);id=lbl[id/9][id%9].prev;}
   reverse(ans.begin(),ans.end());
   return ans;
  }
  for(int u=a==8?0:a-1;u<=(a==8?7:a+1);u++){
   int t=(u+8)%8;
   int j=i+d[t];
   if(!freeat(j,k,n)||(occ[j][k]&avoid).any())continue;
   int cost=c+(t&1?14:10)+((a==8||a==t)?0:turn);
   put(j,t,cost,id);
  }
  if(v&&i/L==src.z&&freeat(i%L,2,n)&&!(occ[i%L][2]&avoid).any())
   put((i+L)%N,8,c+7,id);
 }
 return {};
}
''' +s[idx:]
open('smooth.cpp','w').write(s)
