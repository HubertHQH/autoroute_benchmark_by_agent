from pathlib import Path
s=Path('ch_local.h').read_text()
s=s.replace('int mask[N];','''int step(int p,int q){
 int dx=X(q)-X(p),dy=Y(q)-Y(p);
 return (dx>0?1:dx<0?-1:0)+(dy>0?W:dy<0?-W:0);
}
int mask[N];''')
a=s.index(' for(int d:inc)')
b=s.index(' if(goal<0)',a)
s=s[:a]+''' int last=par>=0&&par/S==l?step(par,p):0;
 for(int d:inc){
 if(d==last||d==-last)continue;
 int len=(abs(d)==1||abs(d)==W?10:14)+lay[l];
 int k=c+(last?bend:0),q=p+d;
 while(mask[q%S]==stamp&&pass(T[q],n)&&(!T[q].occ||soft&&!T[q].hist)){
 bool own=T[q].own&&T[q-d].own;
 if(!own)k+=len;
 if(T[q].occ)k+=soft;
 if(k>=old)break;
 auto&z=node[q];
 if((z.gen==stamp||z.gen==-stamp)&&z.c<=k){
 if(z.c+bend<=k||z.pre>=0&&z.pre/S==l&&step(z.pre,q)==d)break;
 }else push(q,k,p);
 q+=d;
 }
 }
 }
''' +s[b:]
s=s.replace('for(int p=goal;p>=0;p=node[p].pre)P.push_back(p);','''for(int p=goal;p>=0;p=node[p].pre){
 int q=node[p].pre;P.push_back(p);
 if(q>=0&&q/S==p/S){
 int d=step(p,q);for(int r=p+d;r!=q;r+=d)P.push_back(r);
 }
 }''')
Path('rays.h').write_text(s)
s=Path('chain.cpp').read_text().replace('ch_local.h','rays.h').replace('j<3;j++','j<1;j++')
Path('rays.cpp').write_text(s)
