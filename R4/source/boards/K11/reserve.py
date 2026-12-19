from pathlib import Path
s=Path('v2.cpp').read_text().replace('if(p.z==2&&plane', '''if(p.n&&p.n!=32&&(p.ref.substr(0,4)=="U15."||p.ref.substr(0,4)=="U17.")){
   bool m=p.ref[2]=='5';
   double d=m?2.:.75;
   double dx=p.w>p.h?copysign(d,p.a-(m?145:108.65)):0;
   double dy=p.w<p.h?copysign(d,p.b-(m?152.4:141.9)):0;
   add(p.a+dx/2,p.b+dy/2,0,p.n,abs(dx)/2,abs(dy)/2,R,.1524,0,false);
  }
  if(p.z==2&&plane''').replace('n==17||n==137||n==139||n==148||n==146','n==31').replace('n==32?5.:3.','n==32?4.:3.').replace('210000','340000')
Path('route.cpp').write_text(s)
