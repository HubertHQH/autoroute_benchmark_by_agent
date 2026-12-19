from pathlib import Path
s=Path('neg.cpp').read_text()
def mod(a,b):
 global s
 assert a in s,a
 s=s.replace(a,b)
mod('double g=sqrt(dx*dx+dy*dy)-radius;', '''double g=sqrt(dx*dx+dy*dy)-radius;
  if(a.ref=="R50"){
    double u=xx(p)-a.u,v=yy(p)-a.v;
    dx=max(0.,abs(u-v)*.7071067812-.05);
    dy=max(0.,abs(u+v)*.7071067812-.15);
    g=hypot(dx,dy)-.05;
  }
  bool thermal=(a.ref=="U10"&&a.num=="41"||a.ref=="U36"&&a.num=="43");''')
mod('(g<.145||a.mask==255)','((g<.145&&!thermal)||a.mask==255)')
mod('for(int p=0;p<S;p++){','''for(Pad &a:pads)if(a.ref=="J7"&&a.num=="MP1")a.p=id(round((144-X)/D),round((80.25-Y)/D),3);
 for(int p=0;p<S;p++){''')
mod('if(pads[i].mask==255)for(int p=v+S','if(pads[i].mask==255&&b>=0)for(int p=v+S')
mod('e.j<0?8000:strict?90000:180000','e.j<0?18000:strict?60000:85000')
mod('viaFee=520,weight=14','viaFee=380,weight=16')
mod('int owner[M];','short owner[M];unsigned char closed[M];')
mod('if(old>0&&old<=g)return;', 'if(old>0&&(old<=g||closed[p]))return;')
mod('if(g!=sign*vis[p].g)continue;', 'if(g!=sign*vis[p].g)continue;closed[p]=1;')
mod('for(int p:seen)vis[p].g=0;', 'for(int p:seen)vis[p].g=0,closed[p]=0;')
mod('?viaFee:0);','?viaFee/3:0);')
mod('tcost=13+iteration*5;vcost=tcost*6;', 'tcost=min(450,84+iteration*15);vcost=tcost*6;')
mod('p>=V?48:6','p>=V?180:23')
mod('if(!iteration||check(t,false))route(t,false),cnt++;','''if(!iteration||check(t,false)){
      Net old=t;
      route(t,false);
      if(iteration&&t.fail>old.fail)t=move(old);
      cnt++;
    }''')
mod('if(b>=0){sign=-1;side=1;start(e.j);}', '''if(b>=0){sign=-1;side=1;start(e.j);}''')
mod('int counter=0;', 'int counter=0; int closest=100000000,first=-1;')
mod('int level=z(p);','''int level=z(p);
  if(b>=0){
   int dg=dist(p,goal[side]);
   if(dg<closest){closest=dg;first=p;}
  }''')
mod('if(path.empty())return false;', '''if(path.empty()&&b>=0&&!strict&&costLimit==0&&cap<=0){
    int w=weight;weight=12;
    if(w!=12){
      bool ok=search(t,e,280000,false);
      weight=w;return ok;
    }
  }
  if(path.empty())return false;''')
mod('iteration==3||iteration%10==9','iteration==2||iteration==7||iteration%12==11')
Path('next.cpp').write_text(s)
