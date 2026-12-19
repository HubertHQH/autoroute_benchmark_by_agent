#define LIB
#include "local.cpp"
int main(int argc,char**argv){
 setup();masks();readall(argv[1],true);hard=true;cap=300000;layerfee[1]=1;
 for(auto&t:T)if(t.p.empty()){
 unnet(t.n);mine(t,-1);
 cout<<t.n<<" "<<A[t.i].x<<" "<<A[t.i].y;
 for(mode=1;mode<=2;mode++){
 expd=0;hfactor=14;auto p=search(t);cout<<" "<<expd<<" "<<p.size();
 }
 cout<<" "<<(t.j<0?0:A[t.j].x)<<" "<<(t.j<0?0:A[t.j].y)<<endl;
 mine(t,1);renet(t.n);
 }
}
