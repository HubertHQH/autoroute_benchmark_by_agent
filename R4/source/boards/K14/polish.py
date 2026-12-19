from pathlib import Path
s=Path('soft.cpp').read_text().replace('int main(', '#include "polish.h"\nint main(').replace(' if(atoi(argv[2])==-2)', ' if(atoi(argv[2])<=-3)optimize(-atoi(argv[2])-2);\n else if(atoi(argv[2])==-2)')
s=s.replace('if(same[u]==stamp)dc=4;', '''if(same[u]==stamp)dc=2;
 if(hard&&c.par>=0&&L(c.par)==l&&dd!=delta){
 int dx=X(i)-X(c.par),dy=Y(i)-Y(c.par);
 if(dx*(X(u)-X(i))+dy*(Y(u)-Y(i))<=0)dc+=86;
 }''')
Path('polish.cpp').write_text(s)
