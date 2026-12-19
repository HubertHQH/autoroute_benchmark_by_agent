from pathlib import Path
s=Path('power.cpp').read_text()
s=s.replace('if(occ(i,r)){','''if(n==63&&L(i)==0&&X(i)>=idx(70,12.007)%W&&X(i)<=idx(73,12.007)%W)g+=440;
 if(occ(i,r)){''').replace('450,165+step*2','290,70+step*2').replace('price*8','price*6').replace('48:180','36:160').replace('h==1?6:23','h==1?5:20')
s=s.replace('if(!t.redo)continue;', 'if(!t.redo||t.a<0)continue;')
s=s.replace('bool flip=step&&rng()%2;', 'bool flip=step&&rng()%2;')
s=s.replace(' if(atoi(argv[2])==-1)joinplanes();',' if(atoi(argv[2])==-1)joinplanes();')
Path('n6.cpp').write_text(s)
