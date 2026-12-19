from pathlib import Path
s=Path("route.cpp").read_text()
s=s.replace('int prev;','int prev;int target;')
s=s.replace('long long pops;',r'''long long pops;
vector<int> tree[5000];
void reset(){
 for(int j=0;j<pads.size();j++){
 root[j]=j;auto &p=pads[j];
 tree[j]={p.i};if(!p.smd)tree[j].push_back(p.i+S);
 }
}
struct Queue{
 static const int M=200000;
 int head[M],minf,last,size;
 struct B{int i,g,next;} data[2500000];
 Queue(){fill_n(head,M,-1);minf=M;last=size=0;}
 void push(Item a){
 int f=a.f/3;minf=min(minf,f);data[last]={a.i,a.g,head[f]};head[f]=last++;size++;
 }
 int pop(){
 while(head[minf]<0)minf++;
 auto a=data[head[minf]];head[minf]=a.next;size--;return a.i;
 }
 void clear(){
 if(minf<M) fill(head+minf,head+min(M,minf+3000),-1);
 if(size)fill_n(head,M,-1);
 minf=M;last=size=0;
 }
}q;
int weight=16;''')
s=s[:s.index(" priority_queue")]+r''' int A=findr(e.a),B=findr(e.b);
 int tx=xx(b.i),ty=yy(b.i);
 q.clear();
 for(int i:tree[B])c[i].target=run;
 for(int i:tree[A]){
 c[i].prev=-1;c[i].g=0;c[i].id=run;
 q.push({i,0,dist(i,b.i)*weight/10});
 }
 while(q.size&&limit-->0){
 int u=q.pop();if(c[u].id==-run)continue;
 c[u].id=-run;int g=c[u].g;pops++;
 int l=u>=S,base=u-l*S;
 if(c[u].target==run){
 for(int i=u;i!=-1;i=c[i].prev)e.path.push_back(i);
 root[A]=B;
 tree[B].insert(tree[B].end(),tree[A].begin(),tree[A].end());
 tree[B].insert(tree[B].end(),e.path.begin(),e.path.end());
 tree[A].clear();
 return true;
 }
'''+s[s.index(" int prev=u"):]
s=s.replace('if(t.block&&','if(t.id==-run)continue;if(t.block&&').replace('cost=220','cost=195').replace('10:16):16','10:21):18').replace('h*13/10','h*weight/10')
s=s[:s.index(" init();int")]+r''' init();reset();
 int k=0;
 for(auto &e:E){
 if(route(e,min(45000,4500+e.d*13)))add(e);
 if(++k%500==0)output("progress");
 }
 output("second");
 weight=21;
 for(auto &e:E)if(e.path.empty()){
 swap(e.a,e.b);
 if(route(e,240000))add(e);
 if(++k%100==0)output("progress");
 }
 output("third");return 0;
}
'''
Path('r2.cpp').write_text(s)

