s=open("router.cpp").read().replace('e.r=route(e,t);\n own(e.n,-1);','auto rr=route(e,t);\n own(e.n,-1);e.r=move(rr);paint(e,1);')
s=s.replace("Path route(Edge",'''struct Bucket{
 static constexpr int MAX=200000;
 vector<Q> v[MAX];int cur=MAX,hi=0;
 void clear(){for(int i=cur;i<=hi;i++)v[i].clear();cur=MAX;hi=0;}
 bool empty(){while(cur<=hi&&v[cur].empty())++cur;return cur>hi;}
 void push(Q a){int i=min(MAX-1,a.f);v[i].push_back(a);cur=min(cur,i);hi=max(hi,i);}
 Q top(){return v[cur].back();}
 void pop(){v[cur].pop_back();}
}q;
Path route(Edge''').replace('priority_queue<Q> q;','q.clear();').replace('continue;work++;','continue;work++;D[p]=-1;').replace('s.weight=15;s.vc=950','s.weight=22;s.vc=950').replace('e.width=w;e.r=route','s.rev=w==350&&e.n>2;s.weight=w==450?21:27;e.width=w;e.r=route').replace('init();greedy({});save("g1");','init();greedy({130000,20,36,640,0,5,6,11});save("g2");')
open('router.cpp','w').write(s)
