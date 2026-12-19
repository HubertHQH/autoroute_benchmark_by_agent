from pathlib import Path
s=Path("core.h").read_text()
s=s.replace("bool limited;",'''
struct Bucket{
 struct Node{Item it;int next;};
 static constexpr int B=262144;
 int head[B],bottom=B;
 vector<Node> list;
 vector<int> keys;
 bool empty()const{return bottom==B;}
 void push(Item it){
   int b=min(B-1,it.f>>2);
   bottom=min(bottom,b);
   if(!head[b])keys.push_back(b);
   list.push_back({it,head[b]});head[b]=list.size();
 }
 Item top(){
   return list[head[bottom]-1].it;
 }
 void pop(){
   head[bottom]=list[head[bottom]-1].next;
   while(bottom<B&&!head[bottom])bottom++;
 }
 void clear(){
   for(int k:keys)head[k]=0;
   keys.clear();list.clear();bottom=B;
 }
} Q[2];
bool limited;''')
s=s.replace('priority_queue<Item> Q[2];','''Q[0].clear();Q[1].clear();
 int tip[2]={a,b};
 int best[2]={100000000,100000000};
 bool guide=b>=0&&dist(a,b)>800;''')
s=s.replace('if(!old)seen.push_back(p);','''if(guide){
    int other=tip[side^1];
    h=(dist(p,goal[side])*3+dist(p,other)*7)*weight/100+(z(p)==z(other)?0:130);
   }
   if(!old)seen.push_back(p);''')
s=s.replace('int level=z(p);','''int level=z(p);
  if(guide){
    int ds=dist(p,goal[side]);
    int heuristic=ds*5+g;
    if(heuristic<best[side])best[side]=heuristic,tip[side]=p;
  }''')
s=s.replace('weight=12;', 'weight=18;').replace('if(w!=12)','if(w!=18)').replace('bool ok=search(t,e,280000,false);','''int oldT=tcost,oldV=vcost;
      tcost=28;vcost=160;
      bool ok=search(t,e,320000,false);
      tcost=oldT;vcost=oldV;''')
Path('bcore.h').write_text(s)
s=Path('loc.cpp').read_text().replace('core.h','bcore.h')
s=s.replace('int m=10+rng()%16;','int m=8+rng()%37;')
s=s.replace('if(last-i<90&&local(t,e,i,last,m,strict))i+=m+1;', 'if(last-i<100&&local(t,e,i,last,m,strict))i+=m+1;')
s=s.replace('if(!ok||energy(old,k,a)<energy(v,k,b)&&b>=a)old.swap(v);','''if(!ok||energy(old,k,a)<energy(v,k,b)&&b>=a)old.swap(v);''')
s=s.replace('tcost=min(580,125+iteration*11);vcost=tcost*5;', 'tcost=min(850,170+iteration*9);vcost=tcost*5;')
s=s.replace('if(iteration%10==3','if(iteration%15==4')
s=s.replace('if(!cf)break;', 'if(!cf&&work.empty())break;')
s=s.replace('int capsoft=85000;', 'int capsoft=160000;')
s=s.replace('margin>22?11000:3300','margin>29?16000:4800')
s=s.replace('int rounds=atoi(argv[1]);','int rounds=atoi(argv[1]);')
s=s.replace('lost?capsoft:32000','lost?capsoft:(rng()%4==0?60000:12500)')
s=s.replace('level==4?2','level==4?2')
s=s.replace('if(start)ok=search', 'if(start)ok=search')
Path('bucket.cpp').write_text(s)
