from pathlib import Path
s=Path('tools.h').read_text()
s=s[:s.index(' for(int n=1;n<376')] + '''
 unordered_multimap<int,int> ids;
 for(int i=0;i<tasks.size();i++){
 auto&t=tasks[i];
 for(int j:t.path)ids.emplace(j,i);
 for(int j:t.via)ids.emplace(j+V,i);
 }
 ofstream o(label+".edges");
 for(int i=0;i<tasks.size();i++){
 auto&t=tasks[i];
 if(!t.conflict)continue;
 auto add=[&](int j,bool rsOnly){
 auto [a,b]=ids.equal_range(j);
 for(;a!=b;a++){
 int k=a->second;
 auto&u=tasks[k];if(k<=i||t.n==u.n||rsOnly&&!rs(u.n))continue;
 if(nb[i].insert(k).second){
 nb[k].insert(i);
 o<<i<<" "<<k<<" "<<t.n<<" "<<u.n<<" "<<P[t.a].ref<<"-"<<P[t.b].ref<<" "<<P[u.a].ref<<"-"<<P[u.b].ref<<" "<<xx(j)<<" "<<yy(j)<<" "<<L(j)<<endl;
 }
 }
 };
 for(int j:t.occ)add(j,false);
 for(int j:t.ext)add(j,true);
 }
 }''' +s[s.index('\n void remove'):]
Path('tools.h').write_text(s)
s=Path('fast.cpp').read_text().replace('int main(', '#include "tools.h"\nint main(').replace(' negotiate(atoi(argv[2]));', ''' if(argc>5)load(argv[5]);
 if(atoi(argv[2]))negotiate(atoi(argv[2]));
 else clean();''')
Path('legal.cpp').write_text(s)
