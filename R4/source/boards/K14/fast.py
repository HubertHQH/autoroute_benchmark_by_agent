from pathlib import Path
s=Path('nego.cpp').read_text()
s=s.replace('struct State{', '''
struct Bucket{
 static const int M=32768;
 struct Entry{Item it;int next;};
 static int heads[M],low,high;
 static vector<Entry> data;
 Bucket(){data.clear();low=M;high=0;}
 ~Bucket(){for(auto&e:data)heads[min(e.it.f>>2,M-1)]=0;}
 bool empty(){return low>high;}
 void push(Item it){
 int k=min(it.f>>2,M-1);
 data.push_back({it,heads[k]});heads[k]=(int)data.size();
 low=min(low,k);high=max(high,k);
 }
 Item top(){return data[heads[low]-1].it;}
 void pop(){
 heads[low]=data[heads[low]-1].next;
 if(!heads[low]){if(low==high){low=M;high=0;}else while(!heads[++low]);}
 }
};
int Bucket::heads[M],Bucket::low,Bucket::high;
vector<Bucket::Entry>Bucket::data;
struct State{''').replace('priority_queue<Item>pq;', 'Bucket pq;')
s=s.replace('int b=B.i(),bx=X(b),by=Y(b),mask=B.l;', '''
 int a=A.i(),start=A.l,b=B.i(),mask=B.l;
 vi front,back;
 bool r=rs(n);
 if(!hard&&!pl&&step>=2&&t.path.size()>90&&limit<200000&&rng()%5!=0){
 auto &p=t.path;
 int lo=p.size(),hi=-1;
 for(int x=0;x<p.size();x++){
 int i=p[x];if(occ(i,r)||(x&&L(i)!=L(p[x-1])&&occ(i%N+V,r)))lo=min(lo,x),hi=x;
 }
 if(hi==-1)return true;
 int margin=24+rng()%70;
 lo=max(0,lo-margin);hi=min((int)p.size()-1,hi+margin);
 if(lo<24)lo=0;
 if(hi+24>=p.size())hi=p.size()-1;
 if(lo||hi+1<p.size()){
 front=vi(p.begin(),p.begin()+lo);back=vi(p.begin()+hi+1,p.end());
 if(p.front()%N==a)swap(a,b),swap(start,mask);
 if(lo)b=p[lo]%N,mask=1<<L(p[lo]);
 if(hi+1<p.size())a=p[hi]%N,start=1<<L(p[hi]);
 if(rng()%2){
 swap(a,b);swap(start,mask);swap(front,back);
 reverse(front.begin(),front.end());reverse(back.begin(),back.end());
 }
 }
 }
 int bx=X(b),by=Y(b);
 ''').replace(' bool r=rs(n);\n short *bl', ' short *bl')
s=s.replace('if(A.l>>l&1) add(A.i()+N*l','if(start>>l&1) add(a+N*l')
s=s.replace(' t.path.clear();',' t.path=front;').replace(' build(t);',''' t.path.insert(t.path.end(),back.begin(),back.end());
 if(!front.empty()||!back.empty()){
 ++seq;
 int sz=0;
 for(int i:t.path){
 if(seen[i]==seq){while(t.path[sz-1]!=i)seen[t.path[--sz]]=0;}
 else t.path[sz++]=i,seen[i]=seq;
 }
 t.path.resize(sz);
 }
 build(t);''')
s=s.replace('119+rng()%18:128,230000','118+rng()%18:125,155000').replace('150,450000','152,500000')
s=s.replace('int val=(h==1?6:60);','int val=(h==1?9:62);').replace('h==1?1:6','h==1?2:7')
s=s.replace('min(220,12+step*3)','min(250,17+step*4)').replace('layer2=2,viacost=415,bend=24','layer2=2,viacost=405,bend=22')
s=s.replace('output(label+".txt");','output(label+".txt");ofstream report(label+".bad");for(auto &t:tasks)if(t.conflict)report<<t.n<<" "<<t.conflict<<" "<<P[t.a].ref<<" "<<P[t.b].ref<<" "<<t.path.size()<<endl;')
s=s.replace('int limit,bool hard=false','int limit,bool hard=false')
Path('fast.cpp').write_text(s)
