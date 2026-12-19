from pathlib import Path
p=Path('first.cpp').read_text().replace('first.txt','base.txt')
p=p.replace('bool plane(int n){return n==9||n==77||n==143;}','''bool done[5000]={};
const int rails[]={9,143,77,147,144,306,307,103};
bool plane(int n){for(int m:rails)if(m==n)return true;return false;}
bool power(int n){return plane(n)||n==1||n==3||n==8||n==50||n==52||n==104||(n>=176&&n<=179)||(n>=184&&n<=186)||(n>=299&&n<=304)||n==360||n==381||n==604||n==626||n==864;}
bool goodplane(Point p,int n){
 if(n==9&&(p-Point{254.675,84.626}).len()<.48)return false;
 if(n==77&&(p-Point{180.536,84.161}).len()<.52)return false;
 return true;
}''').replace(' bool done[5000]={};','').replace('for(int n:{9,143,77})','for(int n:rails)')
p=p.replace('double w=plane(a.n)?.19:.12;', 'double w=power(a.n)?(d>1.4?.25:.19):.12;').replace('plane(n)?1.14:6.', 'plane(n)?1.35:4.')
p=p.replace('if(!ok(q,.225,n,4095,true))','if(!goodplane(q,n)||!ok(q,.225,n,4095,true))')
p=p.replace('double w=.18;', 'double w=.2;')
p=p.replace('for(Point t:delta){','''if(n==9&&a.a>1.4&&a.b>1.4){
 int cntthermal=0;
 for(double x:{-.6,.6})for(double y:{-.6,.6}){
 Point q=a.p+Point{x,y};bool clear=true;
 for(auto &o:cells[int(q.x)][int(q.y)])if((o.n!=9||o.kind==1)&&o.intersect(q,.225+o.gap))clear=false;
 if(clear){putvia(q,n);cntthermal++;}
 }
 if(cntthermal){done[root(i)]=true;continue;}
 }
 for(Point t:delta){''')
p=p.replace('cerr<<"fans "', 'cerr<<"fans "')
Path('base.cpp').write_text(p)
p=Path('grid.cpp').read_text().replace('first.cpp','base.cpp').replace('first.txt','base.txt')
p=p[:p.index('bool route(')]+'void setup(){\n'+p[p.index(' initial();'):p.index(' vector<tuple<double,int,int>> todo;')].replace('next.txt','fixed.txt')+'}\n'
Path('setup.h').write_text(p)
p=Path('initial_board.py').read_text()
p=p[:p.index('def planes():')]+'''def poly(n,name,l,points):
 s=zone(n,name,l,0,0,0,0)
 return s[:s.index('(pts')]+'(pts '+ ' '.join(f'(xy {x} {y})' for x,y in points)+')))\\n'
def planes():
 return (''.join(zone(9,'GND',l,107.3,46.3,259.58,135.7) for l in (1,10))
 +poly(77,'VDDQ',3,[(114,46.3),(250,46.3),(250,88),(183,88),(179,96.8),(168,96.8),(168,88),(114,88)])
 +poly(306,'1V2_SYS',3,[(143,88.5),(167.5,88.5),(167.5,97.3),(179.5,97.3),(183.5,88.5),(220,88.5),(220,108),(170,108),(170,128),(143,128)])
 +zone(143,'3V3_SYS',4,108,69,258,134)
 +zone(147,'1V0_SYS',8,143.5,75,199,104)
 +poly(307,'5V0_SYS',8,[(116,77),(143,77),(143,104.5),(222,104.5),(222,124),(116,124)])
 +zone(144,'1V8_SYS',6,127,75,198,102)
 +poly(103,'VIN',6,[(108,95),(126,95),(126,106),(231,106),(231,134),(108,134)]))
'''+p[p.index('def make('):]
Path('board.py').write_text(p)
