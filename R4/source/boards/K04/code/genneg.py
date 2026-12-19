s=open('first.cpp').read()
s='#include <bitset>\n#include <random>\n'+s
s=s[:s.index('void trace')]+s[s.index('struct Edge'):]
s=s[:s.index('int gen;')]+r'''
using Mask=bitset<256>;
Mask occ[N][3],other[256];
int hist[N];
vector<int> paths[256];
vector<int> stamp[3][3];
void paint(int r,bool add){
 auto& p=paths[r];int k=kind(edges[r].n);
 auto set=[&](int i,int a){
  for(int b=0;b<3;b++)for(int t:stamp[a][b]){
   int j=i+t;if(b==2)j%=L;
   occ[j][b].set(r,add);
  }
 };
 for(int l=0;l<p.size();l++){
  set(p[l],k);
  if(l&&p[l]/L!=p[l-1]/L)set(p[l],2),set(p[l-1],2);
 }
}
int penalty,viaPrice=360,turn=21,heur=11;
Mask avoid;
''' + s[s.index('int gen;'):]
s=s.replace('11*max(u,v)+5*min(u,v)','heur*max(u,v)+(heur*4/10)*min(u,v)')
s=s.replace('19);','turn);')
s=s.replace('insert(j,cost,t);',r'''
   if(g[j].gen==gen&&g[j].cost<=cost)continue;
   if((occ[j][k]&avoid).any()){
    if(!penalty)continue;
    cost+=penalty;
   }
   if(penalty)cost+=hist[j];
   insert(j,cost,t);''')
s=s.replace('insert((i+L)%N,c+285,8+i/L);',r'''{
   int j=(i+L)%N;
   if(g[j].gen==gen&&g[j].cost<=c+viaPrice)continue;
   bool bad=(occ[i%L][2]&avoid).any();
   if(!bad||penalty)insert(j,c+viaPrice+(bad?penalty*5:0)+(penalty?hist[i]+hist[j]:0),8+i/L);
  }''')
s=s[:s.index('int main')] + r'''
void save(string file){
 out.open(file);out<<fixed<<setprecision(5);
 int success=0,via=0;
 for(int r=0;r<edges.size();r++){
  auto e=edges[r];auto &path=paths[r];if(path.empty())continue;
''' +s[s.index('  success++;'):]
s=s.replace('trace(i,n,true);','').replace('  for(int i:path)trace(i,n);','').replace(' cerr<<"success', ' out.close();cerr<<"success')
s+=r'''
int score(const vector<int>&p){
 int sum=0,prev=0;
 for(int j=1;j<p.size();j++){
  int a=abs(p[j]-p[j-1]);
  sum+=a==L?viaPrice:(a==1||a==W?10:14);
  if(prev&&abs(prev)!=L&&a!=L&&prev!=p[j]-p[j-1])sum+=turn;
  prev=p[j]-p[j-1];
 }
 return sum;
}
int main(int argc,char** argv){
 init();mst();
 for(int a=0;a<3;a++)for(int b=0;b<3;b++)for(int dx=-5;dx<=5;dx++)for(int dy=-5;dy<=5;dy++)
 if(hypot(dx,dy)*pitch<rad[a]+rad[b]+.274)stamp[a][b].push_back(dx+dy*W);
 vector<int> ids;
 int m=edges.size();
 for(int r=0;r<m;r++){
  ids.push_back(r);
  for(int u=0;u<m;u++)if(edges[r].n!=edges[u].n)other[r].set(u);
 }
 mt19937 rng(13);
 int best=m+1;
 string file=argc>1?argv[1]:"neg";
 if(argc>2)viaPrice=atoi(argv[2]);
 int fin=0;
 for(int epoch=0;epoch<160;epoch++){
  penalty=epoch==0?0:min(350,40+epoch*8);
  if(epoch)shuffle(ids.begin(),ids.end(),rng);
  int count=0;
  for(int r:ids){
   if(!paths[r].empty())continue;
   count++;
   avoid=other[r];auto e=edges[r];
   auto p=route(e);
   if(p.empty())continue;
   Mask rip;
   int k=kind(e.n);
   for(int l=0;l<p.size();l++){
    int i=p[l];
    Mask o=occ[i][k]&avoid;
    if(l&&p[l]/L!=p[l-1]/L)o|=occ[i%L][2]&avoid;
    if(o.any()){
     hist[i]+=18;
     for(int t=0;t<8;t++)hist[i+d[t]]+=5;
     rip|=o;
    }
   }
   if(rip.any())for(int u=0;u<m;u++)if(rip.test(u)){
    paint(u,false);paths[u].clear();
   }
   paths[r]=move(p);paint(r,true);
  }
  int remain=0;
  for(int r:ids)remain+=paths[r].empty();
  cerr<<epoch<<" routed "<<count<<" remain "<<remain<<" time "<<clock()<<endl;
  if(remain<best){best=remain;save(file);}
  if(!remain){fin=1;break;}
 }
 if(fin){
  for(int iter=0;iter<4;iter++){
   shuffle(ids.begin(),ids.end(),rng);
   penalty=0;heur=10;viaPrice=710+iter*240;
   for(int r:ids){
    avoid=other[r];
    auto p=route(edges[r]);
    if(!p.empty()&&score(p)<score(paths[r])){
     paint(r,false);paths[r]=move(p);paint(r,true);
    }
   }
   save(file+to_string(iter));
  }
 }
}
'''
open('neg.cpp','w').write(s)
