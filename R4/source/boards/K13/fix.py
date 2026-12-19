from pathlib import Path
p=Path('route.cpp')
s=p.read_text().replace('v==t&&','v==t%S&&').replace(' ifstream f("p.txt");',''' ifstream fg("graphics.txt");string ref;int l;double x,y,w,h;
 while(fg>>ref>>l>>x>>y>>w>>h)box(x+w/2,y+h/2,w,h,0,l==0?1:2,0,.135,true);
 ifstream f("p.txt");''')
p.write_text(s)
