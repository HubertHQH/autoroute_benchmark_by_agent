s=open('cap.h').read().replace('if(a.ref.substr(0,3)=="U1."&&dx<.005&&dy<.005)','if((a.ref.substr(0,3)=="U1."&&dx<.005&&dy<.005)||(a.l==7&&a.w>=.28&&a.h>=.28&&dx<.06&&dy<.06))')
open('flex.h','w').write(s)
s=open('cap.cpp').read().replace('"cap.h"','"flex.h"').replace('vip[r]==n?260','vip[r]==n?520')
open('flex.cpp','w').write(s)
