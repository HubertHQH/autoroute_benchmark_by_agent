s=open('smooth.cpp').read()
s=s[:s.index(' mt19937 rng(')]+r'''
 turn=atoi(argv[3]);
 priority_queue<pair<int,int>> order;
 for(int r:ids){
  int n=edges[r].n;
  if(nets[n].size()<3||n==100||paths[r].empty())continue;
  order.push({(int)paths[r].size(),r});
 }
 while(!order.empty()){
  int r=order.top().second; order.pop();
  auto &p=paths[r];auto e=edges[r];int n=e.n,k=kind(n);
  avoid=other[r];gen++;
  vector<int> nodes;
  auto index=[&](int i){
   if(tag[i]!=gen){tag[i]=gen;parent[i]=i;dirs[i]=0;pin[i]=false;nodes.push_back(i);}
  };
  for(int id:nets[n]){
   auto a=pads[id];
   for(int z=0;z<2;z++)if(a.z==2||a.z==z){
    int i=a.i+z*L;index(i);pin[i]=true;
    if(a.z==2&&z==1)parent[i]=a.i;
   }
  }
  for(int u:ids)if(u!=r&&edges[u].n==n){
   int last=-1;
   for(int i:paths[u]){
    index(i);
    if(last>=0){
     parent[findroot(i)]=findroot(last);
     int t=0;while(t<8&&d[t]!=i-last)t++;
     if(t<8){dirs[last]|=1<<t;dirs[i]|=1<<((t+4)%8);}
    }
    last=i;
   }
  }
  // Trim the common portions of branches before evaluating replacements.
  int left=0,right=p.size()-1;
  if(tag[p.front()]!=gen||tag[p.back()]!=gen)continue;
  int start=findroot(p.front()),end=findroot(p.back());
  if(start==end)continue;
  bool inner=false;
  for(int j=0;j<p.size();j++)if(tag[p[j]]==gen){
   if(findroot(p[j])==start)left=max(left,j);
   else if(findroot(p[j])==end)right=min(right,j);
   else inner=true;
  }
  if(inner||left>=right)continue;
  vector<int> old(p.begin()+left,p.begin()+right+1);
  int cap=merit(r,old)-nvia(old)*viaValue;
  if(cap<135)continue;
  auto validDir=[&](int i,int t){
   if(pin[i])return true;
   return !(dirs[i] & ((1<<t)|(1<<((t+7)%8))|(1<<((t+1)%8))));
  };
  priority_queue<Node> heap;
  auto put=[&](int i,int a,int c,int prev){
   if(c>=cap)return;
   auto& l=lbl[i][a];
   if(l.gen==gen&&l.cost<=c)return;
   l.gen=gen;l.cost=c;l.prev=prev;
   heap.push({c,i*9+a,c});
  };
  for(int i:nodes)if(findroot(i)==start)put(i,8,pin[i]?0:25,-1);
  int goal=-1;
  while(!heap.empty()){
   auto [f,id,c]=heap.top();heap.pop();
   if(c>=cap)break;
   int i=id/9,a=id%9;
   if(lbl[i][a].cost!=c)continue;
   if(tag[i]==gen&&a!=8){
    if(findroot(i)==end&&validDir(i,(a+4)%8)&&c+(pin[i]?0:25)<cap){
     goal=id;cap=c+(pin[i]?0:25);
    }
    continue;
   }
   for(int u=a==8?0:a-1;u<=(a==8?7:a+1);u++){
    int t=(u+8)%8,j=i+d[t];
    if(a==8&&!validDir(i,t))continue;
    if(!freeat(j,k,n)||(occ[j][k]&avoid).any())continue;
    int cost=c+(t&1?14:10)+((a==8||a==t)?0:turn);
    put(j,t,cost,id);
   }
  }
  if(goal>=0){
   vector<int> q;
   while(goal>=0){q.push_back(goal/9);goal=lbl[goal/9][goal%9].prev;}
   if(q.size()<4)continue;
   if(merit(r,q)+25>=merit(r,old))continue;
   cerr<<"change "<<r<<" net "<<n<<" from "<<old.size()<<" to "<<q.size()<<endl;
   paint(r,false);p=move(q);paint(r,true);
  }
 }
 save(file);
}
'''
s=s.replace('int main(','''int tag[N],parent[N],dirs[N];
bool pin[N];
int findroot(int i){while(i!=parent[i])i=parent[i];return i;}
int main(''')
open('tap.cpp','w').write(s)
