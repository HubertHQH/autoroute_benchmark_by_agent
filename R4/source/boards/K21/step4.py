s=open('third.cpp').read().replace('r3.txt','r4.txt').replace('f3.txt','f4.txt')
s=s.replace('weight=16,vcost=420','weight=16,vcost=230')
s=s.replace('int main(){','int main(int argc,char**argv){ if(argc>1)vcost=atoi(argv[1]);')
s=s.replace('stable_sort(tasks', '''for(auto &t:tasks)if(t.b>=0){
  auto &a=ps[t.a],&b=ps[t.b];
  if(t.d<=200)t.d-=9000;
  else if(t.d>900){
    auto inner=[](Pad &p){
      if(p.ref.find("U1.")==0)return int(min(140-abs(p.x-500),140-abs(p.y-360)));
      if(p.ref.find("U2.")==0)return int(min(60-abs(p.x-155),60-abs(p.y-400)))*2;
      return 0;
    };
    t.d=t.d/4+1000-max(inner(a),inner(b))*atoi(argv[2]);
  }
 }
 stable_sort(tasks''')
open('fourth.cpp','w').write(s)
