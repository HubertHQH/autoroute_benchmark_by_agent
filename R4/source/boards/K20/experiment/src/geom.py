s=open('p2.cpp').read()
s=s[:s.index('struct Node')].replace('short block','unsigned char vip[S];short block').replace('if(a<max(cl','if(a<.15&&mask!=3)vip[p]=max<int>(vip[p],circ?(a+r<.05?1:3):2);\n if(a<max(cl')
s=s.replace('double g=.081;', 'double g=.081;').replace('int d[N],from[N];','')
open('geo.h','w').write(s)
s=open('p2.cpp').read()
s=s[s.index(' ifstream in("pad")'):s.index(' for(int i=0;i<A.size();i++)')]
open('pads.h','w').write(s.replace('obstacle(x,y,w,h,c,m','if(!m)continue;obstacle(x,y,w,h,c,m'))
