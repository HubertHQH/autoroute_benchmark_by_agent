from pathlib import Path
s=Path('router1.cpp').read_text()
s=s.replace('int power(int n){return','int power(int n){if(n==12)return 2;return').replace('[]={.4,.6}', '[]={.4,.6,.6}').replace('block[2]', 'block[3]').replace('s<2;s++','s<3;s++').replace('t<2;t++','t<3;t++')
s=s.replace('+.316','+((s==2||p.n==12)?.525:.329)').replace('d<.312+', 'd<((s==2||t==2)?.65:.34)+').replace('l=-8;l<=8','l=-10;l<=10').replace('k=-8;k<=8','k=-10;k<=10')
s=s.replace('int bend=470;', '''int bend=680,seed,off[2*N],axis[2*N];
int front(int n){return n==5||n==9||n==45||n==47||n==30||n==26||n==21||n==17;}
int attach(int i,int d){
 if(!axis[i])return off[i];
 int r=abs(axis[i]-1-d)%4;
 return r==2?0: r==0?bend:bend*2;
}
''')
s=s.replace('cost[i]=0;', 'cost[i]=off[i];').replace('q.push({i,0,heu(i)});','q.push({i,cost[i],cost[i]+heu(i)});')
s=s.replace('for(int i:e.path){','''for(int k=0;k<(int)e.path.size();k++){
 int i=e.path[k];
 if(k!=0&&k+1<e.path.size()&&e.path[k+1]-i==i-e.path[k-1]&&off[i]==0){
 for(int d=0;d<8;d++)if(dir[d]==i-e.path[k-1])axis[i]=d+1;
 }
 off[i]=0;''')
s=s.replace('(i<N?5:0)+r*bend;', '''((i<N)!=front(n)?(n==5||n==9?16:4):0)+r*r*bend;
 if(turn[i]<0&&axis[i])v+=attach(i,d);
 if(goal[j]==run)v+=attach(j,d);''')
s=s.replace('int main(){','int main(int argc,char**argv){\n if(argc>1)seed=atoi(argv[1]);if(argc>2)bend=atoi(argv[2]);')
s=s.replace('for(auto&p:P){groups.push_back((int)groups.size());points.push_back({p.i,p.i+N});}', '''mt19937 rng(seed);
 vector<pair<double,int>>order;
 for(int k=0;k<L.size();k++){
 auto&e=L[k];double z=e.l;
 if(e.n==5||e.n==9)z*=.065;
 else if(e.n==40||e.n==1)z*=.34;
 else if(e.n==12)z*=.55;
 if(seed)z*=.4+(rng()%1500)/1000.;
 order.emplace_back(z,k);
 }
 sort(order.begin(),order.end());auto old=L;L.clear();for(auto [z,k]:order)L.push_back(old[k]);
 for(auto&p:P){
 groups.push_back((int)groups.size());points.emplace_back();
 for(int u=-4;u<=4;u++)for(int v=-4;v<=4;v++){
 int j=p.i+u+v*W;
 double r=hypot(u,v);
 if(r<=min(3.,p.d*.4/grid)&&abs(x(j)-p.a)+widths[power(p.n)]/2<=p.w/2-.05&&abs(y(j)-p.b)+widths[power(p.n)]/2<=p.h/2-.05)
 for(int i:{j,j+N}){points.back().push_back(i);off[i]=int(121*r);}
 }
 }''')
Path('router.cpp').write_text(s)
