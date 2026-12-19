#define INCLUDE
#include "path.cpp"
void clearPath(Route&r){
 paint(r,-1);
 r.line.clear();r.holes.clear();
}
void clearConflicts(int mode=0){
 vector<int> left;
 for(auto&r:R)if(conflict(r,0))left.push_back(r.id);
 while(true){
 double maxscore=0;int bad=-1;
 for(int i:left){
 auto&r=R[i];int c=conflict(r,0);if(c==0)continue;
 double score=c;
 if(mode==0)score*=1.0/(1+0.001*r.line.size());
 if(mode==1)score*=1.0/(1+0.006*r.line.size());
 if(score>maxscore)maxscore=score,bad=i;
 }
 if(bad<0)break;
 clearPath(R[bad]);}
}
int complete(int limit){
 int miss=0;hscale=0;penalty=5000000;layerCount=5;weight=173;
 for(auto&r:R)if(r.line.empty()){
 if(search(r,limit,0)||search(r,limit,1))paint(r,1);
 else miss++;
 }
 return miss;
}
void writefile(const string&name){
 save(name);ofstream out(name);
 for(auto&r:R)emit(out,r);
}
#ifndef SUB
int main(int argc,char**argv){
 start();restore(argv[1]);
 clearConflicts(argc>4?atoi(argv[4]):0);
 int count=complete(atoi(argv[3]));
 cerr<<"missing "<<count<<endl;
 writefile(argv[2]);
}
#endif
