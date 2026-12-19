#include "swap.h"
// Widen only unbroken stretches with sufficient clearance. Leave the narrowed
// part at a pad or channel untouched. Re-stamp each completed net.
int main(int argc,char**argv){
 start();load(argv[1]);
 Edge t;t.a=P.size();t.b=t.a+1;t.n=2;
 Pad p{};p.n=2;p.l=3;p.i=pt(105.05,85.15);P.push_back(p);p.i=pt(114.4,82.2);P.push_back(p);
 hfactor=106;
 for(int k:{5,3,1,0})if(bidir(t,k,160000,-1,2700,66)){
  t.r=smooth(path,2,k,false);t.k=k;
  cerr<<"bridge "<<len(t.r)<<" vias "<<vias(t.r)<<" width "<<widths[k]<<endl;
  stamp<0>(t,1);edges.push_back(t);break;
 }
 vector<int>order;
 for(auto&pr:nets)if(!family[pr.first].empty())order.push_back(pr.first);
 vector<vector<Edge>>pieces(edges.size());
 auto weight=[](int n){return isdiff(n)?0:power(n)?1:wk(edges[family[n][0]].a)==5?2:3;};
 stable_sort(order.begin(),order.end(),[&](int a,int b){return weight(a)<weight(b);});
 for(int n:order){
  if(P[edges[family[n][0]].a].pl)continue;
  for(int j:family[n])stamp<0>(edges[j],-1);
  for(int j:family[n]){
   auto&e=edges[j];int ideal=wk(e.a);auto &r=e.r;
   if(r.size()<2||e.k>=ideal){pieces[j].push_back(e);continue;}
   if(!isdiff(n)&&!power(n)&&ideal<5&&ideal!=3){pieces[j].push_back(e);continue;}
   vector<int>width(r.size(),e.k);
   for(int kw=ideal;kw>e.k;kw--){
    if(kw!=ideal&&(isdiff(n)||kw!=5&&kw!=6&&kw!=1))continue;
    for(int a=0;a<r.size();){
     if(width[a]!=e.k||!freepoint(n,kw,r[a])){a++;continue;}
     int b=a+1;
     while(b<r.size()&&width[b]==e.k&&freepoint(n,kw,r[b]))b++;
     int minrun=isdiff(n)?65:ideal>=5?20:45;
     int l=a,h=b-1;if(a>0)l+=2;if(b<r.size())h-=2;
     if((l==0&&b==r.size())||h-l>=minrun){
      if(l&&Z(r[l])!=Z(r[l-1]))l++;
      if(h+1<r.size()&&Z(r[h])!=Z(r[h+1]))h--;
      for(int p=l;p<=h;p++)width[p]=kw;
     }
     a=b;
    }
   }
   int a=0;
   for(int i=1;i<r.size();i++){
    int w=min(width[i-1],width[i]);
    if(i+1==r.size()||w!=min(width[i],width[i+1])){
     Edge u;u.k=w;u.n=e.n;u.r.assign(r.begin()+a,r.begin()+i+1);
     pieces[j].push_back(move(u));a=i;
    }
   }
  }
  for(int j:family[n])for(auto&u:pieces[j])stamp<0>(u,1);
 }
 vector<Edge>rev;
 double gain=0;
 for(int j=0;j<edges.size();j++){
  auto&e=edges[j];
  if(pieces[j].empty())rev.push_back(e);
  else for(auto&u:pieces[j]){
   if(u.k>e.k)gain+=len(u.r);
   rev.push_back(u);
  }
 }
 edges=move(rev);cerr<<"mm widened "<<gain<<endl;
 dump("routes.txt");return 0;
}
