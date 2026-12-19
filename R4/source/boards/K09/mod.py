from pathlib import Path
p=Path('route.cpp');s=Path('r1.cpp').read_text().replace('h*11/10','h*15/10').replace('cap=300000','cap=500000')
s=s.replace('if(n==48','if(n==48').replace('vector<int> tree=points(A.back());','''if(n>=41&&n<=45)swap(A.back(),A[2]);
 if(n==36||n==40||n==29||n==33)swap(A.back(),A.front());
 vector<int> tree=points(A.back());''')
s=s.replace('auto dest=points(A[j]);','''auto dest=points(A[j]);
  if(A[j].x<63||A[j].x>177){
    dest.clear();
    for(auto t:T)if(t.n==n&&t.l==4&&abs(t.a-A[j].x)<1&&abs(t.b-A[j].y)<1)
      for(int k=1;k<L;k++)dest.push_back(id(t.a,t.b,k));
  }''')
s=s.replace('auto s=solve(n,tree,dest);','auto s=solve(n,tree,dest);if(s.empty())s=solve(n,dest,tree,170000);')
s=s.replace('tw=.25;init();','''tw=.16;init();
 for(int n:{28,30,31,32,35,37,38,39}){
  auto &A=pads[n];auto s=solve(n,points(A[3]),points(A[5]));vector<int> t;commit(n,s,t);A.erase(A.begin()+3);
 }
 tw=.25;init();''')
s=s.replace('for(auto t:T)printf','''for(auto p:pads[1])if(!p.d&&p.w<2&&p.ref.find("U1.")!=0&&p.ref!="U2.0"&&p.ref!="U3.0"){
   int u=points(p)[0]; vector<int> ends;
   for(int i=-20;i<=20;i++)for(int j=-20;j<=20;j++){
    int a=u+i+W*j;if(X(a)<20||X(a)>1180)continue;
    if(!via[a%S]||via[a%S]==1)ends.push_back(a);
   }
   auto s=solve(1,{u},ends,1000);
   if(s.empty()){cerr<<"no via "<<p.ref<<endl;continue;}
   vector<int> tree;commit(1,s,tree);
   int a=s[0];add({1,4,.6858,x(a),y(a),x(a),y(a)});
 }
 for(auto t:T)printf''')
p.write_text(s)
