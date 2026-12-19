from pathlib import Path
s=Path('longer.cpp').read_text()
s=s.replace('#include <algorithm>','#include <algorithm>\n#include <random>\n#include <numeric>\n#include <cassert>')
s=s.replace('int target;', 'int target; short tracks,vias,hist,vhist;')
s=s.replace('int weight=17;',r'''
int weight=17, viaCost=245, wrongWay=25, diagonal=19, bendCost=20;
int mode=0,pen=120;
vector<int> bynet[900];
vector<int> active;
mt19937 rng(1317);
void setup(){
 for(int j=0;j<E.size();j++) bynet[pads[E[j].a].n].push_back(j);
 for(int k=1;k<900;k++)if(bynet[k].size())active.push_back(k);
}
void occupy(Edge &e,int delta){
 int prev=-1;
 for(int i:e.path){
 bool via=abs(prev-i)==S;prev=i;
 for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++)c[i+x+y*W].tracks+=delta;
 for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++)if(x*x+y*y<8)c[i%S+x+y*W].vias+=delta;
 if(via){
 for(int y=-3;y<=3;y++)for(int x=-3;x<=3;x++){
 int j=i%S+W*y+x,d=x*x+y*y;
 if(d<8)for(int k=0;k<2;k++)c[j+k*S].tracks+=delta;
 if(d<13)c[j].vias+=delta;
 }
 }
 }
}
int clashes(Edge &e,int bump=0){
 if(e.path.empty())return 1;
 int prev=-1,r=0;
 for(int i:e.path){
 if(c[i].tracks){
 r++;
 if(bump)for(int y=-1;y<=1;y++)for(int x=-1;x<=1;x++){
 Cell &a=c[i+y*W+x]; a.hist=min(2000,a.hist+(x||y?bump/3:bump));}
 }
 if(abs(prev-i)==S&&c[i%S].vias){
 r+=3;
 if(bump)for(int y=-2;y<=2;y++)for(int x=-2;x<=2;x++){
 Cell &a=c[i%S+y*W+x];a.vhist=min(6000,a.vhist+bump);}
 }
 prev=i;
 }
 return r;
}
void occNet(int k,int f){for(int j:bynet[k])occupy(E[j],f);}
int checkNet(int k,int bump=0){int r=0;for(int j:bynet[k])r+=clashes(E[j],bump);return r;}
void resetNet(int k){
 for(int j:nets[k]){
 root[j]=j;auto &p=pads[j];tree[j]={p.i};if(!p.smd)tree[j].push_back(p.i+S);
 }
}
''')
s=s.replace('if(c[base].via)continue;cost=245;',r'''auto &w=c[base];if(w.via)continue;cost=viaCost;
 if(mode){
 if(w.vias){if(mode==1)continue;cost+=pen*4;}
 if(mode==2)cost+=w.vhist;
 }''').replace('10:25):19','10:wrongWay):diagonal').replace('?0:20);','?0:bendCost);')
s=s.replace('int ng=g+cost;',r'''if(mode){
 if(t.tracks){if(mode==1)continue;cost+=pen;}
 if(mode==2)cost+=t.hist;
 }
 int ng=g+cost;''')
s=s.replace('int f=a.f/3;','int f=min(M-1,a.f/3);assert(last<13500000);')
s=s.replace('void output',r'''
void save(const string &file){
 ofstream f(file);
 for(auto &e:E){f<<e.a<<" "<<e.b<<" "<<e.path.size(); for(int i:e.path)f<<" "<<i;f<<"\n";}
}
void load(const string &file){
 ifstream f(file);int len;
 for(auto &e:E){f>>e.a>>e.b>>len;assert(f);e.path.resize(len);for(int &v:e.path)f>>v;}
}
bool locked(int k){return nets[k].size()>=15;}
void prepare(){
 for(int k:active)if(locked(k)){
 n=k;for(int j:bynet[k])add(E[j]);
 }else occNet(k,1);
}
void output''')
s=s.replace('for(auto &e:E)if(!e.path.empty()){\n auto &p=',r'''vector<short> branch(2*S);
 for(auto &e:E)for(int i:e.path)branch[i]++;
 for(auto &e:E)if(!e.path.empty()){
 auto &p=''').replace('p[k+1]-j==d','p[k+1]-j==d&&branch[j]<2')
s=s.replace('int main(){\n init();reset();','void seed(){\n reset();').replace('output("longer");return 0;','save("start.dat");')
s+=Path('extra.inc').read_text()
Path('neg.cpp').write_text(s)

