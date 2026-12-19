#define BRIDGE
#include "bridge.cpp"
void resetRoute(Route&r,Route backup){paint(r,-1);r=backup;paint(r,1);}
int main(int argc,char**argv){
 start();restore("b9");penalty=5000000;hscale=0;weight=125;layerCount=4;
 for(int k:{1762,1891,1913}){
 auto&r=R[k];paint(r,-1);
 Route x=r,y=r;
 bool a=search(x,700000,false),b=search(y,700000,true);
 cerr<<"reroute "<<k<<" "<<a<<" "<<x.line.size()<<" "<<b<<" "<<y.line.size()<<endl;
 if(a||b)r=a&&(!b||x.line.size()<y.line.size())?x:y;
 paint(r,1);
 }
 writefile("t1");
 auto test=[&](vector<int> block){
 vector<Route> backups;
 for(int i:block){backups.push_back(R[i]);clearPath(R[i]);}
 Route &r=R[1593];clearPath(r);
 layerCount=5;
 bool ok=search(r,110000,true)||search(r,400000,false);
 cerr<<"removed ";for(int i:block)cerr<<i<<" ";cerr<<"intb="<<ok;
 paint(r,1);
 if(ok)for(int i:block){
 auto&u=R[i];
 if(search(u,130000,true)||search(u,150000,false)){
 paint(u,1);cerr<<" restored "<<i;
 }else{ok=false;cerr<<" blocked "<<i;}
 }
 cerr<<endl;
 if(ok){writefile("t2");return true;}
 for(auto&u:backups)resetRoute(R[u.id],u);
 clearPath(r);return false;
 };
 for(int k:{1293,1734,1860,1916,1703,1774})if(test({k}))return 0;
 for(int k:{1734,1860,1916,1703,1774})if(test({1293,k}))return 0;
 test({1293,1734,1860,1916,1703,1774});
}
