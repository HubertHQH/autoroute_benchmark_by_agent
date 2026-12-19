#define BRIDGE
#include "bridge.cpp"
int main(){
 start();restore("b9");
 penalty=1000000;hscale=0;
 vector<vector<int>> G(2);
 int h=R[1184].holes[0];
 for(int i=0;i<5;i++)G[0].push_back(h+i*S);
 for(int p:R[1184].line)G[0].push_back(p);
 ifstream f("target");int v;
 while(f>>v)if(ok(obs[v+4*S],2)&&!collision(v+4*S,2)){G[1].push_back(v+4*S);if(vc(v,2)==0)for(int l=0;l<4;l++)G[1].push_back(v+l*S);}
 Route r(int(R.size()),2,0,0,0);
 if(bridge(2,G,r)){
 cerr<<"bridge "<<r.line.size()<<endl;
 if(r.a/S!=4)r.holes.push_back(r.a%S); R.push_back(r);paint(r,1);
 writefile("b10");
 }
}
