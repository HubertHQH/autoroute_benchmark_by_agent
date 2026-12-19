s=open('route.cpp').read().replace('pads.push_back(p);','if(p.ref=="MASK"&&p.w<2)continue;pads.push_back(p);')
a=s.index('priority_queue<Node>')
b=s.index('vector<int>vias;',a)
c=s.index('for(int r=0;r<8;r++)',b)
d=s.index('int main()',c)
s=s[:a]+"""priority_queue<Node>q[2];tag+=4;
int side=0;
auto push=[&](int i,int g,int p){
if(i<0||i>=N||!ok(tr[i],n)||done[i]>=tag+2)return;
int goal=side?a:b;
int x=abs(i%W-goal%W),y=abs(i%S/W-goal%S/W);
int h=plane?0:16*max(x,y)+6*min(x,y)+(!(side?e.a:e.b).h&&goal/S!=i/S?400:0);
if(done[i]<tag||done[i]==tag+side&&dista[i]>g){
dista[i]=g;pr[i]=p;done[i]=tag+side;q[side].push({g+h,g,i});}
};
if(e.a.h){for(int l=0;l<L;l++)push(a%S+l*S,0,-1);}else push(a,0,-1);
if(!plane){side=1;
if(e.b.h){for(int l=0;l<L;l++)push(b%S+l*S,0,-1);}else push(b,0,-1);}
while(limit-->0){
if(!plane)side=1-side;
if(q[side].empty())side=1-side;
if(q[side].empty())break;
auto u=q[side].top();q[side].pop();int i=u.i;
if(done[i]>=tag+2)continue;
done[i]=tag+side+2;
int meet=-1;
auto visit=[&](int j,int cost){
if(done[j]>=tag&&((done[j]-tag)&1)!=side){meet=j;return;}
push(j,u.g+cost,i);};
for(int r=0;r<8;r++){
int j=i+D[r];visit(j,(r%2?14:10)+(pr[i]>=0&&i-pr[i]!=D[r]?32:0));}
if(!plane&&ok(vi[i%S],n))for(int l=0;l<L;l++)if(l!=i/S)visit(i%S+l*S,800);
if(plane?ok(vi[i%S],n):meet>=0){
if(!plane){
int u=i;
while(u!=-1){int t=pr[u];pr[u]=meet;meet=u;u=t;}
i=meet;}
"""+s[b:c]+"""}
return false;
}
"""+s[d:]
s=s.replace('route(e,70000);if(!good&&e.length>0){swap(e.a,e.b);good=route(e,190000);}','route(e,85000);')
s=s.replace('return a.length<b.length;', '''auto score=[](auto& e){return e.length+(e.a.n==5?12:0);};return score(a)<score(b);''')
open('bi.cpp','w').write(s)

