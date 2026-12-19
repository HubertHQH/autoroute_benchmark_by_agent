from pathlib import Path
s=Path('p2.cpp').read_text().replace('ofstream fo(file),lost(file+".lost");','''ofstream fo(file),lost(file+".lost"),snap(file+".snap");
 for(int n:ord)for(auto &e:nets[n].edges){
 snap<<n<<" "<<e.a<<" "<<e.b<<" "<<e.bad<<" "<<e.path.size();
 for(int p:e.path)snap<<" "<<p;
 snap<<"\\n";
 }''').replace('if(!iter||nets[n].bad)','if(!iter||nets[n].bad)').replace('if(!bad)break;','if(!bad)break;')
s=s.replace('e.b<0?4000:46000','e.b<0?4000:(iter>25?160000:46000)').replace('e.b<0?12000:140000','e.b<0?12000:(iter>25?400000:140000)').replace('weight=15;', 'weight=iter>25?16+rng()%5:15;').replace('penalty=min(165,40+iter*5);','penalty=iter>25?min(350,165+3*(iter-25)):min(165,40+iter*5);')
Path('router.cpp').write_text(s)
