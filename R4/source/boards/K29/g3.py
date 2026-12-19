from pathlib import Path
s=Path('g2.cpp').read_text()
s=s.replace('iota(ids.begin(),ids.end(),0);','''iota(ids.begin(),ids.end(),0);
 stable_sort(ids.begin(),ids.end(),[](int i,int j){return locked(pads[E[i].a].n)>locked(pads[E[j].a].n);});''')
s=s.replace('mode=locked(pads[e.a].n)?1:2;','mode=locked(pads[e.a].n)?0:2;')
s=s.replace(' occupy(e,1);\n }\n report(-1',' if(locked(n))add(e);else occupy(e,1);\n }\n report(-1')
s=s.replace('if(d<4)mark(c[j].block,n);','if(d<4)mark(c[j].block,n);else if(d<9)c[j].hist=max<int>(2,c[j].hist);')
s=s.replace('weight=13;wrongWay=20;diagonal=17;viaCost=550','weight=14;wrongWay=24;diagonal=18;viaCost=575').replace('it<11||','it<10||').replace('it<7?13:14','it<7?14:15')
Path('g3.cpp').write_text(s)
