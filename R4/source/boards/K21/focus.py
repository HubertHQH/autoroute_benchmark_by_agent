s=open('b.cpp').read().replace('pen=min(550,40+iter*6);','pen=min(650,315+iter*3);').replace('assess(12)','assess(30)').replace('iter%15==0','iter%10==0')
s=s.replace('auto path=route(t,iter?220000:100000);','''hard=true;hscale=0;weight=14;
   auto path=route(t,60000);
   hard=false;hscale=10;
   if(path.empty()){
    weight=11+rng()%3;
    path=route(t,200000);
   }''')
open('focus.cpp','w').write(s)
