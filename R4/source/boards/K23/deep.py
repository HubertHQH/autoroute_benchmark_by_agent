from pathlib import Path
s=Path('fine.cpp').read_text()
s=s[:s.index('int netcost')]+r'''
int lengthcost(const vector<int>&v){
 static int depth[]={0,47,143,190,110,80};
 int res=0;
 for(int i=1;i<v.size();i++)if(v[i]>=V&&i+1<v.size())res+=abs(depth[z(v[i+1])]-depth[z(v[i-1])]);else if(v[i]<V&&v[i-1]<V)res+=dist(v[i-1],v[i]);
 return res;
}
int netcost(Net&t,vector<int>&v){
 int s=scorepath(v,t.pair);
 if(!t.pair)return s+nv(v)*420;
 int old=0,other=0;
 for(auto&e:t.edges)old+=lengthcost(e.path);
 for(auto&e:nets[t.pair].edges)other+=lengthcost(e.path);
 if(t.edges.size()==1&&nets[t.pair].edges.size()==1){
   auto&b=nets[t.pair].edges.front().path;
   s+=abs(lengthcost(v)-lengthcost(b))*6+200*abs(nv(v)-nv(b));
 }
 for(int p:v)if(pref[p])s-=4;
 return s;
}
''' + s[s.index('bool valid('):]
s=s.replace('load("fixed")','load("fn5")')
s=s.replace('viaFee=round%2==0?870:1300;', 'viaFee=round%3==0?1050:round%3==1?1900:750;')
s=s.replace('weight=round%3==0?13:round%3==1?16:11;', 'weight=round%3==0?11:round%3==1?13:10;')
s=s.replace('bond=diff?6:0;', 'bond=diff?8:0;')
s=s.replace('if(v.size()>30)attempt(0,v.size()-1,40000);','''if(nv(v)>1||diff)attempt(0,v.size()-1,round%3==2?490000:275000);''')
s=s.replace('if(diff&&nv(alt)>nv(v))return;','''if(nv(alt)>nv(v))return;
  if(!diff&&lengthcost(alt)>lengthcost(v)*1.10+280)return;
  if(diff&&t.edges.size()==1&&nets[t.pair].edges.size()==1){
   int goal=lengthcost(nets[t.pair].edges[0].path);
   if(abs(goal-lengthcost(alt))>abs(goal-lengthcost(v))+60)return;
  }''')
s=s.replace('if(step%','if(step%')
s=s.replace('if(v.size()<4||e.j<0)return 0;', 'if(v.size()<4||e.j<0||v.size()<160&&nv(v)<2&&!t.pair)return 0;')
s=s.replace('if(!plane(n)&&n!=310', 'if(!plane(n)&&n!=761&&n!=766&&n!=310')
s=s.replace('#include "loader.h"',Path('loader.h').read_text().replace('load("fixed")','load("fn5")').replace('"extra.bridge"','"extra.bridge","newbr.bridge"'))
s=s.replace('if(round%2==0&&v.size()>60)','if(v.size()>120)').replace('attempt(i,r,3000)','attempt(i,r,8400)')
s=s.replace('attempt(l,r,11000)','attempt(l,r,33000)').replace('attempt(l,r,8000)','attempt(l,r,18000)')
s=s.replace('if(netcost(t,alt)>=netcost(t,v))return;', 'if(netcost(t,alt)>=netcost(t,v))return;')
Path('deep.cpp').write_text(s)
