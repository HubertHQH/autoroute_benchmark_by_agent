from pathlib import Path
from length import *
pairs=[(n,next(k for k in names if names[k]==s[:-2]+'_N')) for n,s in names.items() if s.endswith('_P') and s[:-2]+'_N' in names.values()]
def pairfun(s):
 a=s.index(' for(int i=45;')
 b=s.index('\n}',a)
 return s[:a]+'\n'.join(' setpair(%d,%d);'%t for t in pairs)+s[b:]
s=pairfun(Path('tune.cpp').read_text()).replace('1.565,.275,1.29','1.545,.275,1.27')
s=s.replace('for(int n:order)if(n<mate[n]', '''for(int n:order)if(n<mate[n]''').replace('tune(d<0?a:b,x,abs(d));attract(x,false);','''tune(d<0?a:b,x,abs(d));
 double rem=elength(a)-elength(b);
 if(abs(rem)>12&&rem*d>0&&abs(d)-abs(rem)>2)tune(d<0?a:b,x,abs(rem));
 attract(x,false);''')
s=s[:s.index('int main(')] + Path('ref2.cpp').read_text().split('struct Rating{')[1].split('void powerClean')[0].join(['struct Rating{',''])+s[s.index('int main('):]
s=s.replace('currentN=n;','currentN=n;if(!mate[n])continue;').replace(' double before=0',' for(int r=0;r<4;r++)improve(r,275000);\n double before=0')
Path('match.cpp').write_text(s)
