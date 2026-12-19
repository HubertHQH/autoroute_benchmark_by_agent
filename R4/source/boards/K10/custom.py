from pathlib import Path
s=Path('v3.cpp').read_text()
def rep(a,b):
 global s
 assert a in s,a
 s=s.replace(a,b)
rep('vector<int> st,sv,vv;', '''vector<int> st,sv,vv;
vector<int> initial[260];
bool done[260];
int powerCost=170;
void custom(){
 ifstream f("locked.txt");
 int n;double x,y,X2,Y2,w;string l;
 while(f>>n>>x>>y>>X2>>Y2>>w>>l){
  int z=l=="F.Cu"?0:l=="B.Cu"?1:-1;
  if(n!=7&&n!=11)done[n]=1;
  double dx=X2-x,dy=Y2-y,len=dx*dx+dy*dy;
  for(int a=max(0,int((min(x,X2)-25-w-1)*10));a<=min(W-1,int((max(x,X2)-25+w+1)*10));a++)
  for(int b=max(0,int((min(y,Y2)-25-w-1)*10));b<=min(H-1,int((max(y,Y2)-25+w+1)*10));b++){
   int u=a+W*b;
   double rx=mmx(u)-x,ry=mmy(u)-y;
   double ratio=len?clamp((dx*rx+dy*ry)/len,0.,1.):0.;
   double r=hypot(rx-dx*ratio,ry-dy*ratio);
   if(r<w*.5+.249)for(int k=0;k<L;k++)if(k==z||z<0)mergeObs(fixedT[u+k*S],n);
   if(r<w*.5+.401)mergeObs(fixedV[u],z<0?-1:n);
   if(!done[n]&&r<.02)initial[n].push_back(u+z*S);
  }
 }
}''')
rep('load();init();','load();init();custom();')
rep('if(pads[n].size()>1)','if(!done[n]&&pads[n].size()>1)')
rep('if(n<=2){\n  for(auto &p:a)', '''if(initial[n].size()){
  t=initial[n];
  vector<Pad> b;
  for(auto &p:a){
   bool hit=false;
   for(int u:initial[n])if(Z(u)==p.z&&abs(mmx(u)-p.x)<p.a+.06&&abs(mmy(u)-p.y)<p.b+.06){hit=true;break;}
   if(hit)pin(p,t);else b.push_back(p);
  }
  a=b;
 }else if(n<=2){
  for(auto &p:a)''')
rep('g+118+histV','g+powerCost+histV')
rep('if(argc>5)turn=atoi(argv[5]);','''if(argc>5)turn=atoi(argv[5]);
 if(argc>6)powerCost=atoi(argv[6]);
 if(argc>7)rng.seed(atoi(argv[7]));
 if(argc>8)rounds=atoi(argv[8]);''')
rep('i=6;i+1<argc','i=9;i+1<argc')
rep('3+round/12','3+round/10')
rep('ofstream f(filename);','ofstream f(filename);ifstream lck("locked.txt");f<<lck.rdbuf();')
rep('if(round)shuffle','if(round)shuffle')
rep('int best=1<<28','int best=1<<28')
rep('int round=0;', 'int round=0;')
Path('route.cpp').write_text(s)
