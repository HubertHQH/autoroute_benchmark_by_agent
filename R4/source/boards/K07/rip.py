from pathlib import Path
a=Path('iter.cpp').read_text()
a=a.replace('void mark(short& a,int n){','''
struct Task{Pad a,b;double priority;vector<int> cover;string path;int rip=0;};
vector<Task> jobs(1);
struct Dyn{short id[12];int hist;};
Dyn dyn[N*L*4];int cur,pen;
int idx(short& a){return int(&a-(short*)m);}
void mark(short& a,int n){
 if(cur){
 int z=idx(a);auto& t=dyn[z];
 int id=n==-1?-cur:cur;
 for(short& q:t.id){if(q==id)return;if(!q){q=id;jobs[cur].cover.push_back(z);return;}}
 abort();
 }
''')
a=a.replace('int prevp[N*L]', '''
vector<int> victims;
int hit(short& a,int n,bool rip=false){
 Dyn& d=dyn[idx(a)];
 int cost=d.hist;
 for(short q:d.id){
 if(!q)break;
 int j=abs(q);
 if(q>0&&jobs[j].a.n==n)continue;
 if(!rip)return cost+pen+min(150,jobs[j].rip*11);
 victims.push_back(j);
 }
 return cost;
}
void removeJob(int j){
 auto &t=jobs[j];
 for(int i:t.cover){
 auto &d=dyn[i];int e=0;while(e<12&&d.id[e])e++;
 for(int k=0;k<e;k++)if(abs(d.id[k])==j){d.id[k]=d.id[e-1];d.id[e-1]=0;break;}
 }
 t.cover.clear();t.path.clear();t.rip++;
}
int prevp[N*L]''')
a=a.replace('struct Task{Pad a,b;double priority;};','').replace(' vector<Task> jobs;','')
a=a.replace('int count=0;','int count=0,goal=-1,mc=100000000;').replace('if(++count>(pl?4000:70000))break;','''if(pl&&via(i)){
 int val=c+5*hit(m[i%N].v[k],n);
 if(val<mc)goal=i,mc=val;
 }
 if(++count>(pl?2500:180000)&&goal<0)break;''').replace('if(pl?via(i):','if(pl?(c>=mc||count>=2500):').replace('vector<int> path;', 'if(pl)i=goal;vector<int> path;')
a=a.replace('for(int s=0;s+1<path.size();){','''
 victims.clear();
 for(int u=0;u<path.size();u++){
 int j=path[u];
 if(u+1<path.size()&&abs(j-path[u+1])>=N)hit(m[j%N].v[k],n,true);
 else hit(m[j].t[k],n,true);
 }
 sort(victims.begin(),victims.end());victims.erase(unique(victims.begin(),victims.end()),victims.end());
 for(int j:victims)removeJob(j);
 for(int s=0;s+1<path.size();){''')
a=a.replace('push(j,c+cost,i);','push(j,c+cost+hit(m[j].t[k],n),i);').replace('c+360,i','c+360+hit(m[i%N].v[k],n)*5,i')
a=a.replace('s.w=1.25','s.w=.87').replace('4.5});','1.5});')
a=a[:a.index(' memcpy(base')]+'''
 stable_sort(jobs.begin()+1,jobs.end(),[](auto&a,auto&b){return a.priority<b.priority;});
 int best=0;
 for(int r=0;r<40;r++){
 pen=r==0?100000:100+5*r;
 for(cur=1;cur<jobs.size();cur++){
 auto &t=jobs[cur];if(!t.path.empty())continue;
 out.str("");
 if(route(t.a,t.b)){t.path=out.str();if(t.path.empty())t.path=" ";}
 }
 int done=0;out.str("");lg.str("");
 for(int j=1;j<jobs.size();j++){
 auto&t=jobs[j];
 if(!t.path.empty()){done++;if(t.path!=" ")out<<t.path;}
 else lg<<t.a.n<<" "<<t.a.id<<" "<<t.b.id<<" "<<t.a.name<<endl;
 }
 printf("%d: %d/%zu\\n",r,done,jobs.size()-1);fflush(stdout);
 if(done>best){best=done;ofstream("routes.txt")<<out.str();ofstream("route.log")<<lg.str();}
 if(done==jobs.size()-1)break;
 }
}
'''
Path('router.cpp').write_text(a)
