#define main oldmain
#include "bi.cpp"
#undef main
int flood(int n,int i){
 gen++;vector<int> q;
 for(int z=0;z<L;z++)if((pad[i].m>>z)&1){
 int k=pad[i].p+z*S;
 if(!grid[k].occ)visited[k]=gen,q.push_back(k);
 }
 for(int t=0;t<q.size()&&q.size()<60000;t++){
 int k=q[t];
 for(int d:dx){
 int u=k+d;Cell&c=grid[u];
 if(visited[u]!=gen&&!c.occ&&(!c.pad||c.pad==n))visited[u]=gen,q.push_back(u);
 }
 int a=xy(k);Cell&v=grid[VL+a];
 if(viavis[a]!=gen&&!v.occ&&(!v.pad||v.pad==n)){
 viavis[a]=gen;
 for(int l=0;l<L;l++)if(visited[a+l*S]!=gen)visited[a+l*S]=gen,q.push_back(a+l*S);
 }
 }
 return q.size();
}
int main(int argc,char**argv){
 init();restore(argv[1]);
 for(int n:ids){
 Net&r=routes[n];stamp(r,-1);
 int bad=conflict(r,false);
 if(bad||r.miss){
 cerr<<n<<" "<<names[n]<<" bad="<<bad<<" miss="<<r.miss<<" ";
 for(int i:nets[n])if(nets[n].size()<20)cerr<<refs[i]<<":"<<flood(n,i)<<" ";
 if(bad)for(auto&p:r.paths)for(int k:p)if(grid[k].occ)cerr<<"("<<pos(k)<<","<<Z(k)<<") ";
 cerr<<endl;
 }
 stamp(r,1);
 }
 return 0;
}
