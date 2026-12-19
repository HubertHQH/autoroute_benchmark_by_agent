from pathlib import Path
s=Path('legal.cpp').read_text().replace('min(250,17+step*4)','min(210,70+step*2)').replace('step>=2&&t.path.size()>90&&limit<200000&&rng()%5!=0','t.path.size()>68&&limit<200000&&rng()%10!=0').replace('margin=24+rng()%70','margin=21+rng()%44')
s=s.replace('int val=(h==1?9:62);','int val=(h==1?22:120);').replace('h==1?2:7','h==1?4:14').replace('if(atoi(argv[2]))negotiate','if(atoi(argv[2]))check(false),negotiate')
s=s.replace('152,500000','162,700000').replace('price*10','price*8')
Path('cont.cpp').write_text(s)
