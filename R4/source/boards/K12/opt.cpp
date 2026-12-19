#define main oldmain
#include "sh2.cpp"
#undef main
int main(int argc,char**argv){
 init();stencils();mst();
 string label=argv[2];
 int u,v;ifstream extra(string(argv[1])+".links");ofstream copy(label+".links");
 while(extra>>u>>v){
  copy<<u<<" "<<v<<"\n";Edge e{u,v,0};e.n=a[u].n;edges.push_back(e);
 }
 vector<int> ids;
 for(int i=0;i<edges.size();i++){ids.push_back(i);bynet[edges[i].n].push_back(i);}
 load(argv[1]);hard=true;pressure=100000;
 viaPrice=atoi(argv[3]);bend=atoi(argv[4]);layercost[1]=atoi(argv[5]);
 int rounds=atoi(argv[6]);maxexpand=350000;
 rng.seed(88);
 for(iteration=0;iteration<rounds;iteration++){
  int changed=0;
  weight=99;
  shuffle(ids.begin(),ids.end(),rng);
  for(int k:ids){
   auto &e=edges[k];int n=e.n;
   if((n==98||n==99||n==128||n==147||(n>=232&&n<=247)))continue; if(e.v<0||n==1||n==5)continue;
   change(e,-1);own(e,1);
   auto p=search(e,false);
   auto r=search(e,true);
   if(price(r,n,false)<price(p,n,false))p=r;
   if(price(p,n,e.v<0)<price(e.path,n,e.v<0)){
    cerr<<n<<" "<<e.path.size()<<" -> "<<p.size()<<endl;e.path=move(p);occupy(e);changed++;
   }else change(e,1);
   own(e,-1);
  }
  int bad=audit(false);cerr<<"pass "<<iteration<<" ms "<<clock()<<" changed "<<changed<<" bad "<<bad<<endl;
  save(label);
 }
}


