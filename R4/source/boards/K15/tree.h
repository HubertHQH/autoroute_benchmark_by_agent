int dest[N],stamp;
map<int,int> par;
int leader(int x){if(!par.count(x)||par[x]==x)return x;return par[x]=leader(par[x]);}
bool steiner(int t,Result &ans,int mode,int maxcount){
 Edge e=edges[t-1];int n=e.a.n;
 if(mode%2)swap(e.a,e.b);
 vector<int> st,end,members;
 auto addpad=[&](Pad p,vector<int>&v){
   if(p.h)for(int j=0;j<L;j++)v.push_back(p.id()%S+j*S);
   else v.push_back(p.id());
 };
 addpad(e.a,st);addpad(e.b,end);
 par.clear();
 for(int j=1;j<=998;j++)if(net[j]==n&&t!=j){
   int u=leader(edges[j-1].a.id()),v=leader(edges[j-1].b.id());
   if(u!=v)par[u]=v;
   members.push_back(j);
 }
 for(int j:members){
   auto&v=leader(edges[j-1].a.id())==leader(e.a.id())?st:end;
   for(int i:res[j].path)v.push_back(i);
   for(int i:res[j].vias)for(int k=0;k<L;k++)v.push_back(i+k*S);
   addpad(edges[j-1].a,v);addpad(edges[j-1].b,v);
 }
 int xl=W,xr=0,yl=H,yr=0;int layers=0;
 stamp++;
 for(int i:end){
  dest[i]=stamp;xl=min(xl,i%W);xr=max(xr,i%W);yl=min(yl,i%S/W);yr=max(yr,i%S/W);layers|=1<<(i/S);
 }
 int bound=objective(res[t]);tag+=4;bq.reset();
 auto push=[&](int i,int g,int p){
   if(done[i]>tag||done[i]==tag&&dista[i]<=g||!ok(tr[i],n))return;
   int x=max({xl-i%W,i%W-xr,0}),y=max({yl-i%S/W,i%S/W-yr,0});
   int geo=10*max(x,y)+4*min(x,y);
   int h=geo+((layers>>(i/S))&1?0:vprice);
   if(g+h>=bound||block(i,n))return;
   dista[i]=g;pr[i]=p;done[i]=tag;bq.insert(g+h,i);
 };
 for(int i:st)push(i,0,-1);
 while(maxcount-->0){
   int i=bq.pop();if(i<0)return false;
   if(done[i]>tag)continue;
   done[i]=tag+1;int g=dista[i];
   if(dest[i]==stamp){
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
 init();templates();tasks();int last=id=edges.size();costpair();
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 for(int j=1;j<=6;j++)net[id+j]=2;for(int j=7;j<=10;j++)net[id+j]=j<=8?217:218;
 id+=10;loadstate(argv[1]);protectvip();set<int>fixed;
 stable_sort(todo.begin(),todo.end(),[](int x,int y){
   return objective(res[x])-200*edges[x-1].length>objective(res[y])-200*edges[y-1].length;});
 int via=0,red=0,upd=0;
 for(int t:todo){
   int n=net[t];auto&r=res[t];
   if(edges[t-1].length<0||r.path.empty()||n==2||n==217||n==218||n==200||n==250||n==259||n==258||n==482||fixed.count(t))continue;
   vprice=fast[n]?1350:1900;
   bool tree=by[n].size()>2&&!fast[n];
   if(!tree&&r.vias.size()<2)continue;
   remove_edge(t);Result alt,best;
   double win=0;
   for(int m=0;m<2;m++){
    alt=Result();
    bool good=tree?steiner(t,alt,m,1400000):singlesearch(t,alt,m+2,4000000);
    if(!good)continue;
    double gain=objective(r)-objective(alt);
    if(fast[n]){
      double skew=netmm(n)-netmm(mate[n]),change=mm(alt)-mm(r);
      gain+=(abs(skew)-abs(skew+change))*550;
      if(abs(skew+change)>max(2.0,abs(skew)+.65))gain=-1;
    }
    if(gain>win&&alt.vias.size()<=r.vias.size()){win=gain;best=move(alt);}
   }
   if(win>0){
     via+=int(r.vias.size())-int(best.vias.size());
     red+=objective(r)-objective(best);upd++;
     if(tree)for(int k=1;k<=last;k++)if(k!=t&&net[k]==n){
       for(int p:{best.path.front(),best.path.back()}){
         auto&z=res[k];
         if(find(z.path.begin(),z.path.end(),p)!=z.path.end()||find(z.vias.begin(),z.vias.end(),p%S)!=z.vias.end())fixed.insert(k);
       }
     }
     cerr<<clock()<<" "<<n<<" via "<<r.vias.size()<<" -> "<<best.vias.size()<<" mm "<<mm(r)<<" -> "<<mm(best)<<endl;
     r=move(best);mask(r);}
   place(t);
 }
 cerr<<clock()<<" fewer "<<via<<" gain "<<red<<" improved "<<upd<<endl;
 dump(argv[2]);
}
