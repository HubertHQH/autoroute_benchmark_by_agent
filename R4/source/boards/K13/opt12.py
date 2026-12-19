from pathlib import Path
p=Path("refine.cpp")
s=Path('refine010.cpp').read_text()
s=s.replace('int main(int argc','''int viaLocal(int j,int pass){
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
int main(int argc''')
s=s.replace('imp+=improve(j,rep,limit);','imp+=improve(j,rep,limit);imp+=viaLocal(j,rep);')
p.write_text(s)
