struct Buckets{
 vector<int> arr[65000];
 vector<int> touched;
 int minimum;
 void reset(){for(int k:touched)arr[k].clear();touched.clear();minimum=65000;}
 void insert(int k,int i){
  if(k>=65000)return;
  if(arr[k].empty())touched.push_back(k);
  arr[k].push_back(i);minimum=min(minimum,k);
 }
 int pop(){
  while(minimum<65000&&arr[minimum].empty())minimum++;
  if(minimum==65000)return -1;
  int i=arr[minimum].back();arr[minimum].pop_back();return i;
 }
} bq;
int vprice=1680;
int objective(Result&r){
 int c=r.vias.size()*vprice,prev=0;
 for(int i=1;i<r.path.size();i++){
 int s=r.path[i]-r.path[i-1];if(abs(s)>=S){prev=0;continue;}
 c+=(abs(s)==1||abs(s)==W?10:14)+(prev&&prev!=s?46:0);
 prev=s;}
 return r.path.empty()?100000000:c;
}
bool singlesearch(int t,Result&ans,int mode,int maxcount){
 Edge e=edges[t-1];
 if(mode%2)swap(e.a,e.b);
 int n=e.a.n,a=e.a.id(),b=e.b.id(),bound=objective(res[t]);
 tag+=4;bq.reset();
 auto push=[&](int i,int g,int p){
   if(done[i]>tag||done[i]==tag&&dista[i]<=g||!ok(tr[i],n))return;
   int x=abs(i%W-b%W),y=abs(i%S/W-b%S/W),geo=10*max(x,y)+4*min(x,y);
   int h=geo+(!e.b.h&&b/S!=i/S?vprice:0);
   if(g+h>=bound||block(i,n))return;
   dista[i]=g;pr[i]=p;done[i]=tag;bq.insert(g+h+(mode<2?geo/10:mode<4?0:geo/5),i);
 };
 if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
 while(maxcount-->0){
   int i=bq.pop();if(i<0)return false;
   if(done[i]>tag)continue;
   done[i]=tag+1;int g=dista[i];
   if(i==b||e.b.h&&i%S==b%S){
    for(;i>=0;i=pr[i]){
     ans.path.push_back(i);
     if(pr[i]>=0&&pr[i]/S!=i/S){
      for(int v:ans.vias){int x=v%W-i%W,y=v/W-i%S/W;if(x*x+y*y<65)return false;}
      ans.vias.push_back(i%S);
     }
    }
    return true;
   }
   int prev=pr[i]<0?0:i-pr[i];if(abs(prev)>=S)prev=0;
   for(int r=0;r<8;r++){
     int s=D[r];
     push(i+s,g+(r%2?14:10)+(prev&&prev!=s?46:0),i);}
   if(g+vprice<bound&&ok(vi[i%S],n)&&!block(N+i%S,n))
    for(int l=0;l<L;l++)if(l!=i/S)push(i%S+l*S,g+vprice,i);
 }
 return false;
}
int main(int argc,char**argv){
 init();templates();tasks();id=edges.size();string prefix=argv[2];
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 loadstate(argv[1]);
 for(int pass=0;pass<atoi(argv[3]);pass++){
   int via=0,score=0,upd=0;
   shuffle(todo.begin(),todo.end(),rng);vprice=(pass<2?1680:1900);
   for(int t:todo){
     auto&r=res[t];
     if(edges[t-1].length<0||objective(r)<30)continue;
     remove_edge(t);Result alt;
     if(singlesearch(t,alt,pass,pass==0?165000:pass==1?245000:390000)&&objective(alt)<objective(r)){
       r=move(alt);mask(r);upd++;}
     place(t);
   }
   for(int t:todo){
    auto&r=res[t];via+=r.vias.size();score+=objective(r);
   }
   cerr<<clock()<<" pass "<<pass<<" via "<<via<<" score "<<score<<" improved "<<upd<<endl;
   dump(prefix+to_string(pass));
 }
}
