s=open('base.h').read().replace('dd<.232||a.d&&dh<.476?', '''dd<.232 && !((a.ref=="C61.2"||a.ref=="C145.2"||a.ref=="C150.1"||a.ref=="C183.1")&&dx<.06&&dy<.06)||a.d&&dh<.476?''')
open('b.h','w').write(s)
s=open('neg.cpp').read().replace('"base.h"','"b.h"').replace('pen=min(360,12+iter*9);','pen=min(550,40+iter*6);').replace('assess(6)','assess(12)').replace('iter%5==0','iter%15==0')
s=s.replace('if(!t.path.empty()&&!check(t))continue;','''if(!t.path.empty()&&!check(t))continue;''')
s=s.replace('weight=13,vcost=380,bend=20','weight=12,vcost=315,bend=19')
s=s.replace('for(int iter=0;', 'for(int iter=0;').replace('visited=0;','visited=0; if(iter%8==5)weight=14;else weight=12;')
s=s.replace('if(!path.empty())t.path=move(path);','''if(!path.empty())t.path=move(path);''')
s=s.replace('int err=assess(12);','''int err=assess(12);
  if(iter%10==0){
   ofstream file(name+"hits.txt");
   for(auto&t:tasks)if(t.bad){
    auto report=[&](int p,char c){file<<t.n<<" "<<c<<" "<<80+X(p)*.1<<" "<<44+Y(p)*.1<<" "<<Z(p)<<" "<<ps[t.a].ref<<" "<<(t.plane()?"plane":ps[t.b].ref)<<"\\n";};
    walk(t,[&](int p){if(tr[p].blocked(t.n))report(p,'T');},[&](int p){if(vi[p].blocked(t.n)||vhole[p])report(p,'V');});
   }
  }''')
open('b.cpp','w').write(s)
