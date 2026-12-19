from pathlib import Path
s=Path('soft.cpp').read_text().replace('int step=0','bool islocked[400];int guided=0;int step=0').replace('int main(', '#include "pair.h"\nint main(')
s=s.replace(' if(atoi(argv[2])==-2)', ' if(argc>6)paired(argc,argv);\n else if(atoi(argv[2])==-2)')
s=s.replace('if(occ(i,r)){','if(guided&&fixedpin[i])return;\n if(occ(i,r)){').replace('if(!hard||!taken){','if((!hard||!taken)&&(!guided||!fixedpin[j+V])){').replace('if(z!=l&&(z!=1||layer1<100))','if(z!=l&&(z!=1||layer1<100)&&(guided!=2||(z==3&&l==0)))')
s=s.replace('||plane(t.n))continue;', '||plane(t.n)||islocked[n])continue;')
s=s.replace('if(c<best){output', 'if(c<best){output')
Path('pair.cpp').write_text(s)
