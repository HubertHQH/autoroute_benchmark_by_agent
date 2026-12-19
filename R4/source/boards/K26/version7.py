from pathlib import Path
def read(x):return Path(x).read_text()
def write(x,y):Path(x).write_text(y)
p=read('setup6.h').replace('bv[N];','bv[N],vip[N];')
p=p.replace('mark(via[i],o.kind==2?o.n:-1);','''bool center=o.kind==0&&o.n>0&&o.l==1&&abs(o.r-.25)<.001&&p.x>170&&p.x<197&&p.y>76&&p.y<104&&(o.p-p).len()<.002;
 if(center)vip[i]=1;
 mark(via[i],o.kind==2||center?o.n:-1);''').replace('mark(bv[i],o.kind==2?','mark(bv[i],o.kind==2||center?')
write('setup7.h',p)
p=read('bi6.h').replace('int vg2=g+450','int vg2=g+vip[at]*790+450').replace('int vcost=g+300','int vcost=g+vip[at]*810+300').replace('g+=(thin(i,u)?450:300)','g+=vip[i%N]*800+(thin(i,u)?450:300)')
write('bi7.h',p)
p=read('v6.cpp').replace('setup6.h','setup7.h').replace('bi6.h','bi7.h').replace('"pathse"','"pathsf"')
write('v7.cpp',p)
p=read('chain8.cpp').replace('v6.cpp','v7.cpp').replace('chain8.log','chain10.log')
write('chain10.cpp',p)
p=read('refine8.cpp').replace('chain8.cpp','chain10.cpp').replace('refine8.log','refine10.log')
p=p.replace('if(iter%10==0)save','if(iter%10==0)save')
write('refine10.cpp',p)
