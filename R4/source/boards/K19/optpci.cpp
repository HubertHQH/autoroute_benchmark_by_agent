#include "power.h"
#include "finger.h"
struct Score{int len=0,via=0,bend=0,inner=0,shared=0;int val(){
 return len+via*1050+bend*28+inner*55-shared*8;
 }};
Score score(const Path&p){
 Score a;int d=0;
 for(int i=0;i<p.size();i++){
 int k=p[i];if(k>=V){a.via++;d=0;continue;}
 if(cell[k].own)a.shared++;
 if(k>=2*L)a.inner++;
 if(i==0||p[i-1]>=V)continue;
 int j=nbr(k-p[i-1]);if(j==8){printf("badpath\n");exit(2);}
 a.len+=(j&1)?14:10;
 if(d&&d!=dirs[j]){
 int angle=abs(nbr(d)-j);angle=min(angle,8-angle);
 a.bend+=angle==1?1:angle==2?5:20;}
 d=dirs[j];
 }
 return a;
}
int improves;
void optimize(Edge &e,int l,int r,int h,bool rev,int lim){
 Path &old=e.path;int m=old.size();
 while(l>0&&(l<25||old[l]>=V||old[l-1]>=V))l--;
 while(r<m-1&&(m-r<25||old[r]>=V||old[r+1]>=V))r++;
 if(r-l<5)return;
 Path left(old.begin(),old.begin()+l),right(old.begin()+r+1,old.end());
 self(left,1);self(right,1);
 Path p=solve(e,lim,rev,h,true,l?old[l]:-1,r<m-1?old[r]:-1);
 self(left,-1);self(right,-1);
 if(p.empty())return;
 left.insert(left.end(),p.begin(),p.end());
 left.insert(left.end(),right.begin(),right.end());
 Path tmp=clean(left);Score a=score(old),b=score(tmp);
 if(b.val()<a.val()&&b.via<=a.via&&b.inner<=a.inner&&b.len<=a.len+max(120,min((a.via-b.via)*600,2500))){
 old=move(tmp);improves++;
 }
}
int main(int argc,char**argv){
 layers=3;setup();load(argv[1]);pci_setup();dirCost=0;innerCost=24;viaCost=930;turnCost=30;
 rng.seed(argc>4?atoi(argv[4]):273);int times=atoi(argv[3]);
 vector<int> order;
 for(int i=0;i<edges.size();i++)if(edges[i].j>=0&&!trunk(i))order.push_back(i);
 for(iter=0;iter<times;iter++){
 shuffle(order.begin(),order.end(),rng);improves=0;
 for(int i:order){
 auto &e=edges[i];auto &v=same[e.net()];
 Score s=score(e.path);
 if(s.bend<2&&!s.via&&!s.inner)continue;
 for(int j:v){occupy(edges[j].path,-1);if(j!=i)self(edges[j].path,1);}
 int m=e.path.size();
 viaCost=iter%3==1?1500:930;turnCost=iter%3==2?45:27;
 if(iter%3==0||m<190){
 optimize(e,0,m-1,m>500?12:10,rng()%2,170000);
 }else{
 int size=iter%3==1?195:85;
 int start=0;
 for(int j=0;j<60;j++){
 m=e.path.size();if(start>=m-5)break;
 int r=min(m-1,start+size+(int)(rng()%size));
 if(r+size/2>=m)r=m-1;
 int tail=m-1-r;
 optimize(e,start,r,10,rng()%2,75000);
 if(!tail)break;
 start=max(start+22,(int)e.path.size()-tail-40);
 }
 }
 for(int j:v){occupy(edges[j].path,1);if(j!=i)self(edges[j].path,-1);}
 }
 printf("changed %d ",improves);measure(0);save(argv[2],true);pci_output(argv[2]);
 }
 repair(.2,false);
 return 0;
}
