struct BQ{
 vector<Qnode> q[B];vector<int> touched;int lo;
 void clear(){for(int a:touched)q[a].clear();touched.clear();lo=B;}
 void put(int k,int g,int f){
 f=min(f/5,B-1);
 if(q[f].empty())touched.push_back(f);
 q[f].push_back({k,g});lo=min(lo,f);
 }
 int top(){
 while(lo<B&&q[lo].empty())lo++;
 return lo;
 }
 Qnode pop(){auto p=q[lo].back();q[lo].pop_back();return p;}
}qs[2];
int goalCost[2][L];
vector<int> bsearchpath(int n,int id,int goal,int goalmask){
 int src=pad[id].p,m=pad[id].m;
 gen++;int ct[]={0,0};
 int tar[]={goal,src};
 for(int s=0;s<2;s++){
 qs[s].clear();
 for(int l=0;l<L;l++)goalCost[s][l]=((s?m:goalmask)&(1<<l))?0:viaCost*35/100;
 }
 for(int k:tree){
 if(hard&&grid[k].occ)continue;
 visited[k]=-gen;distg[k]=0;pred[k]=0;
 qs[1].put(k,0,oct(k,src)*weight/100+goalCost[1][Z(k)]);
 }
 for(int l=0;l<L;l++)if((m>>l)&1){
 int k=src+l*S;
 if(visited[k]==-gen)return {k};
 if(hard&&grid[k].occ)continue;
 visited[k]=gen;distg[k]=0;pred[k]=0;
 qs[0].put(k,0,oct(k,goal)*weight/100+goalCost[0][l]);
 }
 int best=1<<29,finish[2],extra=0;
 for(int cnt=0;cnt<budget;cnt++){
 int left=qs[0].top(),right=qs[1].top();
 if(left==B||right==B)break;
 if(best<1<<29&&++extra>60)break;
 int s=(ct[0]>ct[1]+15)?1:(ct[1]>ct[0]+15)?0:(right<left);
 auto [k,g]=qs[s].pop();
 if(g!=distg[k])continue;
 int z=Z(k),a=xy(k),mark=s?-gen:gen;
 int pd=pred[k],prev=k-pd;ct[s]++;
 int dircost=(pd&&abs(prev)<S/2)?bendCost:0;
 for(int u=0;u<8;u++){
 int d=dx[u],b=k+d;
 Cell &c=grid[b];if((c.pad&&c.pad!=n)||(hard&&c.occ))continue;
 int cost=g+10+4*(u&1)+(prev==d?0:dircost)-(c.pairpref?2:0);
 if(visited[b]==mark&&distg[b]<=cost)continue;
 if(visited[b]==-mark){
 int val=cost+distg[b]+((pred[b]&&abs(pred[b]-b)<S/2&&pred[b]-b!=d)?bendCost:0);
 if(val<best)best=val,finish[s]=k,finish[!s]=b;
 continue;
 }
 cost+=c.hist+(c.occ?pen:0);
 if(visited[b]==mark&&distg[b]<=cost)continue;
 visited[b]=mark;distg[b]=cost;pred[b]=k;
 int h=oct(b,tar[s])*weight/100+goalCost[s][z];
 qs[s].put(b,cost,cost+h);
 }
 if(viavis[a]==gen||vv[a])continue;
 Cell &c=grid[VL+a];if((c.pad&&c.pad!=n)||(hard&&c.occ))continue;
 viavis[a]=gen;
 int cost=g+viaCost+c.hist+(c.occ?pen*5:0);
 for(int l=0;l<L;l++)if(l!=z){
 int b=a+l*S;
 if(visited[b]==mark&&distg[b]<=cost)continue;
 if(visited[b]==-mark){
 int val=cost+distg[b];if(val<best)best=val,finish[s]=k,finish[!s]=b;
 continue;
 }
 visited[b]=mark;distg[b]=cost;pred[b]=k;
 int h=oct(b,tar[s])*weight/100+goalCost[s][l];
 qs[s].put(b,cost,cost+h);
 }
 }
 popped+=ct[0]+ct[1];
 if(best==1<<29)return {};
 vector<int> path;
 for(int s=0;s<2;s++){
 for(int k=finish[s];k;k=pred[k]){
 if(!path.empty()&&Z(k)!=Z(path.back()))path.push_back(xy(k)+VL);
 path.push_back(k);
 }
 if(!s)reverse(path.begin(),path.end());
 }
 return path;
}
