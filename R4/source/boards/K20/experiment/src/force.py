s=open('deep.cpp').read()
s=s.replace('#include "flocal.h"', '#include "flocal.h"\n'+open('lead.cpp').read().split('\n',1)[1].split('int main')[0])
s=s[:s.index('int main(')]+'''
map<int,Path>prefix;
void force(int m,Path p){
 if(!p.size())abort();
 auto &t=T[m];put(m,{});
 auto c=t.p;p.back()=p[p.size()-2]%S+S;
 t.p=p;auto v=clashes(m);t.p={};cerr<<"clear: ";for(int i:v){cerr<<i<<"("<<T[i].n<<") ";put(i,{});}cerr<<endl;
 if(t.j<0){put(m,p);return;}
 prefix[m]=p;
 A[t.i].m=3;A[t.i].p=p.back()%S;
}
void saveall(string tag){
 vector<Job>bak=T;
 for(auto &[i,p]:prefix){
 auto &v=T[i].p;if(!v.size())continue;
 Path q=p;q.pop_back();
 if(q.back()==v.front())q.pop_back();
 q.insert(q.end(),v.begin(),v.end());v=move(q);}
 dump(tag);T=move(bak);
}
int main(int argc,char**argv){
 setup();masks();string tag=argv[1];int iters=atoi(argv[2]);readall(argv[3],true);debugf.open(tag+".trace");
 if(argc>4)rng.seed(atoi(argv[4]));
 force(514,lead(514,137.654,58.102));
 put(685,{});
 force(1271,lead(1271,139.274,58.102));
 force(1264,lead(1264,138.788,59.074));
 force(1276,lead(1276,139.436,59.074));
 int best=1504;
 layerfee[1]=1;viaCost=295;
 for(iter=0;iter<iters;iter++){
 vector<int>list;for(int i=0;i<T.size();i++)if(!T[i].p.size()&&i!=1182)list.push_back(i);
 shuffle(list.begin(),list.end(),rng);int acc=0,sol=0,ct=0;expd=0;
 layerfee[1]=iter%3;viaCost=120+rng()%210;
 for(int i:list){
 steps=42;changes.clear();int allow=iter%5==3?2:1;
 if(iter==0){
 Path p=solvepath(i,{},true,3);if(p.size())put(i,p);
 }else if(solve(i,{},5,allow,true)){if(allow)sol++;else acc++;}
 }
 cerr<<iter<<" bump "<<acc<<" solved "<<sol<<" exp "<<expd;
 int cur=score(tag,false);debugf.flush();
 if(cur<=best){saveall(tag);best=cur;}
 cerr<<" time "<<clock()/1000.<<endl;
 if(cur<=1)break;
 }
}
'''
open('force.cpp','w').write(s)
