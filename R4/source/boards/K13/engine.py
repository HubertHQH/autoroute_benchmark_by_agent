from pathlib import Path
p=Path('base.h')
s=Path('base006.h').read_text().replace('if(x<40.4','''if(y<53.55&&x>56.7&&x<120.3)vobs[i]=-1;
  if(y<51.6&&x>56.7&&x<120.3)for(int k=0;k<K;k++)obs[k][i]=obs[k][i+S]=-1;
  if(x<40.4''')
s=s.replace('constexpr int K=6','constexpr int K=8').replace('.203,.25};','.203,.25,.4,.6};').replace('if(d>c+.13)','if(d>c+.31)').replace('if(p.n)nets','''if(p.n==1||p.n==164||p.n==165||p.n==166||p.n==175||p.n==176||p.n==228)p.tw=.6;
  if(p.n==3||p.n==204||p.n==208||p.n==220)p.tw=.4;
  if(p.n)nets''')
s=s.replace('bool search(Edge','int gd[T];\nbool search(Edge').replace('while(!q.empty()&&seen.size()<limit){','''int goal=-1,best=100000000;
 while(!q.empty()&&seen.size()<limit){''')
i=s.index('  if(plane?');j=s.index('  int last=',i)
s=s[:i]+'''  if(g>=best)break;
  int merit=ground[i]==n?g+gd[i]/3:(vobs[v]==0?g+viaCost:100000000);
  if(merit<best){best=merit;goal=i;}
'''+s[j:]
s=s.replace(' return false;\n}\nofstream',''' if(goal!=-1){
  path.clear();int ad=0;
  if(ground[goal]!=n){path.push_back(goal%S+2*S);for(int j=goal%S;j<T;j+=S)gd[j]=0;}
  else ad=gd[goal];
  for(int i=goal;i>=0;i=prevv[i]){
   if(ground[i]!=n)gd[i]=ad;
   path.push_back(i);ad+=14;
  }
  return true;
 }
 return false;
}
ofstream''')
s=s.replace('if(!a.pl)continue;if(a.pl)ground[i]=n;', 'if(!a.pl)continue;if(gd[i]<500)ground[i]=n;')
# MST route +12V between converter nodes near actual supply, not remote enable resistors
s=s.replace('for(int a:ids)for(int b:ids)if(a<b)cand.push_back({a,b,dist(P[a].i,P[b].i)+((P[a].l&P[b].l)?0:2)});','''for(int a:ids)for(int b:ids)if(a<b){
   double len=dist(P[a].i,P[b].i)+((P[a].l&P[b].l)?0:2);
   if(e.first==1&&len>25){
    auto test=[&](string f,string g){return (P[a].ref==f&&P[b].ref==g)||(P[b].ref==f&&P[a].ref==g);};
    if(test("U4","U9")||test("Q1","J1"))len-=20;
   }
   cand.push_back({a,b,len});
  }''')
p.write_text(s)
s=Path('negotiate006.cpp').read_text()
s=s.replace('x=-17;x<=17','x=-20;x<=20').replace('y=-17;y<=17','y=-20;y<=20')
s=s.replace('int hfactor=135;', '''int hfactor=135;
int favor=-1,bias=0;
bool paired=false;
unsigned char nearP[T],nearV[S];
int ps[T],pvs[S];
bool isdiff(int n){return n>=4&&n<=35||n>=86&&n<=93||n>=125&&n<=141&&n!=135||n>=146&&n<=149||n>=152&&n<=155||n>=158&&n<=159||n>=189&&n<=194;}
bool power(int n){return n==1||n==3||n>=164&&n<=166||n==175||n==176||n==228||n==204||n==208||n==220;}
''')
s=s.replace('if(z==3)ng+=2;', '''if(z==3&&favor!=3)ng+=2;
   if(favor>=0&&z!=favor)ng+=bias;
   if(paired)ng+=nearP[j]?nearP[j]-1:23;
   if(!hard)ng+=ps[j];''')
s=s.replace('int ng=g+via+(hard?0:vhist[v]', 'int ng=g+via+((paired&&!nearV[v])?620:0)+(hard?0:pvs[v]+vhist[v]')
s=s.replace('  int k=wk(e.a);if(!search(e,k,16000)){k=0;if(!search(e,k,60000))continue;}', '''  auto &p=P[e.a];int share=p.ref=="J1"?110:(p.n==2?545:330);
  if(p.ref=="U5"&&p.p=="25")share=0;
  int k=wk(e.a);if(!search(e,k,30000,share)){k=1;if(!search(e,k,60000,share))continue;}''')
s=s.replace(' ifstream bf(file+".bin",ios::binary);',' ifstream bf(file+".bin",ios::binary);assert(bf);')
s=s.replace('void initial(){','''void priorities(Edge&e,int sign){
 if(!isdiff(e.n)&&!power(e.n))return;
 int d=sign*(isdiff(e.n)?230:140);
 for(int i:e.r){
  for(int j:stencil[e.k][1].offsets[8])ps[i+j]+=d;
  for(int j:stencil[e.k][K].offsets[8])pvs[i%S+j]+=d;
 }
}
void initial(){''')
s=s.replace('if(victims.size()>14)','if(victims.size()>14)').replace('stamp<0>(u,-1);u.r.clear();','priorities(u,-1);stamp<0>(u,-1);u.r.clear();')
s=s.replace('if(ok){e.r=path;stamp<0>(e,1);}', 'if(ok){e.r=path;stamp<0>(e,1);priorities(e,1);}')
s=s.replace('int main(int argc','int oldmain(int argc').replace('retry(argc>1?atoi(argv[1]):0);','retry(argc>1?atoi(argv[1]):0);return 0;')
Path('engine.h').write_text(s)
