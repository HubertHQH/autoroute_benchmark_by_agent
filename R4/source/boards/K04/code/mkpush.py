s=open('focus.cpp').read()
s=s.replace('int maxtries=26;', 'int prefer=-1;int alt=0;')
s=s.replace('void improve(int root,int factor,bool flip,int depth){','''void improve(int root,int factor,bool flip,int depth){
 if(root==139&&alt)edges[root].b=edges[110].b;
 int tries[256]={};
 bool debug=false;
 int stepP=18+rg()%48;
 int targetLayer=prefer<0?rg()%2:prefer;''')
s=s.replace('viaPrice=viaValue;','viaPrice=10000;')
s=s.replace('min(350,25+int(rg()%62)+step*3)','min(450,stepP+int(rg()%25)+step*2)')
s=s.replace('if(r==root&&step)penalty=min(penalty,100);','if(r==root&&step)penalty=min(penalty,125);')
s=s.replace('  auto p=route(e);','''  if(r==root)forced=targetLayer;
  else forced=-1;
  tries[r]++;
  cutoff=min(lower(r)+2000,cutoff+830);
  auto p=route(e);''')
s=s.replace('if(slack<-550||todo.size()>6)break;','''if(debug){cerr<<"move "<<e.n<<" side "<<paths[r][0]/L<<" remaining "<<todo.size()<<" slack "<<slack<<" conflicts ";for(int u:todo)cerr<<edges[u].n<<" ";cerr<<endl;}
  if(slack<-1900||todo.size()>8)break;''')
s=s.replace('  for(int r:changed){\n   paint(r,false);', '''  if(root==139&&alt)edges[root].b=edges[110].a;
  for(int r:changed){
   paint(r,false);''')
s=s.replace("gain>0&&v>0", "gain>-900&&v>0").replace('int cutoff=','int forced=-1;int cutoff=')
s=s.replace('if((p.z==2||p.z==z)&&freeat','if((forced<0||z==forced)&&(p.z==2||p.z==z)&&freeat')
s=s.replace(' if(edges[i].n!=n||edges[i].a!=a||edges[i].b!=b)return 3;', ' if(i==139)edges[i].b=b; if(edges[i].n!=n||edges[i].a!=a||edges[i].b!=b)return 3;')
s=s.replace('  int factor=it?(14+rg()%105):0;', '''  int factor=22+rg()%155;
  if(argc>8)prefer=atoi(argv[8]);
  if(argc>9)alt=atoi(argv[9]);''').replace('int depth=it?atoi(argv[5]):1;', 'int depth=atoi(argv[5]);')
s=s.replace('  cerr<<"pass "<<it<<" ";quality();', '''  cerr<<"pass "<<it<<" ";quality();
  if(argc>7&&atoi(argv[7])&&!nvia(paths[atoi(argv[7])==15?139:195])){save(file);return 0;}''')
s=s.replace('int viaValue=1840;', 'int viaValue=2180;')
open('push.cpp','w').write(s)
