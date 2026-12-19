#include "geom.h"
#include "feeds.h"
string nm[1000];map<string,int> nb;
vector<int> lines[1000];
int zmap[6]={0,11,2,4,7,9};
double len[1000],vz[1000];
int level(int l){int i=0;while((l>>i)>1)i++;return zmap[i];}
bool freePath(int i,P a,P b,double margin,int mate){
 auto g=obs[i];
 if(!inside(a,R)||!inside(b,R))return false;
 if(!ok(g.n,g.l,a,b,R+margin))return false;
 return !each(a,b,.32,[&](auto&v){
 for(int j:v)if(i!=j&&(obs[j].l&g.l)){
 auto &q=obs[j];
 if(q.n==g.n&&q.dist(a,b)<sq(q.r+.23))return true;
 if(q.n==mate&&q.dist(a,b)<sq(q.r+.32))return true;
 }
 return false;
 });
}
struct Option{int i=-1;double amount=0,score=0;vector<P> path;};
Option tryTune(int n,int m,double gap,set<int> used){
 Option best;double want=min(gap,4.7);
 for(int i:lines[n]){
 if(used.count(i))continue;
 auto g=obs[i];P delta=g.b-g.a;
 double l=delta.len();if(l<1.65)continue;
 P d=delta*(1/l);
 double maxgain=2.5*min(2.0,l-.8);
 if(maxgain<best.score)continue;
 for(double adj:{.0,.15,.3,.5,.8,1.2,1.6,2.,2.5,3.,3.5,4.}){
 double gain=want-adj;if(gain<.16||gain<best.score)continue;
 for(double cham:{0.,.6,.4}){
 double extra=cham?0.5*(gain-4*cham*(sqrt(2.)-1)):0.;
 double c=cham?cham:gain/(2*(sqrt(2.)-1));
 if((cham&&extra<.32)||extra+c*2>3.4||c<.19)continue;
 double plateau=cham?.78:.58;
 double w=(cham?4:2)*c+plateau;
 if(l<w+.76)continue;
 for(int s:{1,-1}){
 P h={-d.y*s,d.x*s};
 for(double a=.38;a<=l-w-.379;a+=.25){
 P u=g.a+d*a;
 vector<P> t{u,u+(d+h)*c};
 if(cham){t.push_back(t.back()+h*extra);t.push_back(t.back()+(d+h)*c);}
 t.push_back(t.back()+d*plateau);
 if(cham){t.push_back(t.back()+(d-h)*c);t.push_back(t.back()-h*extra);}
 t.push_back(u+d*w);
 double merit=gain-(cham?.19:0)-abs(l/2-a-w/2)*.006;
 if(merit<=best.score)continue;
 bool good=true;
 for(int j=1;j<t.size();j++)if(!freePath(i,t[j-1],t[j],.03,m)){good=false;break;}
 if(good){best={i,gain,merit,t};break;}
 }
 }
 }
 }
 }
 return best;
}
void tune(int n,int m){
 double x=len[n]+vz[n],y=len[m]+vz[m];if(x>y){swap(x,y);swap(n,m);}
 double gap=y-x;
 if(gap<.22||x<5.0||gap>7.5||gap>.27*x||nets[n].size()!=2||nets[m].size()!=2)return;
 set<int> used;double initial=gap;
 for(int cnt=0;cnt<2&&gap>=.22;cnt++){
 Option best=tryTune(n,m,gap,used);
 if(best.i<0||best.amount<min(.8,gap*.4))break;
 auto g=obs[best.i];used.insert(best.i);
 obs[best.i].b=best.path.front();
 for(int j=1;j<best.path.size();j++)track(n,g.l,best.path[j-1],best.path[j]);
 track(n,g.l,best.path.back(),g.b);
 gap-=best.amount;
 }
 if(initial>gap)cerr<<n<<" "<<nm[n]<<" "<<initial<<" -> "<<gap<<endl;
}
int main(int argc,char**argv){
 readpads();ifstream file("nets");string line;
 while(getline(file,line)){int n;istringstream s(line);s>>n>>nm[n];nb[nm[n]]=n;}
 ifstream f(string(argv[1])+".txt");
 int n,l;P a,b;double w;
 while(f>>n>>l>>a.x>>a.y>>b.x>>b.y>>w){
 if(l==ALL)via(n,a);
 else{lines[n].push_back(obs.size());track(n,l,a,b,w/2);len[n]+=(a-b).len();}
 }
 for(int i=np;i<obs.size();i++)if(obs[i].type==2){
 auto g=obs[i];int top=12,bot=-1;
 for(int j:lines[g.n])if(pointseg(g.a,obs[j].a,obs[j].b)<1e-10)top=min(top,level(obs[j].l)),bot=max(bot,level(obs[j].l));
 if(bot>top)vz[g.n]+=(bot-top)*1.6/11;
 }
 for(int n=1;n<1000;n++){
 string s=nm[n];if(s.size()<2||s.substr(s.size()-2)!="_P")continue;
 s.back()='N';int m=nb[s];if(!m)continue;
 tune(n,m);
 }
 save(string(argv[2])+".txt");
}
