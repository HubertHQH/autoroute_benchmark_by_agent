#include<map>
int mate[2000];bool fast[2000];
double mm(Result&r){
 double len=0;int prev=-1;
 for(int x:r.path){
  if(prev>=0&&prev/S==x/S){int d=abs(x-prev);
    len+=d==1||d==W?.05:.0707106781;}
  prev=x;
 }
 return len;
}
void costpair(){
 map<string,int> names;
 for(int n=1;n<1500;n++)if(by[n].size()>=2)names[by[n][0].name]=n;
 for(auto item:names){
   string nm=item.first;int n=item.second;
   if(nm.size()>=2&&nm.substr(nm.size()-2)=="_P"){
    nm.back()='N';if(names.count(nm)){
     int m=names[nm];mate[n]=m;mate[m]=n;fast[n]=fast[m]=true;
    }
   }
 }
}
double netmm(int n){double c=0;for(int j=1;j<=id;j++)if(net[j]==n)c+=mm(res[j]);return c;}
void protectvip(){
 ifstream f("clk");string line;
 while(getline(f,line)){
  istringstream s(line);int n;string l;double x,y,u,v;
  s>>n>>l>>x>>y;if(l!="5")continue;
  s>>u>>v;
  for(int j=0;j<=ceil(hypot(u-x,v-y)*40);j++){
    double t=j/ceil(hypot(u-x,v-y)*40);int i=pos(x+(u-x)*t,y+(v-y)*t);
    for(int a=-10;a<=10;a++)for(int b=-10;b<=10;b++)if(a*a+b*b<90)vi[i+a*W+b]=-1;
  }
 }
}
int main(int argc,char**argv){
 init();templates();tasks();int last=id=edges.size();string prefix=argv[2];costpair();
 vector<int> todo;
 for(int t=1;t<=id;t++)net[t]=edges[t-1].a.n,todo.push_back(t);
 for(int j=1;j<=6;j++)net[id+j]=2;for(int j=7;j<=10;j++)net[id+j]=j<=8?217:218;
 id+=10;loadstate(argv[1]);protectvip();
 for(int pass=0;pass<atoi(argv[3]);pass++){
   int via=0,score=0,upd=0;
   shuffle(todo.begin(),todo.end(),rng);
   for(int t:todo){
     int n=net[t];auto&r=res[t];
     if(edges[t-1].length<0||r.path.empty()||n==2||n==217||n==218)continue;
     if(pass>1&&r.vias.size()==0&&mm(r)<8)continue;
     vprice=fast[n]?1320:2200;
     int limit=pass<2?1350000:750000;
     remove_edge(t);Result alt;
     int mode=pass<2?pass+2:pass%2;
     if(singlesearch(t,alt,mode,limit)){
       double gain=objective(r)-objective(alt);
       if(fast[n]){
         double skew=netmm(n)-netmm(mate[n]),change=mm(alt)-mm(r);
         gain+=(abs(skew)-abs(skew+change))*520;
         if(abs(skew+change)>max(2.0,abs(skew)+.65))gain=-1;
       }
       if(gain>0&&alt.vias.size()<=r.vias.size()){
        r=move(alt);mask(r);upd++;}
     }
     place(t);
   }
   for(int t=1;t<=id;t++){
    auto&r=res[t];via+=r.vias.size();if(!r.path.empty())score+=objective(r);
   }
   cerr<<clock()<<" pass "<<pass<<" via "<<via<<" score "<<score<<" improved "<<upd<<endl;
   dump(prefix+to_string(pass));
 }
}
