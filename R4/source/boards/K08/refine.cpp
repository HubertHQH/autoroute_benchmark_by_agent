#define main optMain
#include "opt.cpp"
#undef main
int score(int n,const Net&r){
 Quality q(r);
 return q.len+q.bends*38+(n==1||n==10?220:1200)*q.vias+(q.inner?4500+q.inner*3:0);
}
bool moveOne(int n,int pass){
 auto &s=sol[n];
 if(n==1||n==10)return false;
 hard=0;penalty=60+rng()%125;
 vprice=650+rng()%1250;root=rng()%nets[n].size();
 bend=25+rng()%30;heur=104+rng()%20;
 paint(n,-1);
 Net prev=move(s);routeNet(n);
 auto back=[&](){s=move(prev);paint(n,1);return false;};
 if(s.fail||score(n,s)>=score(n,prev))return back();
 vector<int> bad;
 if(conflicts(0,false))abort();
 auto clash=[](int n){
  long c=0;
  for(auto &r:sol[n].paths){
   for(int p:r.pts)c+=board[r.g][p].used;
   for(int p:r.vs)c+=board[r.g][p+V].used;
  }
  return c;
 };
 if(clash(n)){
  long base[200];
  for(int m=1;m<200;m++)if(m!=n)base[m]=clash(m);
  paint(n,1);
  for(int m=1;m<200;m++)if(m!=n&&base[m]!=clash(m))bad.push_back(m);
  paint(n,-1);
 }
 if(bad.size()>4)return back();
 vector<Net> prior;
 int delta=score(n,s)-score(n,prev);
 int dv=Quality(s).vias-Quality(prev).vias;
 bool ok=true;
 paint(n,1);
 shuffle(bad.begin(),bad.end(),rng);hard=1;
 for(int m:bad){prior.push_back(move(sol[m]));for(auto&r:prior.back().paths)paint(r,-1);}
 for(int i=0;i<bad.size();i++){
  int m=bad[i];auto &t=sol[m];
  root=rng()%nets[m].size();heur=108;vprice=825;
  routeNet(m);
  if(t.fail||score(m,t)>score(m,prior[i])+1250){
   Net trial=move(t);root=-1;routeNet(m);
   if(!trial.fail&&(t.fail||score(m,trial)<score(m,t)))t=move(trial);
  }
  paint(m,1);
  if(t.fail)ok=false;
  dv+=Quality(t).vias-Quality(prior[i]).vias;
  delta+=score(m,t)-score(m,prior[i]);
 }
 if(ok&&delta<0&&dv<=0&&!conflicts(n,false)){
  cerr<<"accept "<<n<<" with ";for(int m:bad)cerr<<m<<" ";cerr<<" dv="<<dv<<" delta="<<delta<<endl;
  return true;
 }
 paint(n,-1);
 for(int i=0;i<bad.size();i++){
  int m=bad[i];paint(m,-1);sol[m]=move(prior[i]);paint(m,1);
 }
 return back();
}
int main(int argc,char**argv){
 string prefix=argv[1],src=argv[2];int passes=atoi(argv[3]);
 init();accessInit();readsol(src+".sol");nlayers=2;inner=22;
 vector<int> order;
 for(int n=1;n<200;n++)if(sol[n].paths.size())order.push_back(n);
 for(int k=0;k<passes;k++){
  shuffle(order.begin(),order.end(),rng);
  expansions=0;
  int total=0;
  for(int n:order){
   if(k%3==2){
    hard=1;vprice=925;heur=104;root=rng()%nets[n].size();bend=40;
    total+=improve(n);
   }else if(Quality(sol[n]).vias)
    total+=moveOne(n,k);
  }
  int v=0,t=0;
  for(int n:order){if(conflicts(n,false))abort();v+=Quality(sol[n]).vias;t+=Quality(sol[n]).inner;}
  cerr<<"pass "<<k<<" "<<clock()*.001<<" exp "<<expansions<<" changed "<<total<<" v="<<v<<" inner="<<t<<endl;
  save(prefix+".sol");dump(prefix+".txt");
 }
}
