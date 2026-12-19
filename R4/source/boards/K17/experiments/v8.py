from pathlib import Path
s=Path('refine.cpp').read_text()
s=s.replace('layer==4?3:0','layer==4?14:0').replace('plane*.27','plane*.75').replace('round%3==0?12:round%3==1?10:11','round%3==0?14:round%3==1?11:10')
s=s.replace('round%3==0?1100:round%3==1?650:840','round%3==0?1500:round%3==1?1000:600').replace('if(mate[n])via=round%2==0?600:820;', 'if(mate[n])via=round%2==0?630:970;')
s=s.replace('if(old.b>1||old.vias||mate[n])','if(old.vias>1||old.plane>0||mate[n]||round==2)').replace('if(alt.vias<=old.vias &&','if(alt.vias<=old.vias && (!mate[n]||alt.len<=old.len+9||target>old.len) &&')
s=s.replace('int main(int argc', '''
void powerClean(int round){
 hard=true;
 int gone=0;
 for(int n:{1,7,176,6}){
 Net &net=nets[n];
 for(auto&e:net.edges){stamp(e,-1);selfstamp(e,1);}
 shuffle(net.edges.begin(),net.edges.end(),rng);
 for(auto&e:net.edges){
 selfstamp(e,-1);
 Edge test=e;
 viaprice=n==1?320:245;
 Rating old(e);
 if(solve(test,6000)){
 Rating alt(test);
 if((alt.vias<old.vias&&alt.len<=min(32.,old.len+12.)&&alt.b<=old.b+1.5)
 ||(alt.vias==old.vias&&measure(test,n)<measure(e,n)&&alt.len<old.len+3)){
 gone+=old.vias-alt.vias;e.path.swap(test.path);
 }}
 selfstamp(e,1);
 }
 for(auto&e:net.edges){selfstamp(e,-1);stamp(e,1);}
 }
 cout<<"power vias saved "<<gone<<endl;
}
int main(int argc''').replace(' improve(r,atoi(argv[4]));',' powerClean(r); improve(r,atoi(argv[4]));')
Path('ref2.cpp').write_text(s)
