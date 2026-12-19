from pathlib import Path
s=Path('geo3.cpp').read_text()
s=s.replace('struct Link{int a,b,n;double l;vector<V>path;int layer;','struct Link{int a,b,n;double l;vector<V>path;int layer;int force=-1;')
s=s.replace('void init(){','''int seed;
void init(){''').replace('int seed;\ndouble gap','double gap')
s=s.replace(' L.push_back(e);',''' if(e.n==12){
 string names=P[e.a].ref+" "+P[e.b].ref;
 if(names.find("P101")!=string::npos||names.find("C101")!=string::npos||names.find("Q202")!=string::npos||names.find("R304.1")!=string::npos&&names.find("Q302")!=string::npos)L.push_back(e);
 }else L.push_back(e);''')
s=s.replace('}\nstruct State{',''' auto addNode=[&](string name,V c){Pad p{};p.n=12;p.ref=name;p.c=p.drill=c;P.push_back(p);};
 auto join=[&](string a,string b){
 int i=-1,j=-1;for(int k=0;k<P.size();k++){if(P[k].ref==a)i=k;if(P[k].ref==b)j=k;}
 if(i<0||j<0)abort();
 L.push_back({i,j,12,(P[i].c-P[j].c).len(),{},0,1});
 };
 addNode("H1",{139.83,84.6});addNode("H2",{140.02,106.75});
 join("D301.2","H1");join("H1","R304.1");join("H1","H2");join("D201.2","H2");join("H2","R204.1");
}
struct State{''')
s=s.replace('for(int l:{pref,1-pref}){','for(int l:{pref,1-pref}){\n if(e.force!=-1&&l!=e.force)continue;')
s=s.replace('else if(e.n==12)z*=.55;', '''else if(e.n==12)z*=.042;
 if(e.n==1||e.n==40)z*=.42;
 if(e.n==45||e.n==47)z*=.23;
 if(e.n==10||e.n==6)z*=.45;''')
s=s.replace('int fail=0,segs=0;', 'int fail=0,segs=0;')
s=s.replace('cerr<<"failed "', 'cout<<k<<" FAILED"<<endl;cerr<<"failed "').replace('cout<<e.n<<','cout<<k<<" "<<e.n<<')
Path('geo.cpp').write_text(s)
