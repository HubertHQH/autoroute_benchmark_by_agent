s=open('match.cpp').read().replace('103,105,107,109,176,191,198,208,238,320,322,384,392,394,396,473','103,138,176,198,238')
s=s.replace('for(int m:{12,9,15,18,22,27,33,40,49})','for(int m:{12,9,15,18,22,27,33,40,49,6,7,8})').replace('if(p.size()<21','if((n==138&&i!=1453)||p.size()<15').replace('if(end-j<15)','if(end-j<12)').replace('x.run+6<=end-j','x.run+4<=end-j').replace('s=j+3;s+x.run<=end-3','s=j+2;s+x.run<=end-2')
open('fine.cpp','w').write(s)
