from pathlib import Path
def read(f):return Path(f).read_text()
def write(f,p):Path(f).write_text(p)
p=read('setup4.h').replace('block[N*L],via[N];','block[N*L],via[N],bv[N];')
p=p.replace('if(o.intersect(p,.225+o.gap))mark(via[i],o.kind==2?o.n:-1);','''if(o.intersect(p,.225+o.gap)){
 mark(via[i],o.kind==2?o.n:-1);
 if(o.l&13)mark(bv[i],o.kind==2?o.n:-1);
 }''')
write('setup6.h',p)
p=read('v5.cpp').replace('setup4.h','setup6.h').replace('bi5.h','bi6.h').replace('"pathsd"','"pathse"')
p=p.replace('void writepath','''bool canblind(int k){Point p=pos(k);return p.x>=170&&p.x<=197&&p.y>=76&&p.y<=104;}
bool thin(int i,int j){return ((i/N==2&&j/N==0)||(i/N==0&&j/N==2))&&canblind(i);}
void writepath''').replace('else out<<n<<" "<<l','else out<<n<<" "<<(l==0&&thin(p[j],p[k])?-2:l)')
p=p.replace('cost[N*L],vc[N];','cost[N*L],vc[N],bc[N];')
p=p.replace('for(int d:tv)vc[i%N+d].occ+=delta;','for(int d:tv)vc[i%N+d].occ+=delta;if(i/N==0||i/N==2)for(int d:tv)bc[i%N+d].occ+=delta;')
p=p.replace('for(int j=0;j<L;j++)for(int d:tv)cost','for(int j=0;j<L;j++)if(!thin(i,u)||j==0||j==2)for(int d:tv)cost')
p=p.replace('for(int d:vv)vc[k+d].occ+=delta;','for(int d:vv){vc[k+d].occ+=delta;bc[k+d].occ+=delta;}')
p=p.replace('&&vc[i%N].occ){','&&(thin(i,u)?bc:vc)[i%N].occ){').replace('vc[i%N+d].hist+=','(thin(i,u)?bc:vc)[i%N+d].hist+=')
write('v6.cpp',p)
p=read('bi5.h')
p=p.replace('if(!vg[at]&&(!via[at]', '''if(!vg[at]&&forbid[at]!=epoch&&(i/N==0||i/N==2)&&canblind(at)&&(!bv[at]||bv[at]==n)&&(pen||bc[at].occ==0)){
 int vg2=g+450+(history?bc[at].hist:0)+(bc[at].occ?pen*4:0);
 push(side,i,at+(2-i/N)*N,vg2);
 }
 if(!vg[at]&&(!via[at]''')
p=p.replace('g+=300+vc[i%N].hist+(vc[i%N].occ?pen*4:0);','auto c2=(thin(i,u)?bc:vc)[i%N];g+=(thin(i,u)?450:300)+c2.hist+(c2.occ?pen*4:0);')
write('bi6.h',p)
p=read('chain7.cpp').replace('v5.cpp','v6.cpp').replace('if(!l){','if(l<=0){').replace('chain7.log','chain8.log')
write('chain8.cpp',p)
p=read('refine.cpp').replace('chain.cpp','chain8.cpp').replace('refine.log','refine8.log')
p=p.replace('vc[i%N].occ','(thin(i,u)?bc:vc)[i%N].occ')
p=p.replace('int pen=min(590,130+iter*5);','int pen=min(420,105+iter*4);')
write('refine8.cpp',p)
