s=open('fast.h').read().replace('if(!c)return 0;','if(!c)return occ[u].hist;')
s=s.replace('if(c>=500)return 25000;', 'if(c>=500)return 25000;')
open('cost.h','w').write(s)
s=open('flocal.h').read().replace('fast.h','cost.h')
s+=open('earth.cpp').read().split('#include "local.cpp"')[1].split('int which')[0]
open('costlocal.h','w').write(s)
