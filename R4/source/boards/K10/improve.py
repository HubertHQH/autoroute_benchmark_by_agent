from pathlib import Path
s=Path('v4.cpp').read_text()
def rep(a,b):
 global s
 assert a in s
 s=s.replace(a,b)
rep('int main(int argc', '''int score(vector<Route>&rs){
 int total=0;
 for(auto &r:rs){
  auto &a=r.pts;
  int d=0;
  for(int i=1;i<a.size();i++){
   int u=a[i-1],v=a[i];
   if(Z(u)!=Z(v)){total+=r.n<=2?285:815;d=0;}
   else{
    total+=dist(u,v);
    if(d&&d!=v-u)total+=45;
    d=v-u;
   }
  }
 }
 return total;
}
void improve(vector<pair<int,int>> order,string file){
 strict=true;
 fill(hist,hist+N,0);fill(histV,histV+S,0);
 vector<int> nets;
 for(auto [d,n]:order)nets.push_back(n);
 for(int j=0;j<4;j++){
  expanded=0;
  shuffle(nets.begin(),nets.end(),rng);
  viaCost=j%2==0?730:565;
  turn=j%2==0?45:32;
  weight=j==0?109:j==1?104:101;
  powerCost=j%2?220:195;
  int improved=0;
  for(int n:nets){
   auto before=routes[n];
   auto ps=pads[n];
   if(ps.size()==2){if(j%2==0)reverse(pads[n].begin(),pads[n].end());}
   else if(j>0)shuffle(pads[n].begin(),pads[n].end(),rng);
   for(auto &r:before)mark(r,-1);
   int miss=route(n);
   if(miss||score(routes[n])>=score(before)){
    for(auto &r:routes[n])mark(r,-1);
    routes[n]=before;
    for(auto &r:routes[n])mark(r,1);
   }else improved++;
   pads[n]=ps;
  }
  cerr<<"strict improved "<<improved<<endl;
  dump(file);
 }
}
int main(int argc''')
rep('if(!todo.size())break;', '''if(!todo.size()){
   dump(string(argv[1])+".base");
   improve(order,argv[1]);
   break;
  }''')
rep('sort(a.begin(),a.end(),[](Pad p,Pad q)', 'if(!strict)sort(a.begin(),a.end(),[](Pad p,Pad q)')
Path('route.cpp').write_text(s)
