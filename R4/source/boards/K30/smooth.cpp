#include "opt.h"
int mask[N];
int tracevis(int r,int gen){
 if(mask[r]!=gen)return 0;return 1;
}
int rad=20;
int coststep(int p,int q,int par){
 // cost of a new individual step
 int dir=q-p,l=p/S;
 if(q/S!=l)return V[p%S].own?1:viaCost;
 int len=(abs(dir)==1||abs(dir)==W?10:14)+lay[l];
 if(T[p].own&&T[q].own)len=1;
 if(par>=0&&par/S==l&&p-par!=dir)len+=bend;
 return len;
}
bool smooth(Link&e,int budget,int hc,int radius){
 int n=e.n;
 auto&a=A[e.a];auto&b=A[e.b];
 int old=value(e);
 Q.clear();++stamp;
 int tx=b.gx,ty=b.gy;
 int xmin=2000,xmax=-2000,ymin=2000,ymax=-2000;
 int prev=-1;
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
 if((par<0||par/S==l)&&pass(v,n)&&v.own>=0&&!v.occ&&abs(X(p))<=603&&abs(Y(p))<=860){
 int vc=v.own?1:viaCost;
 for(int i=0;i<4;i++)if(i!=l)push(r+i*S,c+vc,p);
 }
 for(int d:inc){
 int q=p+d;
 if(mask[r+d]!=stamp||!pass(T[q],n)||T[q].occ)continue;
 push(q,c+coststep(p,q,par),p);
 }
 }
 if(goal<0)return false;
 vector<int>P;
 for(int p=goal;p>=0;p=node[p].pre)P.push_back(p);
 reverse(P.begin(),P.end());if(!legalvias(P))return false;
 e.P.swap(P);if(value(e)>=old){e.P.swap(P);return false;}
 return true;
}
void optPass(int radius,int hc,int via,int b,int l2,int l3,int phase){
 lay[2]=l2;lay[3]=l3;viaCost=via;bend=b;
 direction=0;penalty=Hard;history=0;
 vector<int>order(E.size());iota(order.begin(),order.end(),0);shuffle(order.begin(),order.end(),rng);
 int wins=0;
 for(int k:order){
 auto&e=E[k];if(e.power()||e.P.empty())continue;
 bool rev=(k+phase)%2;
 if(rev){reverse(e.P.begin(),e.P.end());swap(e.a,e.b);}
 mark(e,-1);removeOthers(k,1);
 bool ck=names[e.n].find("CLK")!=string::npos;
 viaCost=ck?via*3/2:via;
 if(smooth(e,300000,hc,radius))wins++;
 removeOthers(k,-1);mark(e,1);
 if(rev){reverse(e.P.begin(),e.P.end());swap(e.a,e.b);}
 }
 printf("pass %d wins %d expanded %lld ",phase,wins,expanded);stats();
}
int main(int argc,char**argv){
 init();masks();links();restore(argv[1]);
 for(int i=0;i<atoi(argv[3]);i++){
 optPass(atoi(argv[4]),atoi(argv[5]),atoi(argv[6]),atoi(argv[7]),atoi(argv[8]),atoi(argv[9]),i);
 dump(string(argv[2])+to_string(i));
 }
 dump(argv[2]);
}
