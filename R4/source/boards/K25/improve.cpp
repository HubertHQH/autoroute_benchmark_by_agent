#include "wlib.h"
int anchors[V],moves;
int expense(int p,int q,int n){
 int room=max(90,min(lim[p].width(n),lim[q].width(n)));
 int target=widths[n],w=min(target,room);
 return int((step(p-q)<4?10.:14.142)*(.5+.5*double(target)/w)+.5);
}
vector<int> adjust(Route&r,int first,int last){
 vector<int> path(r.line.begin()+first,r.line.begin()+last+1);
 if(last-first<4)return path;
 int a=path[0],b=path.back(),n=r.n;
 auto price=[&](const vector<int>&line){
 int sum=0;
 for(int i=1;i<line.size();i++){
 sum+=expense(line[i],line[i-1],n);
 if(i>1)sum+=corner(line[i-1]-line[i-2],line[i]-line[i-1]);
 }return sum;};
 int old=price(path);
 if(old<=dist(a,b)+18)return path;
 pq.reset();touched.clear();
 auto push=[&](int p,int g,int from){
 if(g>old||cost[p]&&cost[p]<=g)return;
 if(!cost[p])touched.push_back(p);
 cost[p]=g;pre[p]=from;
 pq.push({g+dist(p,b),g,p});
 };
 int limit=min(75000,4000+int(path.size())*300);
 push(a,1,-1);bool found=false;
 while(!pq.empty()&&limit-->0){
 auto [f,g,p]=pq.top();pq.pop();if(g!=cost[p])continue;cost[p]=-1;
 if(p==b){found=true;break;}
 for(int k:dirs){
 int q=p+k;
 if(cost[q]==-1||!ok(obs[q],n)||collision(q,n))continue;
 if(q!=b&&anchors[q])continue;
 int s=g+expense(p,q,n)+(p!=a?corner(p-pre[p],k):0);
 push(q,s,p);}
 }
 for(int p:touched)cost[p]=0;
 if(!found)return path;
 vector<int> z;
 for(int p=b;p!=-1;p=pre[p])z.push_back(p);
 reverse(z.begin(),z.end());
 if(z.size()>path.size()*1.08+2||price(z)+10>old||walk(z,0,int(z.size())-1)>walk(path,0,int(path.size())-1)+130)return path;
 moves++;
 for(int p:z)mark(p,n,90,0);
 return z;
}
int main(int argc,char**argv){
 start();restore(argv[1]);initSpace();
 int n,a;ifstream fw("widths");while(fw>>n>>a)widths[n]=a;
 for(auto&r:R){
 for(int p:r.line){mark(p,r.n,90,0);anchors[p]++;}
 for(int h:r.holes){mark(h,r.n,320,1);for(int i=0;i<L;i++)anchors[h+S*i]+=2;}
 }
 for(auto&v:pads)for(int p:v.second)anchors[p]+=3;
 for(auto&r:R)if(widths[r.n]>=260&&r.line.size()>=5){
 vector<int> newpath;
 paint(r,-1);for(int p:r.line)anchors[p]--;
 for(int i=0,j;i<r.line.size();i=j+1){
 j=i;
 while(j+1<r.line.size()&&r.line[j+1]/S==r.line[i]/S&&(j==i||!anchors[r.line[j]]))j++;
 auto z=adjust(r,i,j);
 newpath.insert(newpath.end(),z.begin(),z.end());
 if(j+1<r.line.size()&&r.line[j+1]/S==r.line[j]/S){
 newpath.pop_back();j--;
 }}
 r.line.swap(newpath);paint(r,1);for(int p:r.line)anchors[p]++;
 }
 cerr<<"reworked "<<moves<<endl;writefile(argv[2]);
}
