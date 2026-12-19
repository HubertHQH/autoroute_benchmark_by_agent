from pathlib import Path
s=Path("po2.cpp").read_text().replace('maxexpand=55000','maxexpand=350000').replace('weight=iteration==0?110:102;','weight=99;')
s=s.replace('change(e,-1);own(e,1);','''if(e.v<0||n==1||n==5)continue;
   change(e,-1);own(e,1);''').replace('auto p=search(e,iteration&1);','''auto p=search(e,false);
   auto r=search(e,true);
   if(price(r,n,false)<price(p,n,false))p=r;''')
s=s.replace('e.path=move(p);','''cerr<<n<<" "<<e.path.size()<<" -> "<<p.size()<<endl;e.path=move(p);''')
Path("opt.cpp").write_text(s)
