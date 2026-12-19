s=open('restricted.cpp').read().split('int main(')[0]
s=s.replace('if(!t.path.empty()&&!check(t))continue;','if((t.n>=151&&t.n<=154)||!t.path.empty()&&!check(t))continue;')
s=s.replace('vector<int> active{goal};','vector<int> active;for(int i:order)if(check(tasks[i]))active.push_back(i);')
s+=r'''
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
'''
open('force.cpp','w').write(s)
