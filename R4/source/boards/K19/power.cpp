#define main mloc
#include "local.cpp"
#undef main
#include <unordered_map>
Path clean(const Path& path){
 unordered_map<int,int> m;Path p;
 for(int k:path){
 auto it=m.find(k);if(it!=m.end()){
 int i=it->second;
 while(p.size()>i+1){m.erase(p.back());p.pop_back();}
 }else{m[k]=p.size();p.push_back(k);}
 }
 return p;
}
int flood[L];
int islands(double margin=0){
 for(int k=0;k<L;k++){
 auto &p=cell[k+L*2];
 flood[k]=(p.obs&&p.obs!=203)|| p.cnt||k/W>1541 ? -1:0;
 }
 for(auto&e:edges)if(e.net()!=203)
 for(int k:e.path)if(k>=2*L){
 double radius=(k>=V?7.:4.)+margin;
 int xy=k%L;
 for(int j=-8;j<=8;j++)for(int i=-8;i<=8;i++)if(i*i+j*j<radius*radius)flood[xy+i+j*W]=-1;
 }
 vector<int> todo;int area=0,id=0,best=-1;
 for(int k=0;k<L;k++)if(flood[k]==0){
 id++;todo.clear();todo.push_back(k);flood[k]=id;
 for(int i=0;i<todo.size();i++){
 int u=todo[i];
 for(int d:{1,-1,W,-W})if(!flood[u+d])flood[u+d]=id,todo.push_back(u+d);
 }
 if(todo.size()>area){area=todo.size();best=id;}
 }
 printf("plane area %d components %d main %d\n",area,id,best);
 for(int i:groups[203])if(pads[i].l==3&&flood[pads[i].pos()]!=best)printf("pth %d island %d\n",i,flood[pads[i].pos()]);
 return best;
}
int repair(double margin,bool act){
 auto &v=same[203];
 for(int i:v)occupy(edges[i].path,-1);
 int best=islands(margin),count=0;
 for(int i:v){
 auto &e=edges[i];auto &p=e.path;
 int k=p.back()%L;if(flood[k]==best)continue;
 printf("island %d pad %d edge %d via %.1f %.1f\n",flood[k],e.i,i,k%W*.1,k/W*.1);count++;
 if(!act)continue;
 for(int j:v)if(i!=j)self(edges[j].path,1);
 for(int j=0;j<L;j++)if(flood[j]!=best)cell[j+V].own--;
 Path np=solve(e,500000,false,10,true);
 for(int j=0;j<L;j++)if(flood[j]!=best)cell[j+V].own++;
 for(int j:v)if(i!=j)self(edges[j].path,-1);
 if(np.empty()){printf(" no escape\n");continue;}
 p=move(np);k=p.back()%L;printf(" new %.1f %.1f\n",k%W*.1,k/W*.1);
 }
 for(int i:v)occupy(edges[i].path,1);
 return count;
}
void cleanup(){
 for(auto&e:edges){
 auto p=clean(e.path);
 if(p.size()!=e.path.size()){occupy(e.path,-1);printf("clean net %d -%d\n",e.net(),int(e.path.size()-p.size()));e.path=p;occupy(p,1);}
 }
}
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);
 cleanup();repair(.55,false);repair(.15,true);
 measure(0);save(argv[2],true);return 0;
}
