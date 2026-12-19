from pathlib import Path
s=Path('r4.cpp').read_text()
s=s.replace('if(!ok(v,n))continue;', '''if(!ok(v,n))continue;
   if(l==2 && X(v)>470 && X(v)<855 && Y(v)<410 && n>=41 && n<=45)continue;''')
s=s.replace('for(int n:{28,30,31,32,35,37,38,39,51','''for(auto p:pads[1])if(p.ref=="U9.3"||p.ref=="U6.2"){
  int a=points(p)[0];int b=p.ref=="U9.3"?id(133.6,111.0,0):id(119.4,129.0,0);
  if(via[b])cerr<<"blocked "<<p.ref<<endl;
  add({1,0,.2,x(a),y(a),x(b),y(b)});
  add({1,4,.6858,x(b),y(b),x(b),y(b)});
 }
 for(int n:{28,30,31,32,35,37,38,39,51''')
s=s.replace('if(!p.d&&p.w<2','if(p.ref!="U9.3"&&p.ref!="U6.2"&&!p.d&&p.w<2')
s=s.replace('for(auto t:T)printf','''for(auto t:T){
 if(t.l==4&& (t.n==29||t.n==33||t.n==36||t.n==40) &&(t.a==65.2||t.a==174.8)){
  bool used=false;
  for(auto q:T)if(q.n==t.n&&q.l>0&&q.l!=4&&(hypot(q.a-t.a,q.b-t.b)<.1||hypot(q.c-t.a,q.d-t.b)<.1))used=true;
  if(!used)continue;
 }
 printf''').replace('t.c,t.d);\n}', 't.c,t.d);}\n}')
Path('route.cpp').write_text(s)
