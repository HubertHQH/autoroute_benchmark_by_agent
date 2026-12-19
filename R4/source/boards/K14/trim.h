struct Eval{
 int len=0,via=0,ang=0,gnd=0,power=0;
 int score()const{return len+1400*via+37*ang+6*gnd+2*power;}
};
Eval quality(int n){
 Eval score;set<pair<int,int>>edges;set<int>vias;
 for(int k:group[n]){
 auto&t=tasks[k];
 for(int j:t.via)vias.insert(j);
 int prev=0,last=-1;
 for(int i:t.path){
 if(last>=0&&L(last)==L(i)){
 if(edges.insert(minmax(last,i)).second){
 int d=abs(i-last);score.len+=d==1||d==W?10:14;
 score.gnd+=L(i)==1;score.power+=L(i)==2;
 if(prev&&i-last!=prev)score.ang++;
 }
 prev=i-last;
 }else prev=0;
 last=i;
 }
 }
 score.via=(int)vias.size();
 return score;
}
bool newtree(int n,int startpoint,int pricevia,int cost1){
 ++stamp;
 auto &pins=nets[n];
 vi tree;
 vi rem=pins;
 auto vertex=[&](int i){if(same[i]!=stamp)tree.push_back(i),same[i]=stamp;};
 auto insertpad=[&](int a){
 for(int z=0;z<4;z++)if(P[a].l>>z&1)vertex(z*N+P[a].i());
 rem.erase(find(rem.begin(),rem.end(),a));
 };
 insertpad(startpoint);
 short *bl=rs(n)?special:blk,*vbl=rs(n)?vs:vb;
 int count=0;
 while(!rem.empty()){
 int a=-1,b=-1,mind=10000000;
 int score;
 for(int p:rem){
 int j=P[p].i();
 for(int i:tree){
 int dx=abs(X(i)-X(j)),dy=abs(Y(i)-Y(j));
 int sd=(max(dx,dy)*10+min(dx,dy)*4)+((P[p].l>>L(i)&1)?0:360);
 if(sd<mind)mind=sd,a=p,b=i;
 }
 }
 int k=group[n][count++];Task&t=tasks[k];
 ++it;
 int mask=0,xlo=W,xhi=0,ylo=H,yhi=0;
 for(int i:tree){mask|=1<<L(i);xlo=min(xlo,X(i));xhi=max(xhi,X(i));ylo=min(ylo,Y(i));yhi=max(yhi,Y(i));}
 Bucket pq;
 auto add=[&](int i,int g,int par){
 State&c=st[i];
 if((bl[i]&&bl[i]!=n)||(c.t==it&&c.g<=g)||occ(i,rs(n)))return;
 int dx=max({0,xlo-X(i),X(i)-xhi}),dy=max({0,ylo-Y(i),Y(i)-yhi});
 int h=(max(dx,dy)*10+min(dx,dy)*4)+((mask>>L(i)&1)?0:pricevia);
 c={g,par,it};pq.push({g+h,g,i});
 };
 for(int l=0;l<4;l++)if(P[a].l>>l&1)add(P[a].i()+l*N,0,-1);
 int limit=320000;
 int end=-1;
 while(!pq.empty()&&--limit){
 auto [f,g,i]=pq.top();pq.pop();
 auto&c=st[i];if(c.g!=g)continue;c.g=-1;
 if(same[i]==stamp){end=i;break;}
 int j=i%N,l=L(i);
 if((!vbl[j]||vbl[j]==n)&&vban[j]!=stamp&&!occ(j+V,rs(n))&&(c.par<0||L(c.par)==l)){
 for(int z=0;z<4;z++)if(z!=l)add(j+N*z,g+pricevia,i);
 }
 for(int d=0;d<8;d++){
 int u=i+dirs[d],cost=(d<4?10:14)+(l==1?cost1:l==2?2:0);
 if(c.par>=0&&i-c.par!=dirs[d]&&L(c.par)==l){
 cost+=33;
 if((X(i)-X(c.par))*(X(u)-X(i))+(Y(i)-Y(c.par))*(Y(u)-Y(i))<=0)cost+=80;
 }
 add(u,g+cost,i);
 }
 }
 if(end<0)return false;
 t.path.clear();
 for(int i=end;i>=0;i=st[i].par){t.path.push_back(i);vertex(i);}
 if(t.path.size()==1)return false;
 insertpad(a);build(t);
 for(int j:t.via){
 for(int z=0;z<4;z++)vertex(j+N*z);
 for(int k:circles[7])vban[j+k]=stamp;
 }
 }
 return true;
}
void trimnets(int trials){
 int hits=0;
 check(false);
 for(int n=1;n<376;n++){
 if(group[n].size()<2||plane(n)||(n>=117&&n<=125)||n==127||n==128||n==85||n==86||n==100||n==101)continue;
 paintnet(n,-1);map<int,vi> orig;
 auto old=quality(n),best=old;
 auto save=[&](){for(int k:group[n])orig[k]=tasks[k].path;};
 save();
 vi candidates=nets[n];shuffle(candidates.begin(),candidates.end(),rng);
 for(int j=0;j<min((int)candidates.size(),trials);j++){
 if(newtree(n,candidates[j],j%2?1260:890,j%2?7:5)){
 auto score=quality(n);
 if(score.via<=best.via&&score.score()<best.score()&&score.len<=old.len*1.10+100&&score.gnd<=old.gnd+60){
 best=score;save();
 }
 }
 }
 if(best.score()<old.score()){
 hits++;cout<<"net "<<n<<" cost "<<old.score()<<" to "<<best.score()<<" vias "<<old.via<<" -> "<<best.via<<" length "<<old.len<<" to "<<best.len<<endl;
 }
 for(int k:group[n]){tasks[k].path=orig[k];build(tasks[k]);}
 paintnet(n,1);
 }
 cout<<"tree changes "<<hits<<endl;check(false);output(label+".txt");
}
