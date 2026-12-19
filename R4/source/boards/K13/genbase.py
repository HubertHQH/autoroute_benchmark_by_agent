from pathlib import Path
s=Path("route.cpp").read_text().split('int main')[0]
s=s.replace(' ifstream fg',' box(100.45,91.65,4.3,10.24,0,1,0,.15,true);\n ifstream fg')
s=s.replace('constexpr int K=5','constexpr int K=6').replace('.155,.205,.25','.155,.182,.203,.25')
s=s.replace('if(p.n)nets', '''if(p.n>=189&&p.n<=194)p.tw=.182;
  if(p.n)nets''')
s=s.replace('double d;};','double d;int n=0,k=0;vector<int> r;int tries=0;};')
s=s.replace('if(a.pl)ground[i]=n;', 'if(!a.pl)continue;if(a.pl)ground[i]=n;')
s=s.replace('  for(int b=i;;b+=delta){','  if(a.pl)for(int b=i;;b+=delta){')
Path("base.h").write_text(s)
