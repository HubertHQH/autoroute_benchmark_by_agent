from pathlib import Path
s=Path('neg3.cpp').read_text()
s=s.replace('int anchor[N];','int plane[S];int anchor[N];').replace('p.ref=="U17.0"','p.ref=="U4.0"||p.ref=="U17.0"').replace('&&dc<-.05)anchor[u]=1;','&&dc<-.045){anchor[u]=1;if(p.z==3) anchor[u+S]=1;}')
s=s.replace('#include <random>','''
void reserve(){
 ifstream zin("planes");int n,k,z;
 while(zin>>n>>k){
 vector<double>px(k),py(k);
 for(int i=0;i<k;i++)zin>>px[i]>>py[i];
 for(int u=0;u<S;u++){
 double a=x(u),b=y(u);bool inside=false;
 for(int i=0,j=k-1;i<k;j=i++){
 if((py[i]>b)!=(py[j]>b)&&a<px[i]+(b-py[i])*(px[j]-px[i])/(py[j]-py[i]))inside=!inside;
 }
 if(inside)plane[u]=n;
 }
 }
 ifstream in("usb");
 double a,b,c,d,w;
 while(in>>n>>z>>a>>b>>c>>d>>w){
 int steps=ceil(hypot(c-a,d-b)*22);
 for(int i=0;i<=steps;i++){
 double A=a+(c-a)*i/steps,B=b+(d-b)*i/steps;
 for(int dx=-6;dx<=6;dx++)for(int dy=-6;dy<=6;dy++){
 int u=id(A,B)+dx+W*dy;
 double dis=hypot(x(u)-A,y(u)-B);
 if(dis<.204+w*.5)tr[u]=-1;
 if(dis<.383+w*.5)via[u]=-1;
 }
 }
 }
}
bool rf(int n){
 return (n>=39&&n<=41)||n==206||n==216||n==314||(n>=221&&n<=278&&n!=275&&n!=261)||(n>=295&&n<=298)||n==164||n==165||n==33||n==34;
}
#include <random>''')
s=s.replace(' setup();',' setup();reserve();').replace(' for(auto [n,L]:nets){',''' ifstream cl("clusters");
 int m,i1,i2;double len;while(cl>>m>>i1>>i2>>len)T.push_back({m,i1,i2,len});
 for(auto [n,L]:nets){
 if(n==218||n==219||n==84||n==85||n==293||n==294)continue;''')
s=s.replace('if(anchor[p])','if(n==192&&anchor[p])').replace('if(can){','if(can&&(n==192||plane[u]==n)){').replace('if(B<0&&!anchor[goal])','if(B<0&&!(n==192&&anchor[goal]))')
s=s.replace('d+50+hist','d+120+hist').replace('4000:','10000:').replace('d+330+hist','d+viaPrice+hist').replace(' vector<int> touched,path;', ''' bool fast=rf(n);int viaPrice=fast?1400:425;
 vector<int> touched,path;''')
s=s.replace('p>=2*S?2:0','p>=2*S?18:0').replace('?20:0','?28:0').replace('a.z==3)add','a.z==3)add')
s=s.replace('if(occ[v]) cost+=rate;', 'if(occ[v])cost+=fast?rate*2/3:rate;')
s=s.replace('if(score<best){','if(score<best){').replace(' for(int i=0;i<T.size();i++){\n auto&t=T[i];if(t.path.empty()', ''' out<<ifstream("usb").rdbuf();
 for(int i=0;i<T.size();i++){
 auto&t=T[i];if(t.path.empty()''')
s=s.replace('bool can=(!via[u]||via[u]==n)&&!ban[u];','bool can=(!via[u]||via[u]==n)&&!ban[u];')
Path('main.cpp').write_text(s)
