p='path.cpp'
s=open(p).read().replace('int sum=0;', 'int sum=0; unsigned sq=0;').replace('sum!=count*n;', 'sum!=count*n||sq!=unsigned(sum*n);').replace('count+=d;', 'count+=d;sq+=d*n*n;')
s=s.replace('penalty=min(600,20+iter*9);','penalty=min(500,40+iter*7);').replace('135+int(rng()%25)','147+int(rng()%40)').replace('if(!search(r,55000,dir)&&!search(r,110000,!dir))fail++;','''int wt=weight;
 if(!search(r,85000,dir)&&!search(r,110000,!dir)){
 weight=225;
 if(r.line.empty()){
 int tmp=penalty;penalty=16;
 if(!search(r,450000,dir)&&!search(r,480000,!dir))fail++;
 penalty=tmp;
 }else fail++;
 }
 weight=wt;''')
open(p,'w').write(s)
