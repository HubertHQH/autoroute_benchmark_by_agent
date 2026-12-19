from pathlib import Path
s=Path("r2.cpp").read_text()
s=s[:s.index('ofstream out')]
s=s.replace('const int W=960,H=530,S=W*H,N=4*S;', '''#include <random>
#include <iomanip>
#include <numeric>
#include <map>
#ifndef DIV
#define DIV 6
#endif
const double G=.8/DIV;
const int W=122*DIV,H=69*DIV,S=W*H,N=4*S;
const double X0=138.48-57*DIV*G,Y0=87.8-35*DIV*G;
int xy(double x,double y){return int(round((x-X0)/G))+W*int(round((y-Y0)/G));}
''')
s=s.replace('94.08+x(i)*.1','X0+x(i)*G').replace('61.4+y(i)*.1','Y0+y(i)*G').replace('int(round((b.x-94.08)*10))+W*int(round((b.y-61.4)*10))','xy(b.x,b.y)')
s=s[:s.index('   int u=int(round')] + '''   int best=-9999;
   for(int u=-12;u<=12;u++)for(int v=-12;v<=12;v++){
    int p=xy(b.x,b.y)+u+W*v;
    double xx=abs(X(p)-b.x),yy=(Y(p)-b.y)*(b.name.back()=='1'?-1:1);
    double m=hypot(xx,yy-.0325);
    double gap=hypot(max(0.,xx-b.w/2+b.r),max(0.,yy-b.h/2+b.r))-b.r;
    int q=int(1000*(min(.81,m)-gap*1.5));
    if(m>.746&&gap<.015&&yy>0&&q>best){best=q;b.i=p;}
   }
   if(best<0)cerr<<"rp bad "<<b.name<<endl;
''' +s[s.index('  }\n  if(b.name.substr(0,3)'):]
s=s.replace('b.i+=b.x<165?-9:9','b.i=xy(b.x+(b.x<165?-.97:.97),b.y)').replace('b.i+=b.y<67?-9*W:9*W','b.i=xy(b.x,b.y+(b.y<67?-.97:.97))')
s=s.replace('b.h*5+12','(b.h/2+1.3)/G').replace('b.w*5+12','(b.w/2+1.3)/G').replace('-b.h*5-12','-(b.h/2+1.3)/G').replace('-b.w*5-12','-(b.w/2+1.3)/G')
s=s.replace('d<max(.35,b.c+.209499)','d<max(.350001,b.c+.209501)').replace('d<.30','d<.29')
s=s.replace('if(d<b.c+.0635+(.009/(1+b.r*3)))','''double safe=hypot(b.r+b.c+.063501,G*.70711)-b.r;
   if(b.r==.2 && b.w==.4 && b.h==.4 && b.name.substr(0,3)=="U1.")safe=.199999;
   if(d<safe)''')
s=s.replace('x(i)<8||x(i)>932||y(i)<8||y(i)>500','X(i)<94.67||X(i)>187.51||Y(i)<61.99||Y(i)>111.65').replace('x(i)<10||x(i)>930||y(i)<10||y(i)>498','X(i)<94.82||X(i)>187.36||Y(i)<62.14||Y(i)>111.50')
s=s.replace('int u,v;double d;', 'int u,v;double d;vector<int> path,footprint; bool bad=true;int n=0;')
s=s.replace('q{','q{')
s=s.replace('for(auto &e:edges)if(e.v>=0){','for(auto &e:edges)e.n=a[e.u].n;\n for(auto &e:edges)if(e.v>=0){')
Path("grid.h").write_text(s)
