from pathlib import Path
s=Path('trial3.cpp').read_text().split('int main(')[0].replace('"start1"','"pick"')
Path('new.cpp').write_text(s+r'''
int main(){
 initgrid();
 int seq[]={299,708,639};weight=13;viaFee=425;
 int best=1e9;
 for(int id=0;id<24;id++){
  vector<Net> bak;
  for(int n:seq){bak.push_back(nets[n]);paint(nets[n],-1);}
  int count=0,score=0;
  for(int n:seq){
   auto&t=nets[n];
   int i=t.edges.back().i;
   if(n==639)i=2638;
   bool ok=single(n,i,false);
   cerr<<n<<" "<<i<<" "<<ok<<" ";
   if(ok)count++;
   score+=scorepath(findedge(n,i).path);
   paint(t,1);
  }
  cerr<<"score "<<score<<endl;
  if(count==3&&score<best){best=score;dump("finishall");}
  for(auto&t:bak){int n=t.n;paint(nets[n],-1);nets[n]=move(t);paint(nets[n],1);}
  shuffle(seq,seq+3,rng); weight=10+rng()%9;
 }
}
''')
