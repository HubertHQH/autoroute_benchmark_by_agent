from pathlib import Path
s=Path('re_opt.h').read_text().replace('int value(','''int angular(int d,int q){
 if(!d||!q||d==q)return 0;
 auto dy=[](int d){return d>2?1:d<-2?-1:0;};
 int i=dy(d),j=dy(q);
 int k=i*j+(d-i*W)*(q-j*W);
 if(k<0)return bend*4;
 if(k==0)return 2*bend+6;
 return bend;
}
int value(''').replace('len+(last&&dir!=last?bend:0)','len+angular(last,dir)')
Path('smartcost.h').write_text(s)
s=Path('rays.h').read_text().replace('re_opt.h','smartcost.h').replace('c+(last?bend:0)','c+angular(last,d)').replace('z.c+bend<=k','z.c+bend*2<=k')
Path('smart.h').write_text(s)
s=Path('rays.cpp').read_text().replace('rays.h','smart.h')
Path('smart.cpp').write_text(s)
