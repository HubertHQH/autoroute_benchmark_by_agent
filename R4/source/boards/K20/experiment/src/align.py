s=open('tune2.cpp').read().split('int objective')[0]
s+=open('deep.cpp').read().split('#include "flocal.h"')[1].split('int main')[0]
s=s.replace('1.2:(d==1','(abs(q/S-u/S)*.24):(d==1')
s=s.replace('if(!first&&--steps<0)return false;', 'if(!first&&(--steps<0||fixid(i)||partner[T[i].n]))return false;')
open('align.h','w').write(s)
