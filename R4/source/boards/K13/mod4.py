from pathlib import Path
p=Path("route.cpp")
s=p.read_text().replace("for(auto e:edges){","vector<Edge>fails;for(auto e:edges){").replace("else cout<<","else fails.push_back(e),cout<<").replace(" cerr<<ok<<",''' for(auto e:fails){
  swap(e.a,e.b);if(e.a<0)swap(e.a,e.b);
  if(search(e,0,350000,360)){add(e,0);ok++;}
  else cout<<"still "<<e.a<<" "<<e.b<<" "<<P[e.a].n<<endl;
 }
 cerr<<ok<<''').replace(" for(int i=0;i<S;i++){"," vobs[pt(62.25,101.4)]=0;for(int i=0;i<S;i++){")
p.write_text(s)
