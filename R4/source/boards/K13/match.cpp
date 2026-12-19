#include "swap.h"
// center-to-center copper spacing from the given six layer stackup
double zpos[]={0,1.575,.7,.875};
double distanceNet(int n){
 double l=0;
 for(int j:family[n]){
  auto&r=edges[j].r;l+=len(r);
  for(int i=1;i<r.size();i++)if(Z(r[i])!=Z(r[i-1]))l+=abs(zpos[Z(r[i])]-zpos[Z(r[i-1])]);
 }
 return l;
}
int countNet(int n){int v=0;for(int j:family[n])v+=vias(edges[j].r);return v;}
bool self[T];
vector<int>slist;
void clearSelf(){for(int i:slist)self[i]=false;slist.clear();}
void shield(int i,int k){
 for(int off:stencil[k][6].offsets[8])if(!self[i+off]){
  self[i+off]=true;slist.push_back(i+off);
 }
}
bool tuneOne(int n,double deficit){
 struct Option{double score,added;int j,l,rr;vector<int>v;};
 Option best={deficit,0,-1,0,0,{}};
 for(int j:family[n]){
  auto&e=edges[j];auto&r=e.r;int k=e.k;
  if(r.size()<38||e.d<3.5)continue;
  stamp<0>(e,-1);
  for(int m=1;m<r.size();m++){
   int dir0=dir(r[m]-r[m-1]);if(dir0==8)continue;
   int a=m-1;
   while(m+1<r.size()&&r[m+1]-r[m]==steps[dir0])m++;
   int b=m;if(b-a<30)continue;
   int room=b-a-12;
   clearSelf();
   for(int q=0;q<r.size();q++)if(q<a||q>b){
    shield(r[q],k);if(q&&Z(r[q-1])!=Z(r[q]))for(int i=r[q]%S;i<T;i+=S)shield(i,k);
   }
   double unit=(dir0&1)?sqrt(2.)*D:D,diagu=(dir0&1)?D:sqrt(2.)*D;
   // Use an octagonal bend with a wide opening. Spacing between opposing runs >= 1.4 mm.
   int amin=dir0%2?4:3;
   for(int up:{1,-1})for(int u=amin;u<=min(32,room/2);u++){
    int loss=(dir0%2?u:2*u);
    double gain=4*u*diagu-2*loss*unit;
    if(gain>deficit+.08)continue;
    for(int h=min((int)round((deficit-gain)/(2*unit)),int(3.45/unit-u*diagu*.707));h>=0;h-=h>3?3:1){
     if(h>0&&(h<6||u<5))continue;
     double plus=gain+2*h*unit;
     int flat=int(ceil(1.25/unit));
     int span=2*loss+flat;
     if(span>room)continue;
     double base=abs(plus-deficit)+.006*span+(h? .15:0);
     if(base>=best.score)continue;
     for(int t=a+6;t+span<=b-6;t+=3){
      int p0=r[t];
      if(mmy(p0)<56)continue;
      vector<int>v={p0};
      bool good=true;int close=0;
      auto walk=[&](int side,int count){
       if(!good)return;
       for(int c=0;c<count;c++){
        int i=v.back()+steps[(dir0+side*up+8)%8];
        if(!freepoint(n,k,i)||self[i]||mmy(i)<54.5){good=false;return;}
        if(!freepoint(n,max(k,5),i))close++;
        v.push_back(i);
       }
      };
      walk(1,u);walk(2,h);walk(1,u);walk(0,flat);walk(-1,u);walk(-2,h);walk(-1,u);
      if(!good||r[t+span]!=v.back())continue;
      double score=base+close*.003+.0002*min(abs(t-a),abs(t+span-b));
      if(score<best.score)best={score,plus,j,t,t+span,move(v)};
     }
    }
   }
  }
  stamp<0>(e,1);
 }
 clearSelf();
 if(best.j<0||best.added<.2)return false;
 Edge&e=edges[best.j];auto&r=e.r;stamp<0>(e,-1);
 r.erase(r.begin()+best.l,r.begin()+best.rr+1);r.insert(r.begin()+best.l,best.v.begin(),best.v.end());stamp<0>(e,1);
 return true;
}
int main(int argc,char**argv){
 start();load(argv[1]);fix166();
 for(int n:{24,26,28,30,32,34,129,131,133,136,138,140,4,6,86,88,90,92,125,146,148,152,154,191,193}){
  int m=n+1;
  if(countNet(n)!=countNet(m))continue;
  double diff=distanceNet(n)-distanceNet(m);
  if(abs(diff)<.22)continue;
  for(int t=0;t<2;t++){
   double d=distanceNet(n)-distanceNet(m);
   if(abs(d)<.22||!tuneOne(d>0?m:n,abs(d)))break;
  }
  cerr<<"pair "<<n<<" "<<m<<" mismatch "<<diff<<" to "<<distanceNet(n)-distanceNet(m)<<" time "<<clock()/1000.<<endl;
 }
 dump("routes.txt");return 0;
}
