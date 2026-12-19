from pathlib import Path
s=Path('stage.cpp').read_text()
s=s[:s.index(' cin>>lambda')]
s=s.replace('void route(int n){','bool route(int n,int start){')
s=s.replace(' vector<int> tree=points(A.back());',''' if(start>=0&&start<A.size()&&A[start].x>63&&A[start].x<177)swap(A[start],A.back());
 vector<int> tree=points(A.back());''')
s=s.replace('if(s.empty())cerr<<"fail "<<n<<" "<<A[j].ref<<endl;', 'if(s.empty())return false;').replace('  A.erase(A.begin()+j);\n }','  A.erase(A.begin()+j);\n }\n return true;')
s=s.replace('int main(){','''
vector<tr> fixedT;
bool isFixed(tr t){
 for(auto f:fixedT)if(f.n==t.n&&f.l==t.l&&abs(f.w-t.w)<1e-6&&hypot(t.a-f.a,t.b-f.b)<1e-5&&hypot(t.c-f.c,t.d-f.d)<1e-5)return true;
 return false;
}
void prune(int n){
 vector<tr> keep;
 for(auto t:T){
  if(t.n==n&&t.l==4&&isFixed(t)){
   bool used=false;
   for(auto q:T)if(q.n==n&&q.l>0&&q.l!=4&&(hypot(q.a-t.a,q.b-t.b)<.1||hypot(q.c-t.a,q.d-t.b)<.1))used=true;
   if(!used)continue;
  }
  keep.push_back(t);
 }
 T.swap(keep);
}
double score(int n){
 double result=0;
 for(auto t:T)if(t.n==n){
  if(t.l==4)result+=11;
  else result+=hypot(t.c-t.a,t.d-t.b)*(t.l==2?1.12:1.0)+.44;
 }
 return result;
}
int main(){''')
s+='''
 cin>>len;
 while(len--){tr t;cin>>t.n>>t.l>>t.w>>t.a>>t.b>>t.c>>t.d;fixedT.push_back(t);}
 for(int n:{28,30,31,32,35,37,38,39})pads[n].erase(pads[n].begin()+3);
 int n,start;
 while(cin>>n>>start>>lambda>>viaCost>>rf_gap>>layerCost>>bend){
  double old=score(n);
  auto bak=T;
  T.clear();
  for(auto t:bak)if(t.n!=n)T.push_back(t);
  for(auto t:fixedT)if(t.n==n)T.push_back(t);
  init();
  bool good=route(n,start);
  prune(n);
  double ns=score(n);
  if(good&&ns<old-.01)cerr<<"improved "<<n<<" "<<old<<" -> "<<ns<<endl;
  else T.swap(bak);
 }
 for(auto t:T)printf("%d %d %.4f %.6f %.6f %.6f %.6f\\n",t.n,t.l,t.w,t.a,t.b,t.c,t.d);
}
'''
Path('improve.cpp').write_text(s)
Path('buildopt.cmd').write_text(Path('compile.cmd').read_text().replace('route.cpp','improve.cpp'))
