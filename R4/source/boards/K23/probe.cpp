#define SHARED
#include "smooth.cpp"
int main(int argc,char**argv){
 setup();load(argv[1]);
 int n=atoi(argv[2]);
 auto&t=nets[n];paint(t,-1);
 int i=atoi(argv[3]);int a=pads[i].p;
 vector<int> q{a};vis[a].g=1;
 int countv=0;
 for(int b=0;b<q.size()&&b<40000;b++){
   int p=q[b];
   if(room(t.k,n,p+V))countv++;
   for(int d:dirs)if(!vis[p+d].g&&room(t.k,n,p+d))q.push_back(p+d),vis[p+d].g=1;
 }
 cerr<<"reachable "<<q.size()<<" vias "<<countv<<endl;
 int w=atoi(argv[4]),h=atoi(argv[5]);
 for(int j=-h;j<=h;j++){
  cerr<<fixed<<setprecision(3)<<yy(a+j*W)<<" ";
  for(int k=-w;k<=w;k++){
    int p=a+j*W+k;
    auto [fs,u]=occ[t.k][p];auto [fv,uv]=occ[t.k][p+V];
    cerr<<(fs&&fs!=n?'#':u?'X':!fv||fv==n?(uv?(vis[p].g?'?':'!'):'V'):vis[p].g?'o':'.');
  }
  cerr<<endl;
 }
 int p=atoi(argv[6])+atoi(argv[7])*W+a;
 for(int m:order)if(m!=n){
   int b=occ[t.k][p+V].used;paint(nets[m],-1);if(occ[t.k][p+V].used!=b)cerr<<m<<" "<<nets[m].name<<endl;
   paint(nets[m],1);
 }
}
