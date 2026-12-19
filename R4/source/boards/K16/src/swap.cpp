#include "local.h"
// Attempt local exchanges keeping the unchanged tracks in place. Roll back on any unresolved intersection.
int locked[2000],inside[2000],counts[N+S];
bool frozen(int i){auto&t=T[i];return t.n==192||t.j<0||rf(t.n)||t.n==218||t.n==219;}
struct Score{
 int len=0, turns=0, vias=0, in2=0, sharp=0;
 int value(){return len+turns*31+vias*1140+in2*3/4+sharp*85;}
};
int seenVia[S],seenEdge[N];
Score calc(set<int> nets){
 Score r;
 for(int n:nets){
 for(int j:bynet[n]){
 auto&t=T[j];int p=-1,pp=-1;
 for(int u:t.path){
 if(p>=0){
 if(isvia(p,u)){
 if(!seenVia[u%S])r.vias++,seenVia[u%S]=1;
 }else{
 int k=direction(p,u);if(!(seenEdge[p]&(1<<k))){
 seenEdge[p]|=1<<k;seenEdge[u]|=1<<direction(u,p);
 int d=k<4?10:14;r.len+=d;
 if(p>=S*2)r.in2+=d;
 if(pp!=-1&&!isvia(pp,p)&&p-pp!=u-p){
 r.turns++;
 if((X(p)-X(pp))*(X(u)-X(p))+(Y(p)-Y(pp))*(Y(u)-Y(p))<=0)r.sharp++;
 }
 }
 }
 }
 pp=p;p=u;
 }
 }
 for(int j:bynet[n])for(int p:T[j].path)seenVia[p%S]=seenEdge[p]=0;
 }
 return r;
}
int effort;
bool trychange(int k,int iteration){
 map<int,vector<int>> before;
 set<int> affected;vector<int>queue{k};
 int deltaScore=0;
 auto remember=[&](int i){
 auto&t=T[i];if(!affected.count(t.n))deltaScore+=calc({t.n}).value();
 affected.insert(t.n);before[i]=t.path;inside[i]=1;apply(t,-1);
 };
 remember(k);int id=0;bool ok=true;
 while(id<queue.size()&&ok){
 int i=queue[id++];auto&t=T[i];int n=t.n;
 for(int j:bynet[n])if(j!=i){
 apply(T[j],-1,false);
 if(locked[j]||frozen(j))lockpath(T[j],-1);
 }
 paint(n,i,true);
 bool target=i==k;
 viaCost=target?(iteration%3==2?1250:1950):1000;
 if(n>=13&&n<=32)viaCost+=320;
 inPlane=target?(iteration%3==2?21:9):9;
 bend=target?43:33;
 heur=target?(iteration%3==0?12:11):13;
 int a=t.i,b=t.j;
 if((iteration+(target?0:id))%2)swap(a,b);
 toll=target?(iteration%3==1?155:68):0;
 int limit=measure(t.path);
 auto path=hard(a,b,limit+(target?0:500),target?effort:effort/2);
 if(!target&&(path.empty()||measure(path)>limit+340)&&id<4&&queue.size()<6){
 toll=105;
 auto soft=hard(b,a,limit+550,effort/2);
 if(!soft.empty()&&(path.empty()||measure(soft)<measure(path)))path=move(soft);
 }
 int newcost=path.empty()?10000000:measure(path);
 paint(n,i,false);
 for(int j:bynet[n])if(j!=i){
 apply(T[j],1,false);
 if(locked[j]||frozen(j))lockpath(T[j],1);
 }
 if(path.empty()||(target&&newcost>=limit)){ok=false;break;}
 t.path=move(path);
 // Collect paths obstructing this trial. Unrouted paths stay out of the resource field.
 for(int j:bynet[n])if(j!=i)apply(T[j],-1,false);
 int c=conflict(t);
 for(int j:bynet[n])if(j!=i)apply(T[j],1,false);
 if(c){
 // mark trial path independently for symmetric intersection detection
 lockpath(t,1);
 for(int j=0;j<T.size();j++){
 if(inside[j]||T[j].n==n||frozen(j))continue;
 bool hit=false;int prev=-1;
 for(int p:T[j].path){
 if(rigid[p]||(p%S==prev&&rigid[N+prev])){hit=true;break;}
 prev=p%S;
 }
 if(hit){queue.push_back(j);remember(j);if(queue.size()>7){ok=false;break;}}
 }
 lockpath(t,-1);
 }
 apply(t,1);lockpath(t,1);locked[i]=1;
 }
 if(ok){
 Score after=calc(affected);
 deltaScore-=after.value();
 int cost=0;
 for(auto&[j,old]:before)swap(T[j].path,old);
 Score prior=calc(affected);
 for(auto&[j,old]:before)swap(T[j].path,old);
 if(after.vias>prior.vias || deltaScore<=0 || after.len>prior.len+1450)ok=false;
 if(ok)cout<<clock()<<" n "<<T[k].n<<" task "<<k<<" reroutes "<<queue.size()<<" saved "<<prior.vias-after.vias<<" len "<<prior.len-after.len<<" in2 "<<prior.in2-after.in2<<" value "<<deltaScore<<endl;
 }
 for(auto&[j,old]:before){
 auto&t=T[j];
 if(locked[j]){lockpath(t,-1);if(!ok)apply(t,-1);}
 if(!ok){t.path=move(old);apply(t,1);}
 locked[j]=inside[j]=0;
 }
 return ok;
}
int main(int argc,char**argv){
 loadpath(argc>3?argv[3]:"h1");
 set<int> all;for(int i=0;i<T.size();i++){
 all.insert(T[i].n);if(frozen(i))lockpath(T[i],1);
 }
 mt19937 rng(35);test();
 for(int it=0;it<atoi(argv[1]);it++){
 vector<int>L;
 for(int i=0;i<T.size();i++)if(!frozen(i)&&vias(T[i].path))L.push_back(i);
 if(it)shuffle(L.begin(),L.end(),rng);
 effort=it%3==0?90000:165000;
 int ok=0;
 for(int i:L)ok+=trychange(i,it);
 auto score=calc(all);
 cout<<"iter "<<it<<" tick "<<clock()<<" win "<<ok<<" via "<<score.vias<<" len "<<score.len<<" bends "<<score.turns<<" inner "<<score.in2<<" sharp "<<score.sharp<<endl;
 test();writeall(string(argv[2])+to_string(it));
 }
}
