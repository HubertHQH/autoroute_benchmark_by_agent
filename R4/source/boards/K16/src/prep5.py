from pathlib import Path
s=Path('main.cpp').read_text()
s=s.replace('if(inside)plane[u]=n;','''if(inside)plane[u]=n;
 double dis=hypot(a-171.90,b-124.875);
 if(dis<.455)tr[u]=tr[u+S]=tr[u+S*2]=-1;
 if(dis<.62)via[u]=-1;''')
s=s.replace('if(P[i].z!=3&&!anchor','if(P[i].ref!="U15.2"&&P[i].z!=3&&!anchor')
s=s.replace('for(int i:L)for(int j:done){','''for(int i:L)for(int j:done){
 if(n==159&&P[j].ref=="U15.5"&&P[i].ref!="FB1.2")continue;''')
s=s.replace('out<<ifstream("usb").rdbuf();','''out<<ifstream("usb").rdbuf();
 out<<"192 0 170.975 124.875 171.9 124.875 .18\\n192 3 171.9 124.875 171.9 124.875\\n";
 ofstream ck(string(argv[2])+to_string(it)+".paths");
 for(auto&t:T){
 ck<<t.n<<" "<<t.i<<" "<<t.j<<" "<<t.path.size();for(int p:t.path)ck<<" "<<p;ck<<'\\n';
 }'''.replace('\\\\n','\\n'))
s=s.replace('S?18:0','S?12:0').replace('1400:425','1600:475')
s=s.replace('if(!score)break;', 'if(!score)break;')
Path('v5.cpp').write_text(s)
