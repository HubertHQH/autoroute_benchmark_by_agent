#include "smartcost.h"
int step(int p,int q){
 int dx=X(q)-X(p),dy=Y(q)-Y(p);
 return (dx>0?1:dx<0?-1:0)+(dy>0?W:dy<0?-W:0);
}
int mask[N];
int tracevis(int r,int gen){
 if(mask[r]!=gen)return 0;return 1;
}
int soft=0,room=0;
int coststep(int p,int q,int par){
 // cost of a new individual step
 int dir=q-p,l=p/S;
 if(q/S!=l)return V[p%S].own?1:viaCost;
 int len=(abs(dir)==1||abs(dir)==W?10:14)+lay[l];
 if(T[p].own&&T[q].own)return 0;
 if(par>=0&&par/S==l&&p-par!=dir)len+=bend;
 return len;
}
bool smooth(Link&e,int budget,int hc,int radius){
 int n=e.n;
 auto&a=A[e.a];auto&b=A[e.b];
 int old=value(e)+room;
 Q.clear();++stamp;
 int tx=b.gx,ty=b.gy;
 int xmin=2000,xmax=-2000,ymin=2000,ymax=-2000;
 int prev=-1;
 if(bynet[n].size()>=2&&hc==0&&radius>=17){
 for(int j:bynet[n]){
 auto&pp=E[j].P;
 for(int t=0;t<pp.size();t+=4){
 int p=pp[t];int x=X(p),y=Y(p);
 int w=min(11,radius),l=max(-604,x-w),h=min(604,x+w);
 for(int j=max(-861,y-w);j<=min(861,y+w);j++)fill(mask+id(l,j),mask+id(h,j)+1,stamp);
 }
 }
 }
 for(int p:e.P){
 int r=p%S;
 if(prev>=0&&abs(X(prev)-X(p))+abs(Y(prev)-Y(p))<radius/3)continue;
 prev=r;
 int x=X(p),y=Y(p);
 int l=max(-604,x-radius),h=min(604,x+radius);
 for(int j=max(-861,y-radius);j<=min(861,y+radius);j++)fill(mask+id(l,j),mask+id(h,j)+1,stamp);
 }
 auto push=[&](int p,int c,int par){
 auto&z=node[p];
 if(z.gen==-stamp||z.gen==stamp&&z.c<=c)return;
 int x=abs(X(p)-tx),y=abs(Y(p)-ty);
 int h=(max(x,y)*hc+min(x,y)*hc*4/10)+((b.l>>(p/S)&1)?0:viaCost*3/4);
 if(c>=old)return;
 z={stamp,c,par};Q.push(c+h,p,c);
 };
 for(int l=0;l<4;l++)if(a.l>>l&1){
 int q=a.p+l*S;if(!pass(T[q],n)||T[q].occ)continue;
 push(q,0,-1);
 }
 int goal=-1;
 while(budget>0){
 auto top=Q.pop();int p=top.p;if(p<0)break;auto&u=node[p];
 if(u.gen!=stamp||u.c!=top.c)continue;
 u.gen=-stamp;budget--;expanded++;
 int l=p/S,r=p%S,c=u.c,par=u.pre;
 if(r==b.p&&(b.l>>l&1)){goal=p;break;}
 auto&v=V[r];
 if((par<0||par/S==l)&&(plated[r]==n||pass(v,n)&&v.own>=0&&(!v.occ||soft&&!v.hist))&&abs(X(p))<=603&&abs(Y(p))<=860){
 int vc=plated[r]==n?1:(v.own?1:viaCost)+(v.occ?soft*4:0);
 for(int i=0;i<4;i++)if(i!=l)push(r+i*S,c+vc,p);
 }
 int last=par>=0&&par/S==l?step(par,p):0;
 for(int d:inc){
 if(d==last||d==-last)continue;
 int len=(abs(d)==1||abs(d)==W?10:14)+lay[l];
 int k=c+angular(last,d),q=p+d;
 while(mask[q%S]==stamp&&pass(T[q],n)&&(!T[q].occ||soft&&!T[q].hist)){
 bool own=T[q].own&&T[q-d].own;
 if(!own)k+=len;
 if(T[q].occ)k+=soft;
 if(k>=old)break;
 auto&z=node[q];
 if((z.gen==stamp||z.gen==-stamp)&&z.c<=k){
 if(z.c+bend*2<=k||z.pre>=0&&z.pre/S==l&&step(z.pre,q)==d)break;
 }else push(q,k,p);
 q+=d;
 }
 }
 }
 if(goal<0)return false;
 vector<int>P;
 for(int p=goal;p>=0;p=node[p].pre){
 int q=node[p].pre;P.push_back(p);
 if(q>=0&&q/S==p/S){
 int d=step(p,q);for(int r=p+d;r!=q;r+=d)P.push_back(r);
 }
 }
 reverse(P.begin(),P.end());if(!legalvias(P))return false;
 e.P.swap(P);if(value(e)>=old){e.P.swap(P);return false;}
 return true;
}
