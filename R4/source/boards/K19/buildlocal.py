from pathlib import Path
s=Path("neg.cpp").read_text().split("int main(")[0]
s=s.replace("bool hard=false","bool hard=false,int ka=-1,int kb=-1").replace('bool plane=e.j<0;', '''bool plane=e.j<0;
 if(ka>=0)a=P{n,ka%W,ka%L/W,1<<(ka/L)};
 if(kb>=0)b=P{n,kb%W,kb%L/W,1<<(kb/L)};''')
s=s.replace('return res;', '''if(!rev||plane)reverse(res.begin(),res.end());
 return res;''')
s=s.replace('if(t.own)cost=min(cost,6);','if(t.own)cost=min(cost,5);')
s=s.replace('if(plane&&lo*4>=answer)break;','if(plane&&lo*4>=answer)break;')
s=s.replace('if(c.g!=g)continue;','if(c.g!=g)continue;')
s=s.replace('if(c.cnt){','if(c.cnt){')
s=s.replace('if(plane){if(gv','if(plane){if(gv')
s=s.replace('int count=0;', 'int count=0;')
s=s.replace('int measure(int step)','int measure(int step)').replace('if(cell[k].cnt){\n total++;','''if(cell[k].cnt){
 if(!step)printf(" %d net %d pad %d->%d conflict %.1f %.1f z%d\\n",i,e.net(),e.i,e.j,k%W*.1,k%L/W*.1,k/L);
 total++;''')
s=s.replace('if(e.path.empty())nfail++,e.bad=1;', '''if(e.path.empty()){nfail++;e.bad=1;if(!step)printf("empty %d net %d %d %d\\n",i,e.net(),e.i,e.j);}''')
Path('engine.h').write_text(s)

