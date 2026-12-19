#define main fullmain
#include "next.cpp"
#undef main
int main(){
 init();
 for(int n:order){
  auto&t=nets[n];route(t,false);
  if(t.fail)for(auto&e:t.edges)if(e.path.empty()){
    for(int i:{e.i,e.j})if(i!=-1){
      auto&p=pads[i];cerr<<n<<" "<<t.name<<" "<<i<<" "<<p.ref<<" "<<p.num<<" "<<xx(p.p)<<" "<<yy(p.p)<<" fix "<<occ[t.k][p.p].fixed<<"\n";
    }
  }
 }
 save("b2");
}

