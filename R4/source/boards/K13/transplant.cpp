#include "swap.h"
vector<Edge>donor;
void readDonor(string filename){
 ifstream bf(filename+".bin",ios::binary);
 donor=edges;
 for(auto&e:donor){
  int n;bf.read((char*)&n,4);bf.read((char*)&e.k,4);e.r.resize(n);if(n)bf.read((char*)e.r.data(),4*n);
 }
}
int main(int argc,char**argv){
 start();load(argv[1]);readDonor("routesA.txt");
 int changes=0;
 for(int j=0;j<edges.size();j++){
  auto&e=donor[j];if(e.b<0||e.r.empty())continue;
  if(!(e.n==90||e.n==91||e.n==4||e.n==5||e.n==191||e.n==192))continue;
  auto c=conflicts(e,false);cerr<<"donor "<<j<<"/"<<e.n<<" collides ";
  for(int m:c)cerr<<m<<"/"<<edges[m].n<<" ";cerr<<endl;
  if(argc<3)continue;
  bool select=false;
  for(int i=2;i<argc;i++)if(e.n==atoi(argv[i]))select=true;
  if(!select)continue;
  auto&old=edges[j];stamp<0>(old,-1);
  old=e;stamp<0>(old,1);
  changes++;
  for(int m:c)if(!locked[m]){stamp<0>(edges[m],-1);edges[m].r.clear();}
  freeze(j);
 }
 if(!changes)return 0;
 for(int j=0;j<edges.size();j++){
  auto&e=edges[j];
  if(e.b>=0&&(power(e.n)||e.n>=24&&e.n<=35))freeze(j);
  priorities(e,1);
 }
 mode=249;retry(50);
 return 0;
}
