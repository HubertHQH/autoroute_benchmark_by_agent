from pathlib import Path
s=Path('trial.cpp').read_text().split('int main(')[0]
Path('trial2.cpp').write_text(s+r'''
void span(double x1,double y1,double x2,double y2,int delta){
 for(int i=P(x1,y1);i<=P(x1,y2);i+=W)for(int p=i;p<=i+x(P(x2,y1))-x(P(x1,y1));p++)occ[0][p].used+=delta;
}
int main(int argc,char**argv){
 initgrid();weight=13;viaFee=390;
 for(int n:{761,766,549})paint(nets[n],-1);
 paint(nets[1],-1);
 findedge(1,604).path.clear();findedge(1,439).path.clear();place(nets[1]);
 auto run=[&](int n,int i){
   bool ok=single(n,i,false);
   cerr<<n<<" "<<ok<<" length "<<findedge(n,i).path.size()<<endl;
   paint(nets[n],1);
 };
 span(68,100,68,104,1);
 run(549,2665);
 span(68,100,68,104,-1);
 span(66,100,66,102.35,1);
 if(argc>1)span(64.2,100.5,64.2,103.6,1);
 run(761,967);
 span(66,100,66,102.35,-1);
 if(argc>1)span(64.2,100.5,64.2,103.6,-1);
 run(766,624);
 output("se");
}
''')
