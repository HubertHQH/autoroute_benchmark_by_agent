from pathlib import Path
s=Path("finish.cpp").read_text()
s=s.replace(' vector<int> ids;', ''' int u,v;
 ifstream extra(string(argv[2])+".links");
 while(extra>>u>>v){
  if(a[u].n!=a[v].n)abort();
  Edge e{u,v,0};e.n=a[u].n;
  edges.push_back(e);
 }
 vector<int> ids;''')
s=s.replace('pressure=150+min(600,iteration*8);','pressure=90+min(600,iteration*8);')
s=s.replace('if(rev&&!plane)','if(rev&&!plane&&(iteration%5==0||u.name.substr(0,3)!="U1."))')
s=s.replace('if(!bad)break;\n }','if(!bad)break;\n }\n return 0;')
Path("extend.cpp").write_text(s)
