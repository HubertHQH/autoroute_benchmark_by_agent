mt19937 rng(63);
int heur,viafee,bend;
bool route(int t,int limit,int penalty,Result &ans){
Edge &e=edges[t-1];
int n=e.a.n,a=e.a.id(),b=e.b.id();bool plane=e.length<0;
if(!plane&&a==b){ans.path={a};return true;}
priority_queue<Node>q[2];tag+=4;int side=0;
auto push=[&](int i,int g,int p){
 if(i<0||i>=N||!ok(tr[i],n)||done[i]>=tag+2)return;
 if(done[i]>=tag&&(done[i]!=tag+side||dista[i]<=g))return;
 if(block(i,n)){if(!penalty)return;g+=penalty;}
 if(penalty)g+=min(240,(int)hist[i]);
 if(done[i]==tag+side&&dista[i]<=g)return;
 int goal=side?a:b;
 int x=abs(i%W-goal%W),y=abs(i%S/W-goal%S/W);
 int h=plane?0:heur*max(x,y)+(heur*41/100)*min(x,y)+(!(side?e.a:e.b).h&&goal/S!=i/S?viafee/2:0);
 dista[i]=g;pr[i]=p;done[i]=tag+side;q[side].push({g+h,g,i});
};
if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
if(!plane){side=1;
if(e.b.h){for(int l=0;l<L;l++)push(b%S+l*S,0,-1);}else push(b,0,-1);}
int best=1e9,A=-1,B=-1,countdown=200;
while(limit-->0){
 if(!plane)side=1-side;
 if(q[side].empty())break;
 auto u=q[side].top();q[side].pop();int i=u.i;
 if(done[i]>=tag+2)continue;
 done[i]=tag+side+2;
 auto visit=[&](int j,int cost){
  if(done[j]>=tag&&((done[j]-tag)&1)!=side){
   int val=u.g+cost+dista[j];
   if(val<best)A=i,B=j,best=val;
   return;}
  push(j,u.g+cost,i);};
 for(int r=0;r<8;r++){
  int j=i+D[r];visit(j,(r%2?14:10)+(pr[i]>=0&&i-pr[i]!=D[r]?bend:0));}
 if(ok(vi[i%S],n)){
   int v=N+i%S;
   bool blocked=block(v,n);
   if(!blocked||penalty){
    int add=(blocked?penalty*11:0)+(penalty?min(2400,(int)hist[v]):0);
    if(plane){if(u.g+add<best)A=i,best=u.g+add;}
    else for(int l=0;l<L;l++)if(l!=i/S)visit(i%S+l*S,viafee+add);
   }
 }
 if(A!=-1&&(plane?u.g>=best:--countdown<=0))break;
}
if(A<0)return false;
for(int i=A;i>=0;i=pr[i])ans.path.push_back(i);
reverse(ans.path.begin(),ans.path.end());
for(int i=B;i>=0;i=pr[i])ans.path.push_back(i);
if(plane)ans.vias.push_back(A%S);
else for(int j=1;j<ans.path.size();j++)if(ans.path[j]/S!=ans.path[j-1]/S){
 int v=ans.path[j]%S;
 for(int w:ans.vias){
  int x=w%W-v%W,y=w/W-v/W;if(x*x+y*y<65)return false;}
 ans.vias.push_back(v);
}
return true;
}
int main(int argc,char**argv){
 init();templates();tasks();
 id=edges.size();int missing=id,best=id;vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 for(int pass=0;pass<atoi(argv[1])&&missing;pass++){
  int hardcount=0,softcount=0;
  if(pass)shuffle(todo.begin(),todo.end(),rng);
  vector<int> next;
  for(int t:todo){
   if(!res[t].path.empty())continue;
   Result r;Edge&e=edges[t-1];
   heur=pass?16:18;viafee=e.length>14?560:830;bend=34;
   if(!route(t,pass?115000:280000,0,r)){
    if(!pass){next.push_back(t);continue;}
    r=Result();heur=13+rng()%5;viafee=670;bend=29;
    int pen=70+rng()%80;
    if(!route(t,450000,pen,r)){
     cerr<<"stuck "<<t<<" "<<net[t]<<" "<<e.a.ref<<" "<<e.b.ref<<endl;
     next.push_back(t);continue;
    }
    auto knocked=conflicts(r,net[t],true);
    if(knocked.size()>5){next.push_back(t);continue;}
    for(int j:knocked){
      remove_edge(j);res[j]=Result();next.push_back(j);missing++;
    }
    softcount++;
   }else hardcount++;
   res[t]=move(r);mask(res[t]);place(t);missing--;
  }
  todo=move(next);
  cerr<<clock()<<" pass "<<pass<<" miss "<<missing<<" hard "<<hardcount<<" soft "<<softcount<<" heap "<<heap.size()<<" left ";
  for(int j:todo)cerr<<net[j]<<"."<<j<<" ";cerr<<endl;
  if(missing<best){
    best=missing;dump("neg"+to_string(missing));}
 }
}
