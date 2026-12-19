s=open('first.cpp').read().replace('r<25','(r<25||(r==25&&x*y))').replace('cl+.055','cl+.059').replace('c+320','c+(ground?0:320)').replace('if(a.m==3||','if(l!=1&&(a.m==3||').replace('l==5&&a.m==2)){','l==5&&a.m==2))){').replace('cl,n?n:-1','m==3?max(.26,cl):cl,n?n:-1').replace('ifstream e("edge")','''obstacle(114.6,50,1.3,2,0,2,.14,-1);
 obstacle(114.6,65.6,1.3,2,0,2,.14,-1);
 ifstream e("edge")''')
open('early.cpp','w').write(s)
