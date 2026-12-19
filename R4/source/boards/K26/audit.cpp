#define FINE_LIB
#include "blind.cpp"
#include <iomanip>
int main(int argc,char**argv){
 freopen("audit.log","w",stderr);
 load(argv[1],false);
 int hits=0;
 for(auto &s:shapes)if(s.kind){
 int steps=max(1,int(ceil(sqrt(s.len2)/.02)));
 set<int> blocked;
 for(int j=0;j<=steps;j++){
 Point p=s.a+(s.b-s.a)*(double(j)/steps);
 for(int k:bins[int(p.x)][int(p.y)]){
 auto &o=shapes[k];
 if(!(s.l&o.l)||o.n==s.n||blocked.count(k))continue;
 if(o.near(p,s.r+(o.space>.11?o.space:.09)-.00001)){
 cerr<<s.n<<" at "<<s.a.x<<","<<s.a.y<<" "<<s.b.x<<" "<<s.b.y<<" l "<<s.l<<" near "<<o.n<<" "<<o.a.x<<" "<<o.a.y<<" kind "<<o.kind<<" gap "<<sqrt(o.sqdist(p))-o.r-s.r<<endl;hits++;blocked.insert(k);
 }
 }
 }
 }
 cerr<<hits<<" issues"<<endl;
}
