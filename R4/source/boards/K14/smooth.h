int turn(int d,int e){
 if(!d||!e||d==e)return 0;
 auto unit=[](int a){return pair<int,int>{a%W>1?-1:a%W< -1?1:a%W,(a>1)-(a< -1)};};
 auto a=unit(d),b=unit(e);
 int dot=a.first*b.first+a.second*b.second;
 return dot>0?30:dot==0?250:2000;
}
int costpath(vi&p){
 int d=0,c=0;
 for(int k=1;k<p.size();k++){
 int e=p[k]-p[k-1];
 c+=turn(d,e)+(abs(e)==W||abs(e)==1?10:14);
 if(k>=2&&d!=e&&k+1<p.size()&&p[k+1]-p[k]!=e)c+=10;
 d=e;
 }
 return c;
}
int signum(int d){return (d>0)-(d<0);}
void pull(vi&p,int n){
 int z=(int)p.size();
 if(z<3)return;
 auto legal=[&](int i){return ((rs(n)?special[i]:blk[i])==0||(rs(n)?special[i]:blk[i])==n)&&!occ(i,rs(n));};
 int best=costpath(p);
 for(int rep=0;rep<8;rep++){
 z=(int)p.size();
 vi next;
 vi bends={0};
 for(int k=1;k+1<z;k++)if(p[k]-p[k-1]!=p[k+1]-p[k])bends.push_back(k);
 bends.push_back(z-1);
 if(bends.size()==2)break;
 for(int a=0;a+1<bends.size();a++){
 for(int b=a+1;b<bends.size()&&b-a<=6;b++){
 for(int variant=0;variant<4;variant++){
 int i=bends[a]+(variant&1?1:0),j=bends[b]-(variant&2?1:0);
 if(i+2>j)continue;
 int x=X(p[j])-X(p[i]),y=Y(p[j])-Y(p[i]),s=signum(x),t=signum(y);
 int dd=s+t*W,diag=min(abs(x),abs(y)),ax=abs(abs(x)-abs(y)),da=abs(x)>abs(y)?s:t*W;
 for(int order=0;order<2;order++){
 if(order==1&&(!diag||!ax))continue;
 vi cand(p.begin(),p.begin()+i+1);bool ok=true;
 for(int m=0;m<diag+ax;m++){
 int d=(order==0?m<diag:m>=ax)?dd:da;
 int u=cand.back()+d;
 if(!legal(u)){ok=false;break;}
 cand.push_back(u);
 }
 if(!ok||cand.back()!=p[j])continue;
 cand.insert(cand.end(),p.begin()+j+1,p.end());
 int score=costpath(cand);
 if(score<best)next=move(cand),best=score;
 }
 }
 }
 }
 if(next.empty())break;
 p=move(next);
 }
}
void smooth(){
 int del=0,red=0;
 for(int n=1;n<376;n++){
 if(group[n].empty()||(n>=117&&n<=125)||n==275||n==276||n==1||n==4||n==130||n==192||(n>=165&&n<=188))continue;
 paintnet(n,-1);
 for(int k:group[n]){
 auto&t=tasks[k];
 ++stamp;
 for(int a:group[n])if(a!=k)own(tasks[a]);
 vi out;
 auto&p=t.path;
 out.push_back(p[0]);
 for(int i=0;i+1<p.size();){
 if(L(p[i+1])!=L(p[i])){out.push_back(p[++i]);continue;}
 int j=i+1;
 while(j+1<p.size()&&L(p[j+1])==L(p[j])&&same[p[j]]!=stamp)j++;
 vi s(p.begin()+i,p.begin()+j+1);
 int old=costpath(s);
 if(!plane(n)||old>=10*(int)s.size()+220)pull(s,n);
 red+=old-costpath(s);
 out.insert(out.end(),s.begin()+1,s.end());
 i=j;
 }
 del+=(int)p.size()-(int)out.size();p=move(out);build(t);
 }
 paintnet(n,1);
 }
 check(false);cout<<"saved "<<del<<" score "<<red<<endl;output(label+".txt");
}
