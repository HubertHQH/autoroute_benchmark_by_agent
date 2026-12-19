from pathlib import Path
s=Path('opt.cpp').read_text().split('int main(')[0]
s=s.replace('for(int k:active)if(!locked(k)){','for(int k:active)if(nets[k].size()<=16){')
s=s.replace('rewire(k,180000','rewire(k,1600000').replace('weight=16;viaCost=300','weight=13;viaCost=520')
Path('fix.cpp').write_text(s+'''
int main(int argc,char**argv){
 init();setup();load(argv[1]);prepare();
 negotiate(20,argv[2]);
 return 0;
}''')

