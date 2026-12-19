#define main earlier_main
#include "polish.cpp"
#undef main
// Single-net trial with displaced neighbours put back under hard constraints
int numvia(){
 int v=0;
 for(int n:ns)v+=nets[n].vias.size();
 return v;
}
double value(Net& net){
 double L=0;int count=0,old=-1,prev=-1,hooks=0;
 for(auto [a,b,t]:net.lines){
  if(t!=V){
   double len=hypot(X(a)-X(b),Y(a)-Y(b));
   L+=len;
   count++;
   if(len<.13)L+=.12;
   if(old==a&&prev>=0&&prev/N==old/N){
    int dot=(old%W-prev%W)*(b%W-old%W)+(old%N/W-prev%N/W)*(b%N/W-old%N/W);
    if(dot==0)hooks++;if(dot<0)hooks+=3;
   }
  }
  old=b;prev=a;
 }
 return L+.23*count+.45*hooks+net.vias.size()*(plane(net.n)?1.8:5.3);
}
double val(){
 double v=0;
 for(int n:ns)v+=value(nets[n]);
 return v;
}
int main(int argc,char**argv){
 auto start=chrono::steady_clock::now();init();load(argv[1]);
 mt19937 rng(509);
 int passes=argc>2?atoi(argv[2]):4;
 for(int r=0;r<passes;r++){
  vector<int> list=ns;shuffle(list.begin(),list.end(),rng);
  for(int n:list){
   if(plane(n)||n==41||n==39||n==51||n==53)continue;
   Net& base=nets[n];
   if(base.vias.empty()&&base.lines.size()<5)continue;
   hard=false;factor=r%2==0?106:115;turn=42+rng()%28;vc=940+190*(r%3);
   penalty=r%4==0?18:r%4==1?7:r%4==2?33:55;
   int before=numvia();double sc=val();
   variant=1+r%base.pads.size();
   auto orig=base; base.stamp(-1);route(base);base.stamp(1);
   if(base.misses||value(base)>=value(orig)-.02){
    base.stamp(-1);base=move(orig);base.stamp(1);continue;
   }
   vector<int> blockers;
   for(int k:ns)if(k!=n){
    auto& nb=nets[k];nb.stamp(-1);
    if(nb.conflicts(false))blockers.push_back(k);
    nb.stamp(1);
   }
   shuffle(blockers.begin(),blockers.end(),rng);
   hard=true;factor=109;turn=52;vc=800;
   bool ok=blockers.size()<=5;vector<Net> backup;
   if(ok)for(int k:blockers){
    auto &nb=nets[k];
    backup.push_back(nb);nb.stamp(-1);double best=100000;
    Net winner;
    for(int attempt=0;attempt<3;attempt++){
     variant=attempt?1+rng()%nb.pads.size():0;
     planeVia=attempt?335:280;
     route(nb);
     if(!nb.misses&&value(nb)<best){
      winner=nb;best=value(nb);
      if(best<=value(backup.back())+.3)break;
     }
    }
    if(best>=100000){ok=false;break;}
    nb=move(winner);
    if((k==39||k==41||k==51||k==53||k==29)&&nb.vias.size())ok=false;
    nb.stamp(1);
    if(!ok)break;
   }
   if(ok&&val()<sc-.01&&numvia()<=before){
    cerr<<r<<" accept "<<n<<" improvement "<<sc-val()<<" vias "<<numvia()<<" moved";
    for(int k:blockers)cerr<<" "<<k;cerr<<"\n";
    save("out");
   }else{
    base.stamp(-1);base=move(orig);base.stamp(1);
    for(auto &b:backup){
     auto &nb=nets[b.n];
     if(nb.misses==0)nb.stamp(-1);
     nb=move(b);nb.stamp(1);
    }
   }
  }
  for(int k:ns){
   auto &nb=nets[k];nb.stamp(-1);
   if(nb.conflicts(false))cerr<<"BUG "<<k<<"\n";nb.stamp(1);
  }
  cerr<<"round "<<r<<" score "<<val()<<" vias "<<numvia()<<" sec "<<chrono::duration<double>(chrono::steady_clock::now()-start).count()<<"\n";
 }
 save("out");
}
