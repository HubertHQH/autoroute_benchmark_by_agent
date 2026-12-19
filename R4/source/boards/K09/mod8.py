from pathlib import Path
p=Path('route.cpp')
s=Path('a4.cpp').read_text().replace('auto A=pads[n];','''auto A=pads[n];
 for(auto &p:A)for(auto t:T)if(t.n==n&&t.l==4&&hypot(p.x-t.a,p.y-t.b)<2.1&&n>=55){
  p.x=t.a;p.y=t.b;p.l=3;
 }
''').replace('if(t.l==4&& (t.n==29','if(t.l==4&&(t.n>=55|| (t.n==29').replace('t.a==174.8)){','t.a==174.8))){')
p.write_text(s)
