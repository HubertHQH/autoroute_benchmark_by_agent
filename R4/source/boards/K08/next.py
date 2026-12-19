from pathlib import Path
s=Path('early.cpp').read_text()
s=s.replace("int st=A.p()%S;",'int st=A.p()%S;').replace("t*5","t*4").replace("5:W*5","4:W*4")
s=s.replace('60000','280000').replace('dist(p,t)*12','dist(p,t)*15')
s=s.replace('mark(-1,67.5,116.4,.25,.5,0,1,.2,1);','mark(-1,67.5,116.4,.25,.06,0,1,.2,1);')
s=s.replace('sort(edges.begin(),edges.end());','''for(auto &e:edges){
 int n=a[e.i].n;
 if(n==83||n==84)e.d=e.d/100;
 else if(a[e.i].ref=="U6"||a[e.j].ref=="U6")e.d=e.d*2/3;
 }
 sort(edges.begin(),edges.end());''')
Path('next.cpp').write_text(s)
