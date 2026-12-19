void shorten(int count){
 check(false);
 vi order;
 for(int k=0;k<tasks.size();k++){
 auto&t=tasks[k];int n=t.n;
 if(group[n].size()!=1||t.via.empty()||n==117||n==118||n==275||n==276||n==124||n==125||n==180||n==131)continue;
 order.push_back(k);
 }
 for(int round=0;round<count;round++){
 shuffle(order.begin(),order.end(),rng);
 for(int k:order){
 auto&t=tasks[k];int n=t.n;
 paint(t,-1);
 auto old=quality(n),score=old;
 Task best=t;
 bool critical=n>=31&&n<=77||n==157;
 int allowed=critical?old.len+75:old.len+320;
 layer1=round==0?18:8;layer2=3;
 bend=27;viacost=round==0?1550:2160;
 for(int j=0;j<2;j++){
 if(route(t,j,round==0?108:103,350000,true)){
 auto q=quality(n);
 bool good=q.via<score.via||(q.via==score.via&&(q.score()<score.score()||(q.gnd<score.gnd-100&&q.len<=score.len+50)));
 if(good&&q.len<=allowed&&q.gnd<=old.gnd+30&&q.ang<=old.ang+3)score=q,best=t;
 }
 }
 if(old.score()!=score.score())cout<<n<<" "<<old.via<<"->"<<score.via<<" g "<<old.gnd<<"->"<<score.gnd<<" len "<<old.len<<"->"<<score.len<<endl;
 t=move(best);paint(t,1);
 }
 check(false);output(label+to_string(round)+".txt");
 }
 output(label+".txt");
}
