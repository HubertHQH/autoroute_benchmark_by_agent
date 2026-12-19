#define FINE_LIB
#include "blind.cpp"
#include <iomanip>
int main(int argc,char**argv){
 freopen("through.log","w",stderr);
 load(argv[1],false);
 int nv=0,nt=0;
 out.open(argv[2]);out.precision(10);
 for(auto &s:shapes)if(s.kind){
 int layer=s.l;
 if(s.kind==1){
 layer=0;
 if(s.l==13){
 nv++;bool allowed=true;
 for(int j:bins[int(s.a.x)][int(s.a.y)]){
 auto &o=shapes[j];if(o.id==s.id)continue;
 if(o.n==s.n){
 if((o.kind==0&&o.near(s.a,.26))||(o.kind==1&&o.near(s.a,.23)))allowed=false;
 }else if(o.near(s.a,.225+o.space))allowed=false;
 }
 if(allowed)nt++;else layer=-2;
 }}
 out<<s.n<<" "<<layer<<" "<<s.a.x<<" "<<s.a.y<<" "<<s.b.x<<" "<<s.b.y<<" "<<s.r*2<<"\n";
 }
 cerr<<nt<<" through of "<<nv<<endl;
}
