from pathlib import Path
p=Path('coupled.cpp')
s=Path('coupled007.cpp').read_text().replace('mynet(e.n,-1,j);mynet(u.n,-1,m);','').replace('mynet(e.n,1,j);mynet(u.n,1,m);','')
s=s.replace('if(!bidir(p,k,125000,-1,1580,60))continue;', '''mynet(p.n,-1,rev?m:j);
   bool first=bidir(p,k,125000,-1,1580,60);mynet(p.n,1,rev?m:j);if(!first)continue;''')
s=s.replace('bool ok=bidir(q,k,175000,-1,1500,52);','mynet(q.n,-1,rev?j:m);bool ok=bidir(q,k,175000,-1,1500,52);mynet(q.n,1,rev?j:m);')
s=s.replace('if(power(e.n))return','if(e.n>=86&&e.n<=93)return 2.95;\n  if(power(e.n))return')
s=s.replace('if(!A.empty()){','if(!A.empty()){')
p.write_text(s)
p=Path('base.h');s=p.read_text().replace('if(x<40.4','if(y<54.25&&(abs(x-72.2)<.74||abs(x-75.8)<.74||abs(x-108.7)<.74))vobs[i]=-1;\n  if(x<40.4');p.write_text(s)
p=Path('engine.h');s=p.read_text().replace('isdiff(e.n)?230:140','isdiff(e.n)?950:240').replace('for(int j:stencil[e.k][1].offsets[8])ps','for(int j:stencil[e.k][0].offsets[8])ps');p.write_text(s)
