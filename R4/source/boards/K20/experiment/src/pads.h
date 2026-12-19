 ifstream in("pad");int n,m,c;double x,y,w,h,cl,dr;string ref,num;
 while(in>>n>>x>>y>>w>>h>>c>>m>>cl>>dr>>ref>>num){
 if(!m)continue;obstacle(x,y,w,h,c,m,m==3?max(.26,cl):cl,n?n:-1,dr);
 if(n){nets[n].push_back(A.size());A.push_back({n,m,idx(x,y),x,y,w,h});}}
 obstacle(114.6,50,1.3,2,0,2,.14,-1);
 obstacle(114.6,65.6,1.3,2,0,2,.14,-1);
 ifstream em("mask");while(em>>x>>y>>w>>h)obstacle((x+w)/2,(y+h)/2,abs(x-w)/2+.51,abs(y-h)/2+.51,0,2,.1,-1);ifstream e("edge");while(e>>x>>y>>w>>h)obstacle((x+w)/2,(y+h)/2,abs(x-w)/2,abs(y-h)/2,0,3,.505,-1);

