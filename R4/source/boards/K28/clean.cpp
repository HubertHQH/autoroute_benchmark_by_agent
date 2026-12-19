#define INCLUDE_REFINE
#include "refine.cpp"
int turn(int a,int b){
 if(!a||!b||a==b)return 0;
 int i=0,j=0;
 while(delta[i]!=a)i++;
 while(delta[j]!=b)j++;
 int d=min(abs(i-j),8-abs(i-j));
 return d<=1?52:d==2?169:420;
}
int lin(int d){return (abs(d)==1||abs(d)==W)?10:14;}
bool clearline(int p,int d,int steps,int n){
 for(int j=0;j<steps;j++){
 p+=d;auto&c=C[p];
 if(c.cnt||block(c.pad,n))return false;
 }
 return true;
}
Path simplify(Path r,int n){
 for(int it=0;it<70;it++){
 int L=r.size();
 if(L<3)return r;
 vector<int> h(L),dir(L+1),nodes;
 for(int i=1;i<L;i++){
 dir[i]=r[i]-r[i-1];h[i]=h[i-1]+lin(dir[i])+turn(dir[i-1],dir[i]);
 }
 for(int k=0;k<L;k++){
 if(k==0||k==L-1||dir[k]!=dir[k+1]||k%14==0||(k>1&&dir[k-1]!=dir[k])||(k+2<L&&dir[k+1]!=dir[k+2]))nodes.push_back(k);
 }
 int best=0,A=-1,F=-1,d1=0,d2=0,m1=0,m2=0;
 for(int ii=0;ii<nodes.size();ii++){
 int i=nodes[ii],u=r[i];
 for(int jj=ii+1;jj<nodes.size()&&jj<=ii+55;jj++){
 int j=nodes[jj],v=r[j];if(j-i<2)continue;
 int old=h[j]-h[i]+turn(dir[j],dir[j+1]);
 int dx=x(v)-x(u),dy=y(v)-y(u),ax=abs(dx),ay=abs(dy);
 int t=min(ax,ay),a=max(ax,ay)-t;
 if(old<=a*10+t*14+best)continue;
 int hor=dx<0?-1:1,ver=dy<0?-W:W;
 int diag=hor+ver,straight=ax>ay?hor:ver;
 for(int k=0;k<(t&&a?2:1);k++){
 int f=k?straight:diag,g=k?diag:straight,c=k?a:t,b=k?t:a;
 int gain=old-(10*a+14*t+turn(dir[i],c?f:g)+turn(b?g:f,dir[j+1])+(b&&c?turn(f,g):0));
 if(gain<=best)continue;
 if(!clearline(u,f,c,n)||!clearline(v,-g,b,n))continue;
 A=i;F=j;best=gain;d1=f;d2=g;m1=c;m2=b;
 }
 }
 }
 if(A<0)break;
 Path out(r.begin(),r.begin()+A+1);
 for(int k=0;k<m1;k++)out.push_back(out.back()+d1);
 for(int k=0;k<m2;k++)out.push_back(out.back()+d2);
 out.insert(out.end(),r.begin()+F+1,r.end());r.swap(out);
 }
 return r;
}
void smooth(){
 for(int i=first;i<E.size();i++){
 auto&e=E[i];if(e.r.empty())continue;
 paint(e,-1);auto r=move(e.r);e.r.clear();own(e.n,1);
 Path res;
 for(int j=0;j<r.size();){
 int k=j+1;while(k<r.size()&&z(r[j])==z(r[k]))k++;
 auto t=simplify(Path(r.begin()+j,r.begin()+k),e.n);
 res.insert(res.end(),t.begin(),t.end());j=k;
 }
 own(e.n,-1);e.r=move(res);paint(e,1);
 }
}
#ifndef INCLUDE_CLEAN
int main(int argc,char**argv){
 init();load(argv[1]);smooth();save(argv[2]);
}
#endif
