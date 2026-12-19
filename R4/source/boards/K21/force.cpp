#define main oldmain
#include "b.cpp"
#undef main
int run(int goal,int maxiter){
 vector<int> active;for(int i:order)if(check(tasks[i]))active.push_back(i);
 int cnt=0;
 for(int iter=0;iter<maxiter;iter++){
  shuffle(active.begin(),active.end(),rng);
  for(int id:active){
   auto&t=tasks[id];
   if((t.n>=151&&t.n<=154)||!t.path.empty()&&!check(t))continue;
   paint(t,-1);
   hard=true;hscale=0;weight=13+rng()%4;vcost=300+rng()%200;
   auto path=route(t,100000);
   if(path.empty()){
    hard=false;hscale=10;weight=11+rng()%4;
    pen=330+min(700,iter*15);
    path=route(t,200000);
   }
   if(path.size())t.path=move(path);
   paint(t,1);
   ++cnt;
  }
  active.clear();
  for(int id:order)if(check(tasks[id],28)||id==goal&&tasks[id].path.empty())active.push_back(id);
  if(active.empty()){
   cout<<"solved "<<goal<<" "<<iter<<"it "<<cnt<<" routes "<<clock()/1000.<<endl;return 1;
  }
  if(active.size()>36)break;
 }
 cout<<"failed "<<goal<<" "<<cnt<<" routes "<<clock()/1000.<<endl;return 0;
}

int main(int argc,char**argv){
 setup();offsets();read(argv[1]);
 string name=argv[2];int limit=atoi(argv[3]);
 for(int i=0;i<tasks.size();i++){
  order.push_back(i);auto&t=tasks[i];if(check(t))cout<<i<<" "<<t.n<<" "<<check(t)<<endl;
  if(t.n<151||t.n>154)continue;
  walk(t,[&](int p){if(mask[p]&&mask[p]!=t.n)cout<<"fixed "<<t.n<<" "<<80+X(p)*.1<<","<<44+Y(p)*.1<<endl;},[&](int p){if(vm[p]&&vm[p]!=t.n)cout<<"fixed via "<<t.n<<" "<<80+X(p)*.1<<","<<44+Y(p)*.1<<endl;});
 }
 rng.seed(atoi(argv[4]));
 if(limit&&run(0,limit))save(name,tasks);
 assess(0);cout<<endl;
}
