s=open('trim.cpp').read()
s=s.replace('if(!t.path.empty()&&!check(t))continue;', 'if(!t.path.empty()&&!check(t)||t.n>=151&&t.n<=154)continue;')
s=s.replace('for(int id:bad)if(!run(id,limit)){ok=false;break;}','''shuffle(bad.begin(),bad.end(),rng);
  for(int id:bad)if(!run(id,limit)){ok=false;break;}
  if(ok){
   int v=0,w=0,tot=0;
   for(auto&t:tasks){
    walk(t,[&](int p){tot++;},[&](int p){v++;});
    walk(copy[&t-&tasks[0]],[&](int p){tot--;},[&](int p){w++;});
   }
   if(v-w>2||tot>250)ok=false;
  }''')
s=s.replace('28)||id', '63)||id').replace('330+min(700,iter*15)','90+min(380,iter*6)')
s=s.replace('for(int r:todo){','sort(todo.begin(),todo.end());todo.erase(unique(todo.begin(),todo.end()),todo.end());for(int r:todo){')
s=s.replace('if(active.size()>36)break;', 'if(active.size()>60)break;')
open('refine.cpp','w').write(s)
