#define main oldcoupled
#include "coupled.cpp"
#undef main
int quality(const vector<int>&r,int k,const Edge&e,bool pair=false){
 int val=scorePath(r,2700,76);
 int down=wk(e.a)-k;
 if(power(e.n)||isdiff(e.n))val+=down*int(350+r.size()*2.5);
 else val+=down*int(55+r.size()*.5);
 if(pair)for(int i:r)val+=nearP[i]?nearP[i]*2:14;
 return val;
}
int signum(int a){return (a>0)-(a<0);}
bool freepoint(int n,int k,int i){return legal(obs[k][i],n)&&hit[k][i]==0;}
bool freepath(const vector<int>&r,int n,int k){
 for(int i:r)if(!freepoint(n,k,i))return false;
 return true;
}
vector<int>smooth(vector<int> r,int n,int k,bool pair){
 if(r.size()<3)return r;
 auto score=[&](const vector<int>&r){
  int s=scorePath(r,2200,76);
  int d=8;
  for(int m=1;m<r.size();m++){
   int t=dir(r[m]-r[m-1]);if(t<8&&d<8&&min(abs(t-d),8-abs(t-d))>=2)s+=188;
   if(pair)s+=nearP[r[m]]?nearP[r[m]]:12;d=t;
  }
  return s;
 };
 int best=score(r);
 for(int rev=0;rev<2;rev++){
  reverse(r.begin(),r.end());
  for(int pass=0;pass<2;pass++){
   vector<int>corners={0};
   for(int a=1;a+1<r.size();a++)if(r[a+1]+r[a-1]!=2*r[a])corners.push_back(a);
   corners.push_back(r.size()-1);
   bool better=false;
   for(int b=0;b+1<corners.size()&&!better;b++){
    int i=corners[b];
    int stop=b+1;
    while(stop+1<corners.size()&&Z(r[corners[stop+1]])==Z(r[i])&&Z(r[corners[stop]])==Z(r[i]))stop++;
    for(int j=stop;j>b&&!better;j--){
     int l=corners[j];if(Z(r[l])!=Z(r[i]))continue;
     int dx=X(r[l])-X(r[i]),dy=Y(r[l])-Y(r[i]);
     int minor=min(abs(dx),abs(dy)),maj=max(abs(dx),abs(dy));
     int ds=signum(dx)+W*signum(dy),ax=abs(dx)>abs(dy)?signum(dx):W*signum(dy);
     for(int t=0;t<2;t++){
      vector<int>v(r.begin(),r.begin()+i+1);
      bool ok=true;
      for(int h=0;h<maj;h++){
       int f=v.back()+((t?h>=maj-minor:h<minor)?ds:ax);
       if(!freepoint(n,k,f)){ok=false;break;}
       v.push_back(f);
      }
      if(!ok)continue;
      v.insert(v.end(),r.begin()+l+1,r.end());
      int s=score(v);if(s<best){best=s;r=move(v);better=true;break;}
     }
    }
   }
   if(!better)break;
  }
 }
 return r;
}
int improve(int j,int pass,int limit){
 Edge &e=edges[j];if(e.b<0||e.r.empty())return 0;
 int n=e.n,w=wk(e.a),k=e.k;
 bool pair=isdiff(n);
 int vi=abs((P[e.a].l&P[e.b].l)==0);
 if(pair){
  int m=-1;double bd=8;
  for(int b:family[other(n)]){
   auto &u=edges[b];if(u.r.empty())continue;
   auto d=[](int a,int b){return dist(P[a].i,P[b].i);};
   double fit=min(d(u.a,e.a)+d(u.b,e.b),d(u.a,e.b)+d(u.b,e.a));
   if(fit<bd){m=b;bd=fit;}
  }
  if(m>=0)paint(edges[m]);else pair=false;
 }
 stamp<0>(e,-1);mynet(n,-1,j);
 vector<int>r=e.r;
 int best=quality(r,k,e,pair),old=best;
 for(int i=w;i>k;i--)if(freepath(r,n,i)){k=i;best=quality(r,k,e,pair);break;}
 auto test=[&](vector<int> v,int kw){
  if(v.empty())return;
  int s=quality(v,kw,e,pair);
  if(s<best){r=move(v);k=kw;best=s;}
 };
 paired=pair;
 hfactor=pass%3==0?110:pass%3==1?126:146;
 if(vias(r)>vi||len(r)>e.d*1.09+1||k<w||r.size()>30&&scorePath(r,0,76)>len(r)*200+375){
  int via=pass%3==0?2230:pass%3==1?3580:1290;
  if(k<w&&bidir(e,w,limit/2,-1,via,60))test(path,w);
  if((vias(r)>vi||k<w||len(r)>e.d*1.05||!pass)&&bidir(e,k,limit,-1,via,70))test(path,k);
  if(k>0&&!power(n)&&!pair&&vias(r)>vi&&bidir(e,0,limit,-1,via,75))test(path,0);
 }
 paired=false;
 r=smooth(r,n,k,pair);
 mynet(n,1,j);
 e.r=move(r);e.k=k;stamp<0>(e,1);
 return old-best;
}
int viaLocal(int j,int pass){
 auto&e=edges[j];auto&r=e.r;
 if(e.b<0||r.empty()||vias(r)<2||power(e.n))return 0;
 if(isdiff(e.n)&&vias(r)<=2&&e.k==wk(e.a))return 0;
 auto old=quality(r,e.k,e);
 int k=e.k;
 stamp<0>(e,-1);mynet(e.n,-1,j);
 vector<int>last=r;
 int best=old;
 for(int rep=0;rep<3;rep++){
  vector<int>v;
  for(int a=1;a<r.size();a++)if(Z(r[a-1])!=Z(r[a]))v.push_back(a);
  if(v.size()<2)break;
  bool changed=false;
  for(int u=0;u+1<v.size();u++){
   for(int b=u+1;b<min((int)v.size(),u+4);b++){
    int a0=u?v[u-1]:0,a1=b+1==v.size()?(int)r.size()-1:v[b+1]-1;
    int shift=pass%2?95:27;
    int l=max(a0,v[u]-1-shift),rr=min(a1,v[b]+shift);
    if(rr-l>1200&&b>u+1)continue;
    bool same=Z(r[l])==Z(r[rr]);
    hfactor=pass%2?124:112;
    if(subsection(e,l,rr,k,pass%2?49000:18000,same?1000000:2250,61)){
     int sc=quality(path,k,e);
     if(sc<best&&vias(path)<vias(r)){
      last=path;best=sc;changed=true;
     }
    }
   }
  }
  if(!changed)break;
  r=last;
 }
 mynet(e.n,1,j);stamp<0>(e,1);
 return old-best;
}
int refineMain(int argc,char**argv){
 start();load(argv[1]);int passes=atoi(argv[2]),limit=atoi(argv[3]);mt19937 gen(128);
 for(int rep=0;rep<passes;rep++){
  vector<int> q;for(int j=0;j<edges.size();j++)if(edges[j].b>=0)q.push_back(j);
  shuffle(q.begin(),q.end(),gen);
  int done=0,imp=0;
  for(int j:q){
   imp+=improve(j,rep,limit);imp+=viaLocal(j,rep);
   if(++done%100==0)cerr<<"improved "<<done<<" score "<<imp<<" time "<<clock()/1000.<<endl;
  }
  dump("routes.txt");
 }
return 0;
}
