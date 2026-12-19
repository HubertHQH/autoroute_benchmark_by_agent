from pathlib import Path
a=Path('first.cpp').read_text()
a=a.replace('p.w*.5+2.1','p.w*.5+pad').replace('p.w*.5-2.1','p.w*.5-pad').replace('p.h*.5+2.1','p.h*.5+pad').replace('p.h*.5-2.1','p.h*.5-pad').replace('int n=p.n?p.n:-1;', 'int n=p.n?p.n:-1;double pad=p.c>.3?2.1:.45;')
a=a.replace('ofstream out("routes.txt"),lg("route.log");','#include <sstream>\n#include <cstring>\nostringstream out,lg; Cell base[L*N];')
a=a.replace('int main(){','int main(){').replace('pads.push_back(p);','pads.push_back(p);').replace('vector<Task> jobs;', '''for(Pad p:pads){
 if(p.id.find("Module")==0&&p.d==0&&net[p.n].size()>1){
 Pad s=p;s.w=1.25;s.h=.13;stamp(s);}
 }
 vector<Task> jobs;''')
a=a.replace('1.5});','4.5});').replace('max(dx,dy)*12+min(dx,dy)*5','max(dx,dy)*15+min(dx,dy)*6').replace('190000','70000')
a=a[:a.index(' stable_sort')]+'''
 memcpy(base,m,sizeof m);
 int best=0;
 for(int round=0;round<16;round++){
 memcpy(m,base,sizeof m);
 out.str("");lg.str("");
 stable_sort(jobs.begin(),jobs.end(),[](auto&a,auto&b){return a.priority<b.priority;});
 int done=0;for(auto &t:jobs){if(route(t.a,t.b))done++;else {
 lg<<t.a.n<<" "<<t.a.id<<" "<<t.b.id<<" "<<t.a.name<<endl;
 t.priority*=.68;
 }}
 printf("%d: %d/%zu\\n",round,done,jobs.size());fflush(stdout);
 if(done>best){best=done;ofstream("routes.txt")<<out.str();ofstream("route.log")<<lg.str();}
 if(done==jobs.size())break;
 }
}
'''
Path('router.cpp').write_text(a)
