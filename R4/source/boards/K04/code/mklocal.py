s=open("base.cpp").read()
s=s[:s.index("int main(")] + r'''
int m;
int nvia(const vector<int>&p){
 int v=0;for(int j=1;j<p.size();j++)v+=abs(p[j]-p[j-1])==L;
 return v;
}
int lower(int r){
 auto e=edges[r];int a=pads[e.a].i,b=pads[e.b].i;
 int u=abs(X(a)-X(b)),v=abs(Y(a)-Y(b));
 return 10*max(u,v)+4*min(u,v);
}
int viaValue=1450;
int merit(int r,const vector<int>&p){
 if(p.empty())return 900000;
 int len=0,v=0,t=0,back=-1;
 for(int j=1;j<p.size();j++){
  int move=p[j]-p[j-1];
  int a=0;while(a<10&&move!=d[a])a++;
  if(a>=8)v++;
  else{
   len+=a%2?14:10;
   if(back>=0&&back<8&&a!=back){
    t+=min(abs(back-a),8-abs(back-a))==1?1:3;
   }
  }
  back=a;
 }
 int extra=max(0,len-lower(r)-530);
 return len+t*30+v*viaValue+extra+max(0,extra-380)*3;
}
vector<int> original[256];
int startcost[256];
vector<int> changed,dirty;
int quality(){
 int total=0,vias=0;for(int r=0;r<m;r++)total+=merit(r,paths[r]),vias+=nvia(paths[r]);
 cerr<<"merit "<<total<<" vias "<<vias<<" time "<<clock()<<endl;
 return total;
}
mt19937 rg;
int maxtries=26;
void improve(int root,int factor,bool flip,int depth){
 vector<int> todo;
 Mask touched;
 auto push=[&](int r){
  if(!touched[r]){
   touched.set(r);changed.push_back(r);original[r]=move(paths[r]);paths[r].swap(original[r]);
   startcost[r]=merit(r,paths[r]);paint(r,false);original[r]=move(paths[r]);
  }else{paint(r,false);paths[r].clear();}
  todo.push_back(r);
 };
 push(root);
 int step=0;int slack=0;
 for(;!todo.empty()&&step<depth;step++){
  int r=todo.back();todo.pop_back();
  auto e=edges[r];int k=kind(e.n);
  avoid=other[r];
  if((flip^(step>0 && (rg()&1)))&&pads[e.a].z==2&&pads[e.b].z==2)swap(e.a,e.b);
  viaPrice=viaValue;
  turn=step?22:26;heur=step?11:10;
  penalty=step==0?factor:(step+1==depth?0:min(680,100+step*20));
  if(r==root&&step)penalty+=120;
  cutoff=step==0?startcost[r]+4:min(startcost[r]+1200+max(0,slack),lower(r)+4400);
  auto p=route(e);
  if(p.empty()){todo.push_back(r);break;}
  int gain=startcost[r]-merit(r,p);
  if(step==0&&gain<=0){todo.push_back(r);break;}
  Mask rip;
  if(penalty)for(int l=0;l<p.size();l++){
   int i=p[l];Mask o=occ[i][k]&avoid;
   if(l&&p[l]/L!=p[l-1]/L)o|=occ[i%L][2]&avoid;
   if(o.any()){
    dirty.push_back(i);hist[i]+=55;
    for(int t=0;t<8;t++)dirty.push_back(i+d[t]),hist[i+d[t]]+=18;
    rip|=o;
   }
  }
  if(rip.any())for(int u=0;u<m;u++)if(rip.test(u))push(u);
  paths[r]=move(p);paint(r,true);
  slack=0;
  for(int u:changed)if(!paths[u].empty())slack+=startcost[u]-merit(u,paths[u]);
  if(slack<-600||todo.size()>5)break;
 }
 int gain=0,v=0;
 bool ok=todo.empty();
 for(int r:changed){
  gain+=startcost[r]-merit(r,paths[r]);v+=nvia(original[r])-nvia(paths[r]);
 }
 if(ok&&gain>0&&v>=0){
  cerr<<"upgrade "<<edges[root].n<<" steps "<<step<<" gain "<<gain<<" via reduction "<<v<<endl;
 }else{
  for(int r:changed){
   paint(r,false);paths[r]=move(original[r]);paint(r,true);
  }
 }
 for(int i:dirty)hist[i]=0;
 dirty.clear();changed.clear();
}
''' + s[s.index("int main("):s.index(" mt19937 rng(")].replace("int m=edges.size()", "m=edges.size()")+r'''
 string file=argv[2]; ifstream in(string(argv[1])+".paths");
 int i,n,a,b,l;
 int count=0;
 while(in>>i>>n>>a>>b>>l){
  if(edges[i].n!=n||edges[i].a!=a||edges[i].b!=b)return 3;
  paths[i].resize(l);for(auto&x:paths[i])in>>x;
  paint(i,true);count++;
 }
 if(count!=m)return 2;
 rg.seed(atoi(argv[3]));
 quality();
 int passes=atoi(argv[4]);
 for(int it=0;it<passes;it++){
  int factor=it?((it%3==0)?21:((it%3==1)?74:40)):0;
  int depth=it?atoi(argv[5]):1;
  shuffle(ids.begin(),ids.end(),rg);
  stable_sort(ids.begin(),ids.end(),[](int a,int b){return nvia(paths[a])>nvia(paths[b]);});
  for(int r:ids){
   if(merit(r,paths[r])-lower(r)<(it?110:30))continue;
   improve(r,factor,(it%2),depth);
  }
  cerr<<"pass "<<it<<" ";quality();
  save(file+to_string(it));
 }
}
'''
s=s.replace('int penalty,','int cutoff=100000;int penalty,').replace('  if(g[i].cost!=c)continue;', '  if(f>=cutoff)break;\n  if(g[i].cost!=c)continue;')
s=s.replace('original[r]=move(paths[r]);paths[r].swap(original[r]);','')
open('local.cpp','w').write(s)
