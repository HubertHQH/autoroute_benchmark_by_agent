#define OPT
#include "opt.cpp"
double depth[]={0,1.5115,.6898,.8214,1.3866};
double physical(const Route&r){
 double len=0;
 for(int i=1;i<r.line.size();i++){
 int a=r.line[i-1],b=r.line[i];
 if(a/S!=b/S)len+=abs(depth[a/S]-depth[b/S]);
 else len+=step(b-a)<4?.05:sqrt(2.)*.05;
 }
 return len;
}
int row[V],avoid[V];
bool extend(Route&r,double dl){
 auto&p=r.line;double best=dl-.13;
 vector<int> saved;
 paint(r,-1);
 for(int i=0;i<p.size();i++)for(int q:TT[8])row[p[i]+q]=i+1;
 for(int h:r.holes)for(int l=0;l<L;l++)for(int q:TV[8])avoid[h+l*S+q]++;
 int dir[]={1,1+W,W,W-1,-1,-1-W,-W,1-W};
 for(int left=0;left+10<p.size();){
 int inc=p[left+1]-p[left],d=angleCode(inc),right=left+1;
 while(right+1<p.size()&&p[right+1]-p[right]==inc)right++;
 if(d<8&&right-left>=10){
 for(int sg:{1,-1}){
 for(int ramp=r.n==126?2:3;ramp<=20;ramp++){
 int initial=(d%2?2:4)*ramp;
 if(initial+6>right-left)continue;
 double base=(d%2?4-2*sqrt(2.):4*sqrt(2.)-4)*ramp*.05;
 for(int rise=0;rise<=min(32,3*ramp+12);rise++){
 if(rise>0&&rise<3)continue;
 double add=base+rise*(d%2?sqrt(2.):1.)*.1;
 if(add>dl+.14)break;
 double score=abs(dl-add)+(rise?.066:0);
 if(score>=best)continue;
 for(int top=r.n==126?4:6;top<=min(36,right-left-initial);top+=2){
 int len=initial+top;
 for(int a=left;a+len<=right;a++){
 int b=a+len;
 int c1=dir[(d+sg+8)%8],c2=dir[(d+2*sg+8)%8],c3=dir[(d-sg+8)%8],c4=dir[(d-2*sg+8)%8];
 if(a==left&&a>0&&corner(p[a]-p[a-1],c1)>30)continue;
 if(b==right&&b+1<p.size()&&corner(c3,p[b+1]-p[b])>30)continue;
 if(a!=left&&a-left<3||b!=right&&right-b<3)continue;
 double sc=score+.0005*top+.002*max(0,rise-ramp)+((a==left||b==right)?0:.005);
 if(sc>=best)continue;
 vector<int> w;
 int cur=p[a];bool okpath=true;
 auto go=[&](int v,int l){
 for(int i=0;okpath&&i<l;i++){
 cur+=v;
 if(!ok(obs[cur],r.n)||collision(cur,r.n)||avoid[cur]){okpath=false;break;}
 int j=row[cur]-1;
 if(j>=0&&(j<a-4||j>b+4)){okpath=false;break;}
 w.push_back(cur);}
 };
 go(c1,ramp);go(c2,rise);go(c1,ramp);
 go(inc,top);go(c3,ramp);go(c4,rise);go(c3,ramp);
 if(!okpath)continue;
 if(cur!=p[b])abort();
 saved.assign(p.begin(),p.begin()+a+1);
 saved.insert(saved.end(),w.begin(),w.end());
 saved.insert(saved.end(),p.begin()+b+1,p.end());best=sc;
 }
 }
 }
 }
 }
 }
 left=right;
 }
 for(int q:p)for(int j:TT[8])row[q+j]=0;
 for(int h:r.holes)for(int l=0;l<L;l++)for(int q:TV[8])avoid[h+l*S+q]--;
 if(saved.size())p.swap(saved);
 paint(r,1);
 return saved.size();
}
int main(int argc,char**argv){
 start();restore(argv[1]);
 map<int,int> index;for(auto&r:R)if(r.line.size())index[r.n]=r.id;
 for(int net=105;net<=137;net+=2){
 auto&a=R[index[net==137?422:net]],&b=R[index[net==137?423:net+1]];
 double s=physical(a)-physical(b);
 auto&r=s>0?b:a;
 for(int pass=0;pass<(r.n==126?4:2);pass++){
 double d=abs(physical(a)-physical(b));
 if(d<.12||!extend(r,d))break;}
 cerr<<net<<" diff "<<s<<" -> "<<physical(a)-physical(b)<<endl;
 }
 writefile(argv[2]);}
