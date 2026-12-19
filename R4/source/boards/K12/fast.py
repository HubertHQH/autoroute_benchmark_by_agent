from pathlib import Path
s=Path('solver.cpp').read_text()
s=s.replace('int layercost', '''struct Buckets {
 static const int SZ=65536;
 vector<Node> bins[SZ];int lo=SZ,hi=-1;
 void clear(){
  for(int i=lo;i<=hi;i++)bins[i].clear();
  lo=SZ;hi=-1;
 }
 bool empty(){
  while(lo<=hi&&bins[lo].empty())lo++;
  return lo>hi;
 }
 void push(Node n){
  int k=min(n.f>>2,SZ-1);
  bins[k].push_back(n);lo=min(lo,k);hi=max(hi,k);
 }
 Node top(){return bins[lo].back();}
 void pop(){bins[lo].pop_back();}
} q;
int layercost''').replace('priority_queue<Node> q;','q.clear();')
s=s.replace('int histBase=8','int histBase=18').replace('pressure=13+min(115,iteration*3)','pressure=28+min(220,iteration*6)').replace('weight=iteration<2?117:109;','weight=iteration<5?131:119;')
s=s.replace('if(rev&&!plane)','if(rev&&u.name.substr(0,3)!="U1."&&!plane)').replace('int maxexpand=340000','int maxexpand=145000')
s=s.replace('if(!e.bad&&iteration>0&&iteration!=2&&iteration!=6)','if(!e.bad&&iteration>0&&iteration!=4)')
s=s.replace('if(i!=e.u||j!=e.v){cerr<<"mismatch"<<endl;exit(1);}', '''if(i!=e.u||j!=e.v){cerr<<"mismatch "<<i<<" "<<j<<" vs "<<e.u<<" "<<e.v<<endl;exit(1);}''')
s=s.replace('int best=100000000;','''if(argc>6)histBase=atoi(argv[6]);
 int best=100000000;''')
Path('fast.cpp').write_text(s)
