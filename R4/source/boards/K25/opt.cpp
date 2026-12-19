#define PATCH
#include "patch.cpp"
int angleCode(int k){
 static int code[]={0,4,2,6,3,1,5,7,9};
 return code[step(k)];
}
int corner(int a,int b){
 if(!a||!b||a==b)return 0;
 int c=angleCode(a),d=angleCode(b);if(c==9||d==9)return 0;
 int t=abs(c-d);t=min(t,8-t);
 return t==1?30:t==2?142:400;
}
int walk(const vector<int>&p,int a,int b){
 int score=0;
 for(int i=a;i<=b;i++){
 if(i>a){
 int k=step(p[i]-p[i-1]);score+=k==8?0:k<4?10:14;
 }
 if(i>0&&i+1<p.size())score+=corner(p[i]-p[i-1],p[i+1]-p[i]);
 }
 return score;
}
int quality(Route&r){
 int t=walk(r.line,0,int(r.line.size())-1);
 for(int p:r.line)if(p/S==4)t+=5;
 return t;
}
int optLen=0,viaSave=0;
void refine(Route&r,int limit,int pass){
 if(r.b<0||r.line.empty()||r.n==2||r.n==1||r.n==4||r.n==414||r.n==422||r.n==423||r.id>=1948)return;
 auto orig=r;
 int old=quality(r);
 bool has4=any_of(r.line.begin(),r.line.end(),[](int p){return p/S==4;});
 layerCount=has4?5:4;
 if(r.holes.empty()&&old<=dist(r.a,r.b)+30)return;
 paint(r,-1);
 viaCost=pass==0?630:900;bend=pass==0?27:35;weight=pass==0?119:107;
 for(int k=0;k<2;k++){
 Route x=orig;
 if(!search(x,limit,k))continue;
 int save=int(r.holes.size())-int(x.holes.size());
 int dq=quality(x)-quality(r);
 if(save<0||dq>=save*840||!holeOK(x.holes))continue;
 if(dq>0&&x.line.size()>orig.line.size()*1.25+25)continue;
 r=move(x);
 }
 optLen+=old-quality(r);
 viaSave+=int(orig.holes.size())-int(r.holes.size());
 paint(r,1);
}
bool changeLine(Route&r,int a,int b){
 auto&p=r.line;
 int dx=X(p[b])-X(p[a]),dy=Y(p[b])-Y(p[a]);
 int hx=dx<0?-1:1,hy=dy<0?-W:W;
 int m=min(abs(dx),abs(dy)),u=abs(abs(dx)-abs(dy)),A=hx+hy,B=abs(dx)>abs(dy)?hx:hy;
 int best=walk(p,a,b),shortest=14*m+10*u;
 if(best<=shortest+((m&&u)?30:0))return false;
 int last=a>0?p[a]-p[a-1]:0,after=b+1<p.size()?p[b+1]-p[b]:0;
 vector<int> chosen;
 auto test=[&](int D,int cnt,int E,int num,int F=0,int tail=0){
 if(cnt<=0||tail<0)return;
 int z=shortest+corner(last,D)+corner(D,num?E:0)+corner(num?E:D,tail?F:after)+(tail?corner(F,after):0);
 if(z>=best)return;
 int q=p[a];vector<int> x;
 for(int i=0;i<m+u;i++){
 q+=i<cnt?D:i<cnt+num?E:F;
 if(!ok(obs[q],r.n)||collision(q,r.n))return;
 x.push_back(q);
 }
 if(q!=p[b])abort();
 chosen=move(x);best=z;
 };
 test(A,m,B,u);test(B,u,A,m);
 if(best>shortest+60&&m&&u){
 for(int i=1;i<m;i++)test(A,i,B,u,A,m-i);
 for(int i=1;i<u;i++)test(B,i,A,m,B,u-i);
 }
 if(chosen.empty())return false;
 p.erase(p.begin()+a+1,p.begin()+b+1);p.insert(p.begin()+a+1,chosen.begin(),chosen.end());
 return true;
}
void smooth(Route&r){
 if(r.line.size()<3||r.n==414||r.n==2||r.id>=1948)return;
 auto &p=r.line;
 paint(r,-1);
 for(int pass=0;pass<8;pass++){
 int cnt=0;
 reverse(p.begin(),p.end());
 for(int a=0;a+2<p.size();a++){
 if(a>0&&p[a]-p[a-1]==p[a+1]-p[a])continue;
 int k=a;
 vector<int> piv;
 for(int j=a+1;j<p.size()&&p[j]/S==p[a]/S;j++){
 if(j+1==p.size()||p[j+1]-p[j]!=p[j]-p[j-1]){
 piv.push_back(j);if(piv.size()>8)break;
 }}
 for(int j=int(piv.size())-1;j>0;j--)if(changeLine(r,a,piv[j])){cnt++;break;}
 }
 if(!cnt&&pass>1)break;
 }
 paint(r,1);
}
#ifndef OPT
int main(int argc,char**argv){
 start();restore(argv[1]);penalty=500000;hscale=0;
 vector<int> order;
 for(auto&r:R)order.push_back(r.id);
 for(int pass=0;pass<atoi(argv[3]);pass++){
 shuffle(order.begin(),order.end(),rng);
 for(int id:order)refine(R[id],pass==0?26000:38000,pass);
 cerr<<"pass "<<pass<<" "<<clock()/1000.<<" seconds saved "<<viaSave<<" vias cost "<<optLen<<endl;
 }
 for(auto&r:R)smooth(r);
 writefile(argv[2]);
}
#endif
