from pathlib import Path
s=Path('joint.cpp').read_text()
s=s.replace('int fails=0','int loss=0;int fails=0')
s=s.replace('if(plane?goal[a]:(c==t.c&&(t.drill||a/M==t.l))){end=a;usevia=false;break;}','''if(plane&&goal[a]){
   int d=goal[a]-1;
   int extra=d/7;
   if(t.r[0]=='C'||t.r[0]=='U'||t.r[0]=='I')extra=d/3+max(0,d-260);
   else if(t.r=="J9")extra=d/5+max(0,d-360);
   if(e.g+extra<best){end=a;usevia=false;best=e.g+extra;}
   continue;
  }
  if(!plane&&c==t.c&&(t.drill||a/M==t.l)){end=a;usevia=false;break;}''')
s=s.replace('int pc=planeCost;', '''int pc=planeCost;
    if(t.r=="U3"||t.r[0]=='C')pc=pc*88/100;
    if(n==463||n==465||n==224)pc=min(pc,290);
    if(n==5&&t.r.substr(0,2)=="IC")pc=min(pc,190);''')
s=s.replace('int last=0;','int last=0; int avail=usevia?1:goal[end];')
s=s.replace('path.push_back(a);w.pts.push_back(a);goal[a]=1;', 'path.push_back(a);w.pts.push_back(a);goal[a]=plane?avail:1;')
s=s.replace('last=b-a;w.len+=(abs(last)==1||abs(last)==W)?10:14;', 'last=b-a;int step=(abs(last)==1||abs(last)==W)?10:14;w.len+=step;avail+=step;')
s=s.replace('if(usevia)w.addvia(end%M);','''if(usevia)w.addvia(end%M);
 if(plane){
  bool sens=t.r[0]=='U'||t.r[0]=='C'||t.r[0]=='I';
  w.loss+=avail/(sens?5:15)+max(0,avail-(sens?350:560))*(sens?2:1);
 }''')
s=s.replace('return w.len+int(w.vias.size())*price','return w.len+w.loss+int(w.vias.size())*price')
s=s.replace('for(int i=-5;i<=5;i++)for(int j=-5;j<=5;j++){','''int r=n==42?10:7;
   for(int i=-r;i<=r;i++)for(int j=-r;j<=r;j++){''')
s=s.replace('if(d<=7)obs[a+q]=-1;','''if(n==42){
     bool trunk=fy(a)>115.3&&fx(a)>116.9;
     if(d<(trunk?40:12))obs[a+q]=-1;
     if(d<(trunk?75:30))vo[c+q]=-1;
    }else if(n==625||n==628){
     if(d<14)obs[a+q]=-1;
     if(d<30)vo[c+q]=-1;
    }else if(d<=7)obs[a+q]=-1;''')
s=s.replace('k<6','k<5')
s=s.replace('planes[n]?550','planes[n]?720')
s=s.replace('planeCost=k%2?365:420','planeCost=k%2?475:510')
s=s.replace('if(!v.fails&&quality(v,n)<quality(w,n))','if(!v.fails&&quality(v,n)<quality(w,n))')
s=s.replace('auto seedpad=', 'auto seedpad=')
s=s.replace('for(int i:idx)if(!v[i].drill)search(w,v[i],true);', '''if(order<=1||order==3) {
    vector<int> density(v.size());
    for(int i:idx)for(int j:idx)if(i!=j){
     int d=closest(v[i].c,v[j].c);
     density[i]+=max(0,280-d)*(v[i].l!=v[j].l?2:1);
    }
    stable_sort(idx.begin(),idx.end(),[&](int i,int j){return density[i]>density[j];});
   }
   for(int i:idx)if(!v[i].drill)search(w,v[i],true);''')
Path('pdn.cpp').write_text(s)
