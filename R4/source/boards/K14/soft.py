from pathlib import Path
s=Path('tools.h').read_text().replace('bool found=false;','''bool found=false;
 if(a<0){group[n].push_back(tasks.size());tasks.push_back(Task{n,a,b,0.});extraId=min(extraId,b);}''')
Path('iot.h').write_text(s)
s=Path('planes.h').read_text().replace('int extraId=0;','bool soft=false;')
s=s.replace('if(!free(i)||(c.t==it&&c.g<=g))return;', '''if(soft){
 if((blk[i]&&blk[i]!=n)||fixedpin[i])return;
 if(cell[i].cnt)g+=140;
 }else if(!free(i))return;
 if(c.t==it&&c.g<=g)return;''')
s=s.replace(' for(auto [size,id]:order){',' for(auto [size,id]:order){').replace('if(c.par<0&&l==layer)continue;', 'if(!soft&&c.par<0&&l==layer)continue;')
s=s.replace('!cell[j+V].cnt&&vban', '(!cell[j+V].cnt||(soft&&!fixedpin[j+V]))&&vban')
s=s.replace('g+570,i','g+570+(cell[j+V].cnt?1500:0),i')
s=s.replace('paintnet(n,-1);','''paintnet(n,-1);
 if(soft){
 memset(fixedpin,0,sizeof(fixedpin));
 for(auto&t:tasks)if(plane(t.n)&&t.n!=n)for(int j:t.occ)fixedpin[j]=1;
 }''')
Path('soft.h').write_text(s)
s=Path('n6.cpp').read_text().replace('#include "tools.h"\n#include "planes.h"','''int extraId=0;
#include "iot.h"
#include "soft.h"''')
s=s.replace('int step=0','char fixedpin[5*N];int step=0')
s=s.replace('if(!t.redo||t.a<0)continue;', 'if(!t.redo||t.a<0||plane(t.n))continue;')
s=s.replace('P[t.a].ref<<" "<<P[t.b].ref','(t.a<0?to_string(t.a):P[t.a].ref)<<" "<<(t.b<0?to_string(t.b):P[t.b].ref)')
s=s.replace('if(atoi(argv[2])==-1)joinplanes();','''if(atoi(argv[2])==-2){
 soft=true;bridge(191,1);bridge(2,2);output(label+"raw.txt");
 check(false);negotiate(150);
 }
 else if(atoi(argv[2])==-1)joinplanes();''')
s=s.replace('if(n==63&&L(i)==0&&X(i)>=idx(70,12.007)%W&&X(i)<=idx(73,12.007)%W)g+=440;', '')
s=s.replace('290,70+step*2','320,85+step*3')
Path('soft.cpp').write_text(s)
