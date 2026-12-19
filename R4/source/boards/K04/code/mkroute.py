s=open('soft.cpp').read()
s=s.replace("133.02-rad","133.085-rad").replace(".175,.45",".20,.45").replace("rad[b]+.274","rad[b]+.282")
s=s.replace("  if(p.net)nets",'''  if(p.net==100 && p.z==1){
   for(int j=0;j<L;j++){
    double dist=hypot(x(j)-p.x,max(132.0-y(j),0.));
    for(int k=0;k<3;k++)if(dist<rad[k]+.582)mark(j+(k<2?L:0),k,-1);
   }
  }
  if(p.net)nets''')
s=s.replace("edges.push_back({best,n,v[u],v[w]});",'''if(n!=100)edges.push_back({best,n,v[u],v[w]});''')
s=s.replace(' sort(edges.begin()', ''' for(auto& e:edges)if(e.n==101){
   // Prefer the shorter connection to the right supply entry from the bypass capacitor.
   if(pads[e.b].ref=="BUS1.3")e.a=nets[101][0];
   if(pads[e.a].ref=="BUS1.3")e.b=nets[101][0];
  }
 sort(edges.begin()''')
s=s.replace(' int success=0,via=0;', ''' for(auto& p:pads)if(p.net==100&&p.z==1)out<<"100 1 "<<p.x<<" 132.0 "<<p.x<<" 135.15 0.6\\n";
 ofstream dump(file+".paths");
 int success=0,via=0;''')
s=s.replace('  success++;','''  dump<<r<<" "<<e.n<<" "<<e.a<<" "<<e.b<<" "<<path.size();for(int t:path)dump<<" "<<t;dump<<'\\n';
  success++;''')
s=s.replace('135.4','135.15')
s=s.replace("if(p.z!=2)swap(p,q);","if(q.z!=2)swap(p,q);")
s=s.replace("int cost=c+(t%2?14:10)+(last<0||last==t||last>=8?0:turn);",'''int bend=last<0||last>=8?0:min(abs(last-t),8-abs(last-t));
   int cost=c+(t%2?14:10)+(bend==0?0:(bend==1?turn:3*turn));
   if(last<0&&p.z!=2&&t!=6)cost+=t%2?turn:turn*3;''')
s=s.replace('mt19937 rng(13);','mt19937 rng(argc>4?atoi(argv[4]):13);')
s=s.replace("int fin=0;", "int fin=0; if(argc>5)turn=atoi(argv[5]);int price=viaPrice;")
s=s[:s.index(' for(int epoch=0;')] + r'''
 Mask conflicts;
 conflicts.set();
 for(int epoch=0;epoch<170;epoch++){
  penalty=min(480,8+(epoch*epoch/10)+epoch*2);
  viaPrice=epoch<rounds?price*3:price;
  shuffle(ids.begin(),ids.end(),rng);
  int count=0;
  for(int r:ids){
   if(epoch>=4&&!conflicts[r])continue;
   if(!paths[r].empty()){paint(r,false);paths[r].clear();}
   count++;
   avoid=other[r];auto e=edges[r];
   auto p=route(e);
   if(p.empty()){cerr<<"impossible "<<r<<" net "<<e.n<<endl;return 1;}
   paths[r]=move(p);paint(r,true);
  }
  int overlap=0;
  conflicts.reset();
  int vias=0;
  for(int r:ids){
   auto& p=paths[r];
   avoid=other[r];int k=kind(edges[r].n);
   for(int l=0;l<p.size();l++){
    int i=p[l];
    Mask o=occ[i][k]&avoid;
    if(l&&p[l]/L!=p[l-1]/L){o|=occ[i%L][2]&avoid;vias++;}
    if(o.any()){
     int scale=min(15,2+epoch/4);
     hist[i]+=scale*2;
     for(int t=0;t<8;t++)hist[i+d[t]]+=scale/2;
     conflicts.set(r);conflicts|=o;overlap++;
    }
   }
  }
  cerr<<epoch<<" routed "<<count<<" conflicts "<<conflicts.count()<<" overlap "<<overlap<<" vias "<<vias<<" time "<<clock()<<endl;
  if(!overlap){fin=1;save(file);break;}
  if(epoch>45&&epoch%10==0)for(int &v:hist)v=v*92/100;
 }
''' + s[s.index(' if(fin){'):]
s=s.replace('viaPrice=640+iter*220','viaPrice=max(900,price);turn=24')
open('route.cpp','w').write(s)
