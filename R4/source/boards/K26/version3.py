from pathlib import Path
p=Path("route.cpp").read_text().replace('"setup.h"','"setup3.h"').replace('int main(int argc','#include "bidir.h"\nint main(int argc').replace('run(atoi','solve(atoi').replace('run.log','run3.log').replace('"paths"','"pathsb"')
p=p.replace('d?2:8','d?5:22').replace('d?10:55','d?16:85').replace('dista[i]<=g','dista[i]<=g')
Path("v3.cpp").write_text(p)
p=Path("setup.h").read_text().replace('base.cpp','base3.cpp').replace('base.txt','base3.txt').replace('fixed.txt','fixed3.txt')
p=p.replace('int loc(Point p){','int loc(Point p){if(abs(p.y-108.95)<1e-5&&p.x>111.45&&p.x<113.04)p.x+=p.x<112?.09:-.09;')
Path("setup3.h").write_text(p)
p=Path("base.cpp").read_text().replace('base.txt','base3.txt')
p=p.replace('1.35:4.', '(pads[i].p.x>170&&pads[i].p.x<198?1.55:1.35):4.').replace('double w=.2;', 'double w=q.x>170&&q.x<198?.13:.20;')
p=p.replace('Point q=a.p+t;', '''Point q=a.p+t;
 if(a.p.x>170&&a.p.x<198&&a.p.y<104&&a.p.y>76){
 bool used=false;
 for(auto &o:cells[int(q.x)][int(q.y)])if(o.n==n&&o.kind==1&&(o.p-a.p).len()<1.48&&seg(a.p,o.p,n,a.l,.14)){
 seg(a.p,o.p,n,a.l,.14,true);done[root(i)]=true;used=true;break;}
 if(used)break;
 }''')
p=p.replace('if(!(l&3))continue;', 'if(!(l&3))continue;if(d<0.51&&(a.intersect(b.p,0)||b.intersect(a.p,0))){pa[root(i)]=root(j);continue;}')
Path("base3.cpp").write_text(p)
