from pathlib import Path
s=Path("first.cpp").read_text().replace("11+k","11+r*10+k").replace("11+h","11+r*10+h")
s=s.replace("x(p)<57.3","(x(p)>79.5&&x(p)<90&&y(p)<60.7)||x(p)<57.3")
s=s.replace("B.w*.48","B.w*.30").replace("B.h*.48","B.h*.30")
s=s.replace('int ok=0','mark(-1,67.5,116.4,.25,.5,0,1,.2,1); int ok=0')
s=s.replace('int h=int(A.w','int h=int(A.w').replace('if((!i||!j)', 'if((!i||!j)')
s=s.replace("double r=(b.s", 'if(b.ref=="U6")b.c=.18;double r=(b.s')
s=s.replace("int n=A.n,g=group(n);","int n=A.n,g=group(n);")
s=s.replace('int st=A.p()%S;', '''int st=A.p()%S;
 if(A.ref=="U6"&&A.w+A.h<1.5){
 int t=A.w>A.h?(A.x<82?-1:1):(A.y<114?-W:W);
 push(st+t*5,1,-1);push(st-t*5,1,-1);
 }''')
s=s.replace('if((B.l>>(p/S)&1)&&abs','if(B.ref=="U6"&&B.w+B.h<1.5&&abs(p-B.p())==(B.w>B.h?5:W*5)){end=p;break;}else if((B.l>>(p/S)&1)&&abs')
s=s.replace('150000','60000')
Path("early.cpp").write_text(s)
