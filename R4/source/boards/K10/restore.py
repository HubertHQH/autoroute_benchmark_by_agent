from pathlib import Path
s=Path('v5.cpp').read_text()
s=s.replace('++steps>500000','++steps>(strict?225000:1200000)')
s=s.replace('int main(int argc','''void restore(string input){
 ifstream f(input),g("locked.txt");
 string line;
 while(getline(g,line))getline(f,line);
 int n;double x,y,X2,Y2,w;string l;
 while(f>>n>>x>>y>>X2>>Y2>>w>>l){
  int z=l=="F.Cu"?0:l=="B.Cu"?1:-1;
  int u=lround((x-25)*10)+W*lround((y-25)*10);
  Route r{n};
  if(z==-1)r.pts={u,u+S};
  else{
   int dx=lround((X2-x)*10),dy=lround((Y2-y)*10);
   int d=max(abs(dx),abs(dy));
   for(int j=0;j<=d;j++)r.pts.push_back(u+S*z+j*(dx+W*dy)/d);
  }
  routes[n].push_back(r);mark(r,1);
 }
}
int main(int argc''')
s=s.replace('for(auto [d,n]:order)todo.push_back(n);','''if(argc>9){
  restore(argv[9]);
  for(int i=10;i<argc;i++)todo.push_back(atoi(argv[i]));
 }else for(auto [d,n]:order)todo.push_back(n);''')
s=s.replace('for(int i=9;i+1<argc;i+=2)if(n==atoi(argv[i]))d=atoi(argv[i+1]);','')
s=s.replace('penalty=min(400,35+round*8);','penalty=min(225,90+round*5);')
s=s.replace('if(round)shuffle','if(round)shuffle')
s=s.replace('for(int j=0;j<4;j++)','for(int j=0;j<4;j++)')
s=s.replace('  dump(file);','  dump(file);dump(file+"."+to_string(j));')
Path('route.cpp').write_text(s)
