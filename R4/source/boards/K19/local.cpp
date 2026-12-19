#include "engine.h"
void load(string name){
 FILE *f=fopen((name+".paths").c_str(),"r");
 for(int i=0;i<edges.size();i++){
 int id,bad,len;
 if(fscanf(f,"%d%d%d",&id,&bad,&len)!=3||id!=i)exit(2);
 Edge &e=edges[i];e.path.resize(len);for(int &k:e.path)fscanf(f,"%d",&k);
 if(len&&e.path[0]%L!=pads[e.i].pos())reverse(e.path.begin(),e.path.end());
 occupy(e.path,1);
 }
 fclose(f);
}
int partial(int i,bool force,int rad,int limit,int h,bool hard=false){
 auto &e=edges[i];auto &path=e.path;
 auto &v=same[e.net()];
 for(int j:v){occupy(edges[j].path,-1);if(j!=i)self(edges[j].path,1);}
 vector<int> conflicts;
 for(int j=0;j<path.size();j++)if(cell[path[j]].cnt)conflicts.push_back(j);
 int result=0;
 if(!conflicts.empty()||!path.size()||force){
 int l=0,r=(int)path.size()-1;
 if(rad&&r>rad*2&&e.j>=0){
 int c=conflicts.size()?conflicts[rng()%conflicts.size()]:rng()%path.size();
 l=max(0,c-rad);r=min(r,c+rad);
 while(l>0&&(l<30||cell[path[l]].cnt||path[l]>=V||path[l-1]>=V))l--;
 while(r+1<path.size()&&(r+31>=path.size()||cell[path[r]].cnt||path[r]>=V||path[r+1]>=V))r++;
 }
 Path left(path.begin(),path.begin()+l),right(path.begin()+r+1,path.end());
 self(left,1);self(right,1);
 auto p=solve(e,limit,rng()%2,h,hard,l?path[l]:-1,r+1<path.size()?path[r]:-1);
 self(left,-1);self(right,-1);
 if(!p.empty()){
 left.insert(left.end(),p.begin(),p.end());left.insert(left.end(),right.begin(),right.end());
 path=move(left);result=1;
 }else result=-1;
 }
 for(int j:v){occupy(edges[j].path,1);if(j!=i)self(edges[j].path,-1);}
 return result;
}
int main(int argc,char**argv){
 string name=argv[1];layers=atoi(argv[2]);int rounds=atoi(argv[3]);
 innerCost=atoi(argv[4]);rng.seed(argc>6?atoi(argv[6]):472);
 setup();int best=100000;
 if(argc>5&&string(argv[5])!="new"){load(argv[5]);measure(rounds?4:0);}
 vector<int> order;
 for(int i=0;i<edges.size();i++)order.push_back(i);
 for(iter=0;iter<rounds;iter++){
 pen=min(390,60+iter*5);
 if(argc<=5||string(argv[5])=="new")pen=min(420,12+iter*5);
 if(iter)shuffle(order.begin(),order.end(),rng);
 int nok=0,nfail=0;
 for(int i:order){
 auto &e=edges[i];if(!e.bad&&e.path.size())continue;
 int h=e.d>6000?15:12;
 int rad=e.path.size()>290&&rng()%6?65+rng()%145:0;
 if(rad)h=12;
 int r=partial(i,false,rad,e.path.empty()?1800000:rad?160000:500000,h+(iter>0?rng()%3:0));
 if(r<0)nfail++;
 if(r>0)nok++;
 }
 printf("reroute %d fail %d  ",nok,nfail);
 int cnt=measure(4);
 if(cnt<best){save(name,true);best=cnt;}
 if(iter%10==0||iter==rounds-1)save(name+".last",true);
 if(cnt==0)break;
 }
 return 0;
}
