int parent[V];
int root(int i){
 int a=i;while(parent[a]>=0)a=parent[a];
 while(i!=a){int p=parent[i];parent[i]=a;i=p;}
 return a;
}
void use(int i){if(!parent[i])parent[i]=-1;}
void join(int i,int j){
 use(i);use(j);i=root(i);j=root(j);
 if(i==j)return;
 if(parent[i]>parent[j])swap(i,j);
 parent[i]+=parent[j];parent[j]=i;
}
void markvia(int j){
 for(int z:circles[7])vban[j+z]=stamp;
 vowned[j]=stamp;
 for(int l=1;l<4;l++)join(j,j+N*l);
}
vector<int> pts;
void markpath(Task&t){
 int last=-1;
 for(int i:t.path){
 use(i);pts.push_back(i);
 if(last>=0)join(i,last);
 last=i;
 }
 for(int j:t.via)markvia(j);
}
bool soft=false;
void bridge(int n,int layer){
 ++stamp;pts.clear();
 memset(parent,0,sizeof(parent));
 paintnet(n,-1);
 if(soft){
 memset(fixedpin,0,sizeof(fixedpin));
 for(auto&t:tasks)if(plane(t.n)&&t.n!=n)for(int j:t.occ)fixedpin[j]=1;
 }
 auto free=[&](int i){return (!blk[i]||blk[i]==n)&&!cell[i].cnt;};
 for(int i=N*layer;i<N*(layer+1);i++)if(free(i)){
 use(i);
 for(int d:{-1,-W,-W-1,-W+1})if(parent[i+d])join(i,i+d);
 }
 for(int a:nets[n]){
 auto &p=P[a];
 int l=p.l==8?3:0;
 int j=p.i()+N*l;
 if(p.l==15)for(int k=1;k<4;k++)join(j,j+k*N);
 use(j);pts.push_back(j);
 }
 for(int k:group[n])markpath(tasks[k]);
 map<int,vi> components;
 for(int i:pts)components[root(i)];
 for(int i=0;i<V;i++)if(parent[i]){
 int a=root(i);
 if(components.count(a))components[a].push_back(i);
 }
 cout<<"plane "<<n<<" "<<components.size()<<" components"<<endl;
 vector<pair<int,int>> order;
 for(auto &[k,s]:components)order.emplace_back((int)s.size(),k);
 sort(order.begin(),order.end());
 auto startsize=tasks.size();
 map<int,int> leaders;
 for(auto [size,id]:order)leaders[id]=id;
 int left=components.size();
 for(auto [size,id]:order){
 if(left<2)break;
 int r=root(id);
 if(leaders[r]!=id)continue;
 Bucket pq;
 it++;
 auto add=[&](int i,int g,int p){
 auto&c=st[i];
 if(soft){
 if((blk[i]&&blk[i]!=n)||fixedpin[i])return;
 if(cell[i].cnt)g+=140;
 }else if(!free(i))return;
 if(c.t==it&&c.g<=g)return;
 c={g,p,it};pq.push({g,g,i});
 };
 for(int i:components[id])add(i,0,-1);
 int end=-1,lim=600000;
 while(!pq.empty()&&lim--){
 auto [f,g,i]=pq.top();pq.pop();
 auto&c=st[i];if(c.g!=g)continue;
 c.g=-1;
 if(parent[i]&&root(i)!=r&&leaders.count(root(i))){end=i;break;}
 int l=L(i),j=i%N;
 if((!vb[j]||vb[j]==n)&&(!cell[j+V].cnt||(soft&&!fixedpin[j+V]))&&vban[j]!=stamp){
 for(int z=0;z<4;z++)if(z!=l)add(j+N*z,g+570+(cell[j+V].cnt?1500:0),i);
 }
 if(!soft&&c.par<0&&l==layer)continue;
 for(int d=0;d<8;d++){
 int dd=dirs[d];
 add(i+dd,g+(d>=4?14:10)+(l==1&&n!=191?12:0)+(c.par>=0&&i-c.par!=dd?28:0),i);
 }
 }
 if(end<0){
 cout<<"blocked "<<size<<" "<<xx(id)<<","<<yy(id)<<endl;
 continue;
 }
 Task t{n,-1,--extraId,0.};
 for(int i=end;i>=0;i=st[i].par)t.path.push_back(i);
 build(t);
 int to=leaders[root(end)];
 cout<<"bridge "<<size<<"->"<<components[to].size()<<" "<<xx(t.path.front())<<","<<yy(t.path.front())<<" to "<<xx(t.path.back())<<","<<yy(t.path.back())<<" length "<<t.path.size()<<" v "<<t.via.size()<<endl;
 for(int i:t.path)if(parent[i]&&root(i)!=r&&root(i)!=root(end)){
 int nn=root(i);
 if(leaders.count(nn)){
 int h=leaders[nn];
 components[to].insert(components[to].end(),components[h].begin(),components[h].end());
 leaders.erase(nn);left--;
 }
 }
 leaders.erase(r);leaders.erase(root(end));
 markpath(t);leaders[root(end)]=to;
 components[to].insert(components[to].end(),components[id].begin(),components[id].end());
 components[to].insert(components[to].end(),t.path.begin(),t.path.end());
 for(int j:t.via)for(int l=0;l<4;l++)components[to].push_back(j+l*N);
 tasks.push_back(move(t));group[n].push_back(tasks.size()-1);
 left--;
 }
 cout<<"remain "<<left<<" new "<<tasks.size()-startsize<<endl;
 paintnet(n,1);
}
void joinplanes(){
 check(false);
 bridge(2,2);bridge(191,1);bridge(2,2);bridge(191,1);check(false);
 output(label+".txt");
}

