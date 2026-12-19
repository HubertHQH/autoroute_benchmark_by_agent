void restore(string file){
 ifstream f(file);int id,n,l;double x,y,u,v,w;
 int idx[20000]={};
 for(int i=0;i<routes.size();i++)idx[routes[i].t.id]=i;
 while(f>>id>>n>>l>>x>>y>>u>>v>>w){
 Path&r=routes[idx[id]];
 if(r.t.id!=id||r.t.n!=n)continue;
 if(l==-1)continue;
 int a=loc(x,y,l),b=loc(u,v,l);
 int count=max(abs((a%W)-(b%W)),abs((a%S/W)-(b%S/W)));
 if(!count)continue;
 int step=(b-a)/count;
 if(r.path.empty()||r.path.back()!=a)r.path.push_back(a);
 for(int i=1;i<=count;i++)r.path.push_back(a+i*step);
 }
 for(auto&a:routes){
 if(!a.path.empty()){
 int st=loc(a.t.x,a.t.y,a.t.l);
 if(a.path.front()!=st)a.path.insert(a.path.begin(),st);
 if(a.t.o>=0){
 int en=loc(a.t.u,a.t.v,a.t.o);
 if(a.path.back()!=en)a.path.push_back(en);
 }
 }
 if(!a.path.empty()&&a.t.o<0)a.path.push_back(a.path.back()%S+((a.path.back()/S+1)%K)*S);
 a.load();a.paint(1);
 }
}

