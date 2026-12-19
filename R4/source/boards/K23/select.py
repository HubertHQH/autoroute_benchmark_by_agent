from pathlib import Path
s=Path('trial3.cpp').read_text().split('int main(')[0].replace('"start1"','"rep"')
Path('select.cpp').write_text(s+r'''
int main(int argc,char**argv){
 initgrid();
 vector<pair<int,int>> optA={{639,2638},{553,2666},{295,0},{299,2639},{273,2641},{708,2640},{297,2641}};
 vector<pair<int,int>> optB={{300,2659},{253,2656},{254,2655},{256,2654},{117,1745},{255,2653},{98,1769}};
 int best=9999999;
 for(int step=0;step<180;step++){
   vector<pair<int,int>> ops;
   if(step%3!=0)ops.push_back(optA[0]);
   if(step%3!=1)ops.push_back(optA[1]);
   if(step%3==0&&step>5)ops.push_back(optA[2]);
   if(step>15&&rng()%2)ops.push_back(optA[3]);
   if(step>35&&rng()%2)ops.push_back(optA[4]);
   int mask=step/3%5==0?3:step/3%5==1?31:rng()%128;
   for(int i=0;i<optB.size();i++)if(mask>>i&1)ops.push_back(optB[i]);
   for(auto&[n,i]:ops)if(!i){
     for(auto&e:nets[n].edges)for(int p:e.path)if(xx(p)>68&&xx(p)<72&&yy(p)>102&&yy(p)<105)i=e.i;
     if(!i)i=nets[n].edges[0].i;
   }
   shuffle(ops.begin(),ops.end(),rng);
   ops.insert(ops.begin(),{766,624});
   vector<Net> old;
   for(auto [n,i]:ops){
     old.push_back(nets[n]);paint(nets[n],-1);
     findedge(n,i).path.clear();paint(nets[n],1);
   }
   int score=0;vector<int> fails;
   for(auto [n,i]:ops){
     weight=11+rng()%9;viaFee=425+rng()%250;
     auto&t=nets[n];paint(t,-1);
     for(auto&e:t.edges)for(int p:e.path)if(p>=V)own(p);
     bool ok=single(n,i,false);
     clearown();paint(t,1);
     if(!ok)fails.push_back(n);
     if(!ok&&n==766)break;
     score+=scorepath(findedge(n,i).path);
   }
   if(fails.empty()||fails[0]!=766){
     int cost=fails.size()*100000+score;
     if(cost<best){
       best=cost;
       cerr<<"step "<<step<<" best "<<cost<<" time "<<clock()<<" failed ";
       for(int n:fails)cerr<<n<<" ";cerr<<endl;
       dump("bestselect"+to_string(step));
     }
   }
   for(auto&t:old){int n=t.n;paint(nets[n],-1);nets[n]=move(t);paint(nets[n],1);}
   if(step%10==9)cerr<<"at "<<step<<" ms "<<clock()<<endl;
   if(best<100000)break;
 }
}
''')
