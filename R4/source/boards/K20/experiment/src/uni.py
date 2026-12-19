s=open('neg.cpp').read()
s=s.replace('int limit=ground?7000','int limit=ground?32000')
s=s.replace('int penalty=', 'bool closed[N];int penalty=').replace('if(abs(d.c)<=c)','if(closed[u]||abs(d.c)<=c)').replace('int p=u%S,l=u/S','closed[u]=1; int p=u%S,l=u/S').replace('for(int u:seen)dista[u].c=0','for(int u:seen)closed[u]=0,dista[u].c=0')
s=s.replace('priority_queue<Node>q[2]','''if(!ground&&((iter<2)?(abs(b.x-143)+abs(b.y-60)<abs(a.x-143)+abs(a.y-60)):(rng()%2!=0)))swap(a,b);
 priority_queue<Node>q[2]''')
s=s.replace('int k=ground?0:turn++%2;','int k=0;')
s=s.replace('penalty=12+iter*5;', '''penalty=iter==1?24:min(210,22+iter*5);
 hard=iter==0;cap=iter==0?42000:35000;''')
s=s.replace('hfactor=iter==0?13:13+rng()%4;', 'hfactor=iter==0?18:14+rng()%6;')
s=s.replace('int am=iter<10?6:12;', 'int am=iter<10?12:18;')
s=s.replace('for(int n:order){\n unnet(n);\n for(int i:jobs[n]){\n Job&t=T[i];','''vector<int> oj;
 for(int i=0;i<T.size();i++)oj.push_back(i);
 if(iter)shuffle(oj.begin(),oj.end(),rng);
 int last=0;
 for(int i:oj){
 Job&t=T[i];int n=t.n;
 if(n!=last){if(last)renet(last);unnet(n);last=n;}''').replace('r++;\n }\n renet(n);\n }','r++;\n }\n renet(last);')
s=s.replace('auto p=search(t);','auto p=search(t);if(!p.size()&&t.j>=0&&iter==0){swap(t.i,t.j);int ti=iter;iter=2;p=search(t);iter=ti;swap(t.i,t.j);}')
open('uni.cpp','w').write(s)
