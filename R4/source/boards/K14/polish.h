int metric(Task&t){
 int c=0,prev=0,last=-1;
 for(int i:t.path){
 if(last>=0){
 if(L(i)!=L(last)){if(vowned[i%N]!=stamp)c+=1280;prev=0;}
 else {
 int d=i-last;
 int a=(abs(d)==1||abs(d)==W)?10:14;
 if(same[i]==stamp&&same[last]==stamp)a=1;
 else if(L(i)==1)a+=6;
 else if(L(i)==2)a+=2;
 c+=a;
 if(prev&&d!=prev){
 c+=44;
 int x=X(i)-X(last),y=Y(i)-Y(last);
 int dx=X(last)-X(last-prev),dy=Y(last)-Y(last-prev);
 if(dx*x+dy*y<=0)c+=70;
 }
 prev=d;
 }
 }
 last=i;
 }
 return c;
}
void optimize(int passes){
 int change=0;
 check(false);
 vi order;
 for(int i=0;i<tasks.size();i++)if(!plane(tasks[i].n)&&!(tasks[i].n>=117&&tasks[i].n<=125)&&tasks[i].n!=275&&tasks[i].n!=276)order.push_back(i);
 for(int k=0;k<passes;k++){
 shuffle(order.begin(),order.end(),rng);
 visits=0;int before=0,after=0;
 for(int i:order){
 auto&t=tasks[i];int n=t.n;
 int dx=abs(X(t.path.front())-X(t.path.back())),dy=abs(Y(t.path.front())-Y(t.path.back()));
 if(t.via.empty()&&t.path.size()<=max(dx,dy)+1&&group[n].size()==1){
 int b=0;
 for(int a=2;a<t.path.size();a++)b+=t.path[a]-t.path[a-1]!=t.path[a-1]-t.path[a-2];
 if(b<=1)continue;
 }
 paintnet(n,-1);
 ++stamp;for(int h:group[n])if(i!=h)own(tasks[h]);
 Task best=t;
 int co=metric(t);
 before+=co;
 viacost=(k==1)?1320:875;
 layer1=6;layer2=2;
 bend=(k==1)?36:29;
 bool rev=rng()%2;
 for(int q=0;q<(k==0?2:1);q++){
 if(route(t,rev^(q!=0),k==1?114:104,210000,true)){
 int nc=metric(t);
 if(nc<co)co=nc,best=t,change++;
 }
 }
 after+=co;
 t=move(best);
 paintnet(n,1);
 }
 cout<<k<<" change "<<change<<" metric "<<before<<" -> "<<after<<endl;
 check(false);
 output(label+to_string(k)+".txt");
 }
 output(label+".txt");
}
