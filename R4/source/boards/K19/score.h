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
