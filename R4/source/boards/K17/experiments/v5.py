from pathlib import Path
s=Path('p3.cpp').read_text()
a=s.index('int main(')
s=s[:a]+'''
void loadSnap(string f){
 ifstream in(f+".snap");
 int n,a,b,bad,size;
 for(int i:order)nets[i].edges.clear();
 while(in>>n>>a>>b>>bad>>size){
 Edge e{a,b};e.bad=bad;
 e.path.resize(size);for(int&i:e.path)in>>i;
 nets[n].edges.push_back(e);stamp(e,1);
 }
}
''' + s[a:]
s=s.replace('int best=10000;','''loadSnap(argv[3]);scan(true);
 iter=50;
 int best=save(argv[2],10000);''').replace('for(iter=0;iter<atoi(argv[1]);iter++)','for(iter=50;iter<50+atoi(argv[1]);iter++)').replace('e.b<0?4000:(iter>25?160000:46000)','e.b<0?8000:260000').replace('weight=iter>25?16+rng()%5:15;', 'weight=14+rng()%6;')
Path('resume.cpp').write_text(s)
