from pathlib import Path
s=Path('deep.cpp').read_text().replace('load("fn5");','load("dp4");').replace('"br.bridge","extra.bridge","newbr.bridge"','"p14_0.bridge","p14_1.bridge"')
s=s.replace("int netcost(Net&t,vector<int>&v){",'''int goal;
int netcost(Net&t,vector<int>&v){''')
s=s.replace('res+=dist(v[i-1],v[i]);','res+=dist(v[i-1],v[i])==14?14142:10000;').replace('res+=abs(depth','res+=1000*abs(depth').replace('return res;','return (res+500)/1000;')
s=s[:s.index(' int old=0,other')]+''' int err=abs(lengthcost(v)-goal);
 s+=err*6+max(0,err-100)*7;
''' +s[s.index(' for(int p:v)if(pref'):]
s=s.replace('int s=scorepath(v,t.pair);','int s=scorepath(v,t.pair);').replace('return s+nv(v)*420;', 'return s+nv(v)*900;')
s=s.replace('bool diff=t.pair;', '''bool diff=t.pair;
 goal=0;
 if(diff){
   for(auto&u:o.edges)goal+=lengthcost(u.path);
   for(auto&u:t.edges)if(&u!=&e)goal-=lengthcost(u.path);
   if(goal<0)goal=lengthcost(v);
 }''')
s=s.replace('if(diff&&t.edges.size()==1&&nets[t.pair].edges.size()==1){\n   int goal=lengthcost(nets[t.pair].edges[0].path);','if(diff){')
s=s.replace('if(abs(goal-lengthcost(alt))>abs(goal-lengthcost(v))+60)return;', '''if(abs(goal-lengthcost(alt))>abs(goal-lengthcost(v))+20)return;
   if(lengthcost(alt)>lengthcost(v)+480)return;''')
s=s.replace('weight=round%3==0?11:round%3==1?13:10;','weight=9+rng()%6;').replace('viaFee=round%3==0?1050:round%3==1?1900:750;', 'viaFee=diff?500+rng()%1000:1450+rng()%1150;')
s=s.replace('if(nv(v)>1||diff)attempt(0,v.size()-1,round%3==2?490000:275000);','''if(nv(v)>1||diff)attempt(0,v.size()-1,350000);
 if(diff&&v.size()>100&&abs(goal-lengthcost(v))>150){
   for(int k=0;k<3;k++){
    weight=10+rng()%9;viaFee=500+rng()%640;
    int l=rng()%(v.size()/3),r=v.size()-1-rng()%(v.size()/3);
    attempt(k%3==0?0:l,k%3==1?v.size()-1:r,65000);
   }
 }''')
s=s.replace('if(v.size()>120)', 'if(v.size()>120)').replace('30+rng()%45','40+rng()%65').replace('58+rng()%90','65+rng()%155')
s=s.replace("attempt(l,r,33000)","attempt(l,r,50000)").replace("attempt(l,r,18000)","attempt(l,r,34000)")
s=s.replace('auto orig=t.edges;','auto orig=t.edges;')
Path('match.cpp').write_text(s)
