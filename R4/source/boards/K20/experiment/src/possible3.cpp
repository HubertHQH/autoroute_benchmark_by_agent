#define LIB
#include "local.cpp"
int main(){
setup();masks();
for(auto a:A)if(a.n==219||a.n==220||a.n==463||a.n==452||a.n==410||a.n==434||a.n==64){
 if(X(a.p)<135||X(a.p)>151||Y(a.p)<52||Y(a.p)>69)continue;
 vector<int>q{a.p};
 int h=0;
 for(int i=0;i<q.size()&&i<2000;i++){
 int p=q[i];
 if(!via[p]||via[p]==a.n){if(h<4)cerr<<a.n<<" "<<X(p)<<" "<<Y(p)<<" "<<i<<endl;h++;}
 for(int m:mv)if(valid(p+m,a.n)&&!closed[p+m]){q.push_back(p+m);closed[p+m]=1;}
 }
 cerr<<a.n<<" avail "<<q.size()<<" holes "<<h<<endl;for(int p:q)closed[p]=0;
}
}
