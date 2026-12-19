from pathlib import Path
s=Path('path.cpp').read_text()
s=s.replace('bool hard=false;', 'bool hard=false; int variant=0; int planeVia=280;').replace('power?175:vc','power?planeVia:vc').replace('a.w>=2&&a.h>=2&&a.n==1?0:.21','.215')
s=s.replace('while(!q.empty()){','while(!q.empty()&&changed.size()<(hard?280000:750000)){')
s=s.replace('if(bend&&abs(a%W-pr[i]%W)+abs(a%N/W-pr[i]%N/W)<=1)bend+=55;', '''if(bend){
    int prev=pr[i],dot=(i%W-prev%W)*(a%W-i%W)+(i%N/W-prev%N/W)*(a%N/W-i%N/W);
    if(dot<=0)bend+=75;
    if(hard&&pr[prev]>=0&&prev-pr[prev]!=i-prev)bend+=20;
   }''')
s=s.replace('int a=p[j].id();if(X(a)', '''int a=p[j].id();
  if(p[j].n==1&&p[j].l==1&&p[j].w>=2.0){
   int dx=(p[j].w/2-.10)/S,dy=(p[j].h/2-.10)/S;
   for(int x=-dx;x<=dx;x++){res.push_back(a+x+dy*W);res.push_back(a+x-dy*W);}
   for(int y=-dy;y<=dy;y++){res.push_back(a+dx+y*W);res.push_back(a-dx+y*W);}
  }
  if(X(a)''').replace('power&&pp.size()>=4','power&&pp.size()>=4&&i!=223')
s=s.replace('addpad(first);left.erase','if(variant)first=left[(variant-1)%left.size()]; addpad(first);left.erase')
s=s.replace('stable_sort(left.begin(),left.end(),','if(variant)shuffle(left.begin(),left.end(),mt19937(variant));else stable_sort(left.begin(),left.end(),')
s=s[:s.index('int main(')]
Path('polish.cpp').write_text(s+Path('end.cpp').read_text())

