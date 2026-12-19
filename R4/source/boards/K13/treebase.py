from pathlib import Path
s=Path('engine_PreTree.h').read_text().replace('int hfactor=135;', '''vector<int>seeds[2];
int bbox[2][4];
int hfactor=135;''')
s=s.replace('  for(int i=p.i;i<T;i+=S){','''  if(seeds[h].size()){
   int*bb=bbox[h];bb[0]=W;bb[1]=H;bb[2]=bb[3]=0;
   for(int i:seeds[h]){
    if(!legal(block[i],n)||(hard&&dyn[i]))continue;
    bb[0]=min(bb[0],X(i));bb[1]=min(bb[1],Y(i));bb[2]=max(bb[2],X(i));bb[3]=max(bb[3],Y(i));
    s.g[i]=1;s.parent[i]=-1;s.visited.push_back(i);s.q.push({i,1,0});
   }
   continue;
  }
  for(int i=p.i;i<T;i+=S){''')
s=s.replace('   q.push({j,ng,ng+heur});','''   if(!seeds[h].empty()){
    int*bb=bbox[1-h];int dx=max(0,max(bb[0]-X(j),X(j)-bb[2])),dy=max(0,max(bb[1]-Y(j),Y(j)-bb[3]));
    heur=(10*max(dx,dy)+4*min(dx,dy))*hfactor/100;
   }
   q.push({j,ng,ng+heur});''')
Path("engine.h").write_text(s)
