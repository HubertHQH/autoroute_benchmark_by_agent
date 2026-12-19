from pathlib import Path
p=Path('r.cpp')
s=p.read_text().replace('d<b.c+.209499','d<max(.35,b.c+.209499)').replace('r<16','r<18').replace('r<30','r<32')
s=s.replace('  a.push_back(b);','''  if(b.name.substr(0,2)=="RP"){
   int u=int(round((b.x+.59-94.08)*10)),v=int(round((b.y+(b.name.back()=='1'?-.47:.47)-61.4)*10));b.i=u+W*v;
  }
  if(b.name.substr(0,3)=="D9.")b.i+=b.x<165?-9:9;
  if(b.name.substr(0,4)=="D51."||b.name.substr(0,4)=="D52.")b.i+=b.y<67?-9*W:9*W;
  a.push_back(b);''')
s=s.replace('int i=b.i+j*W+k','int i=int(round((b.x-94.08)*10))+W*int(round((b.y-61.4)*10))+j*W+k')
s=s.replace('  if(x(i)<8','''  auto mask=[&](double a,double b,double w,double h){
   double u=max(0.,abs(X(i)-a)-w),v=max(0.,abs(Y(i)-b)-h);
   if(u*u+v*v<.675*.675)blk[i+3*S]=-1;
   if(u*u+v*v<.82*.82)vb[i]=-1;
  };
  mask(152.281,97.361,0,1);mask(149.472,78.311,0,1);mask(109.809,80.532,0,1);
  mask(164.854,73.9,2,0);mask(160.155,67.1,0,2);mask(155.68,67.1,0,2);
  if(x(i)<8''')
p.write_text(s)
