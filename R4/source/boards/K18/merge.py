from pathlib import Path
s=Path('family.cpp').read_text().replace('max(520,first+165)','max(680,first+165)').replace('max(1450,cost(first,p)+220)','max(1900,cost(first,p)+220)')
s=s.replace('if(!improve)break;', '''if(!improve||round>=4){
    update();
    struct Merge {int a,b,c,g;};
    vector<Merge> merges;
    for(int i=0;i<int(active.size());i++){
     int a=active[i];
     for(int j=0;j<i;j++){
      int b=active[j];
      if(closest(a,b)>1020)continue;
      toggle(a,-1);toggle(b,-1);update();
      int prev=benefit(a);
      for(auto [k,d]:sites[b].data){
       int v=terms[k].cur;
       if(d>=v)continue;
       for(auto [z,u]:sites[a].data)if(z==k)v=min(v,u);
       prev+=max(0,v-d);
      }
      int best=prev-price, pick=-1;
      vi candidates;
      for(int c:{a,b})for(auto [k,d]:sites[c].data){
       if(d>=terms[k].cur)continue;
       for(auto [z,e]:terms[k].opts)if(!touched[z]&&!banned[z]&&e<terms[k].cur){
        touched[z]=true;candidates.push_back(z);
       }
      }
      for(int c:candidates){
       touched[c]=false;
       int score=benefit(c);
       if(score>best)best=score,pick=c;
      }
      toggle(a,1);toggle(b,1);
      if(pick>=0)merges.push_back({i,j,pick,best-prev+price});
     }
    }
    sort(merges.begin(),merges.end(),[](Merge l,Merge r){return l.g>r.g;});
    vi used;
    for(auto [i,j,c,g]:merges){
     int a=active[i],b=active[j];
     if(a<0||b<0)continue;
     bool far=true;
     for(int d:used)if(closest(d,a)<1340||closest(d,b)<1340)far=false;
     if(!far)continue;
     toggle(a,-1);toggle(b,-1);
     if(banned[c]){toggle(a,1);toggle(b,1);continue;}
     active[i]=c;active[j]=-1;toggle(c,1);
     used.push_back(a);used.push_back(b);used.push_back(c);improve=true;
    }
    active.erase(remove(active.begin(),active.end(),-1),active.end());
   }
   if(!improve)break;''')
Path('merge.cpp').write_text(s)
