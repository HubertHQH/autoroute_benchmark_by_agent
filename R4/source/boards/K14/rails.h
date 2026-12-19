int slow[4*N],modepower;
inline int margin(int i,int n){
 if(slow[i])return slow[i]-1;
 int val=0;
 int rang=n==1?3:2;
 for(int k:circles[rang]){
 int j=i+k;
 if((blk[j]&&blk[j]!=n)||cell[j].cnt){
 int dx=X(i)-X(j),dy=Y(i)-Y(j),d=dx*dx+dy*dy;
 int pen=d<=1?29:d<=2?13:d<=4?6:d<=5?4:1;
 if(n!=1)pen=d<=1?25:d<=2?10:2;
 val=max(val,pen);
 if(d<=1)break;
 }
 }
 if(modepower==2)val=val*2;
 slow[i]=val+1;return val;
}
int powercost(Task&t){
 int co=0,last=-1,prev=0;
 for(int i:t.path){
 if(last>=0){
 if(L(last)!=L(i)){if(vowned[i%N]!=stamp)co+=2000;prev=0;}
 else{
 int d=abs(last-i);
 int ad=(d==1||d==W?10:14)+(L(i)==1?12:L(i)==2?2:0)+margin(i,t.n);
 if(same[i]==stamp&&same[last]==stamp)ad=2;
 co+=ad;
 if(prev&&prev!=i-last)co+=41;
 prev=i-last;
 }
 }
 last=i;
 }
 return co;
}
void rail(int mode){
 modepower=mode;
 check(false);
 vi order={1,4,239,240,243,245,246,211};
 for(int n=165;n<=188;n++)order.push_back(n);
 for(int n:order){
 if(n!=1&&n!=4&&group[n].size()!=1)continue;
 paintnet(n,-1);
 memset(slow,0,sizeof(slow));
 for(int k:group[n]){
 auto&t=tasks[k];
 ++stamp;for(int h:group[n])if(h!=k)own(tasks[h]);
 int cost=powercost(t),old=cost;
 Task best=t;
 int sz=t.path.size();
 layer1=15;layer2=2;
 bend=44;viacost=1690;
 for(int r=0;r<2;r++){
 if(route(t,r,105,750000,true)){
 int nc=powercost(t);
 if(nc<cost&&t.path.size()<=sz*1.35+10&&t.via.size()<=best.via.size())cost=nc,best=t;
 }
 }
 t=move(best);
 if(cost!=old)cout<<"rail "<<n<<" "<<P[t.a].ref<<" "<<P[t.b].ref<<" cost "<<old<<"->"<<cost<<" v "<<t.via.size()<<" len "<<sz<<"->"<<t.path.size()<<endl;
 }
 paintnet(n,1);
 }
 check(false);output(label+".txt");
}
