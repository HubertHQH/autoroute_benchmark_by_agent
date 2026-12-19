int guide[N*4];

void pairup(int n,int ref,int penalty,int weight,int forcedVia){
 auto&t=tasks[group[n][0]];
 auto&u=tasks[group[ref][0]];
 paintnet(n,-1);
 memset(fixedpin,0,sizeof(fixedpin));
 for(auto&v:tasks)if(plane(v.n)||v.n==ref||islocked[v.n])for(int j:v.occ)fixedpin[j]=1;
 fill(guide,guide+4*N,weight*16);
 for(int i:u.path)for(int y=-22;y<=22;y++)for(int x=-22;x<=22;x++){
 int z=i+x+W*y;
 int q=max(0,(int)round(sqrt(x*x+y*y)*2-10));
 guide[z]=min(guide[z],q*weight/2);
 }
 for(int i=0;i<V;i++)cell[i].hist=guide[i];
 for(int i=0;i<N;i++)cell[i+V].hist=weight*40;
 for(int j:u.via)for(int y=-45;y<=45;y++)for(int x=-45;x<=45;x++){
 int z=j+V+x+W*y;
 cell[z].hist=min(cell[z].hist,max(0,(int)round(sqrt(x*x+y*y)-9))*weight);
 }
 price=penalty;viacost=forcedVia?5200:1150;bend=40;
 layer1=15;layer2=8;
 step=0;guided=forcedVia?2:1;
 bool ok=route(t,false,100,6000000);
 cout<<"pair "<<n<<" "<<ok<<" "<<t.path.size()<<" via "<<t.via.size()<<" pops "<<visits<<endl;
 paintnet(n,1);
 for(auto &c:cell)c.hist=0;
 guided=0; vi a;
 islocked[n]=islocked[ref]=true;
}
void paired(int argc,char**argv){
 int option=atoi(argv[6]);
 if(option&1)pairup(117,118,atoi(argv[7]),atoi(argv[8]),1);
 if(option&2)pairup(275,276,atoi(argv[7]),atoi(argv[8]),0);
 if(option&4)pairup(125,124,atoi(argv[7]),atoi(argv[8]),0);
 if(option&8)pairup(276,275,atoi(argv[7]),atoi(argv[8]),0);
 if(option&16)islocked[117]=islocked[118]=islocked[275]=islocked[276]=true;
 output(label+"guide.txt");check(false);Graph g;
 layer1=atoi(argv[3]);layer2=2;viacost=375;bend=28;
 if(atoi(argv[2]))negotiate(abs(atoi(argv[2])));
}

