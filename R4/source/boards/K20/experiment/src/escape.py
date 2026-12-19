s=open('lc.h').read()
s=s.replace('inline int charge(int u){return (occ[u].cnt?penalty:0)+occ[u].hist*histfactor/10;}', '''bool flex=false;
inline int charge(int u){
 int c=occ[u].cnt;
 if(c>=500)return 25000;
 if(!c)return 0;
 if(flex)return u>=N?penalty*(4+min(50,c))/11:penalty*(5+min(9,c))/9;
 return penalty;
}
struct Bucket{
 vector<pair<int,int>> buf[65536];int lo=65536;vector<int>used;
 void add(int u,int w,int f){
 int a=min(65535,f/4);
 if(buf[a].empty())used.push_back(a);
 buf[a].emplace_back(u,w);lo=min(lo,a);
 }
 bool empty(){while(lo<65536&&buf[lo].empty())lo++;return lo==65536;}
 auto pop(){auto r=buf[lo].back();buf[lo].pop_back();return r;}
 void reset(){for(int a:used)buf[a].clear();used.clear();lo=65536;}
}bucket[2];''')
s=s.replace('q[k].push({h+c,u,c});','bucket[k].add(u,c,h+c);').replace('if(q[k].empty())break;','if(bucket[k].empty())break;').replace('auto [f,u,c]=q[k].top();q[k].pop();','auto [u,c]=bucket[k].pop();').replace('expd+=seen.size();','bucket[0].reset();bucket[1].reset();expd+=seen.size();')
s=s.replace('if((!via[p]','if((!via[p]').replace('if(valid(v,n)&&(!hard||!occ[v].cnt)&&add(k,v,cost+charge(v),u))','if(valid(v,n)&&(!hard||!occ[v].cnt)&&add(k,v,cost+charge(v),u))')
open('fast.h','w').write(s)
s=open('local.cpp').read().replace('lc.h','fast.h')
open('flocal.h','w').write(s)
s=open('recursive.cpp').read().replace('local.cpp','flocal.h')
s=s.replace('if(cand.empty()||(!strict&&true)){','''if(big>=3){
  flex=true;
  mode=(t.j>=0&&abs(A[t.j].x-143)+abs(A[t.j].y-60)<abs(A[t.i].x-143)+abs(A[t.i].y-60))?2:1;
  hfactor=11+rng()%3;turnCost=12;cap=750000;
  penalty=160+rng()%160;
  cand=search(t);if(!safe(cand))cand.clear();
  flex=false;
 }
 if(cand.empty()||(!strict&&big<3)){''')
s=s.replace('lockjob[i]=1;', 'lockjob[i]=1;stamp(T[i],600);').replace('lockjob[i]=0;', 'stamp(T[i],-600);lockjob[i]=0;')
s=s.replace('layerfee[1]=iter%3==0?4:1;viaCost=iter%3==0?350:260;', 'layerfee[1]=iter%3;viaCost=200+rng()%140;')
s=s.replace('steps=20;', 'steps=24;').replace('solve(i,{},3','solve(i,{},4')
open('escape.cpp','w').write(s)
