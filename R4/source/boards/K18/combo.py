from pathlib import Path
s=Path('cross.cpp').read_text().replace('iter=100;hard=true;bend=22;planeCost=50000;', '''hard=false;bend=23;planeCost=355;
 vi pn={5,459,66,460,465,602,224,273,641,463,461}, todo=pn;
 for(iter=0;iter<42;iter++){
  penalty=min(440,62+iter*11);
  if(iter)shuffle(todo.begin(),todo.end(),rng);
  for(int n:todo){
   auto&w=wires[n];w.block(-1);
   if(iter&&w.fails==0&&!w.conflicts(0)){w.block(1);continue;}
   Wire v=route(n,iter%2);
   if(v.fails){cout<<"unreachable "<<n<<endl;return 10;}
   w=move(v);w.block(1);
  }
  todo.clear();
  for(auto &[n,w]:wires)if(!locked.count(n)){
   w.block(-1);if(w.conflicts(22+iter))todo.push_back(n);w.block(1);
  }
  diary<<"repair "<<iter<<" "<<todo.size()<<endl;
  if(todo.empty())break;
 }
 if(!todo.empty())return 5;
 save("seed");
 hard=true;bend=21;planeCost=50000;''').replace('Forest forest;Wire next;', 'wires[n].block(-1);Forest forest;Wire next;')
s=s.replace('diary<<"no forest "<<n<<endl;planeCost=420;\n   next=route(n,0);planeCost=50000;', 'diary<<"no forest "<<n<<endl;next=wires[n];')
Path('combo.cpp').write_text(s)
