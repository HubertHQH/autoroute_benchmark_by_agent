 ifstream in("pads");Pad p;
 while(in>>p.n>>p.l>>p.x>>p.y>>p.w>>p.h>>p.r>>p.d>>p.a>>p.ref){
 if(p.a==160&&!p.r)p.w=p.h=5.12;
 nets[p.n].push_back(P.size());P.push_back(p);put(p,true);
 }
 for(auto p:P)if(p.n&&p.l!=15){
 int i=p.i()+N*(p.l==1?0:3);
 if(blk[i]&&blk[i]!=p.n)cout<<"bad "<<p.ref<<endl;
 }
 for(int j=0;j<N;j++){
 double d=min({xx(j)-15.2645,153.8645-xx(j),yy(j)-13.7365,99.9335-yy(j)});
 if(d<.82)vs[j]=vb[j]=-1;
 if(d<.63)for(int i=j;i<N*4;i+=N)special[i]=blk[i]=-1;
 }
 for(int n=1;n<376;n++){
 auto u=nets[n];if(u.empty())continue;
 if(plane(n)){
 for(int a:u)if(P[a].l!=15)tasks.push_back({n,a,a,2.});
 continue;
 }
 vector<int>v{u.back()};u.pop_back();
 while(u.size()){
 double best=1e5;int a,b;
 for(int i:u)for(int j:v){
 double d=hypot(P[i].x-P[j].x,P[i].y-P[j].y)+((P[i].l&P[j].l)?0:2);
 if(d<best)best=d,a=i,b=j;
 }
 double scale=1;
 if(min({P[a].w,P[a].h,P[b].w,P[b].h})<.31)scale=.42;
 if((n>=117&&n<=125)||n==47||n==72||n==127||n==128)scale*=.33;
 tasks.push_back({n,a,b,best*scale});v.push_back(a);u.erase(find(u.begin(),u.end(),a));
 }
 }
 stable_sort(tasks.begin(),tasks.end(),[](auto a,auto b){return a.len<b.len;});
