from pathlib import Path
p=Path('fine.cpp').read_text().replace('l?l:4095,n,l?2:1','l<0?13:l?l:4095,n,l>0?2:1').replace('double step,offx','bool blind=true;double step,offx')
p=p.replace('int test(int i){','''int viaType(int i){
 if(test(i)==3)return 1;
 if(!blind||(i/N!=0&&i/N!=2))return 0;
 Point p=pos(i);
 if(p.x<169||p.x>199||p.y<75||p.y>104)return 0;
 for(int j:bins[int(p.x)][int(p.y)]){
 auto &s=shapes[j];if(!(s.l&13))continue;
 if(s.n==n){
 if(s.kind==1&&s.near(p,.23))return 0;
 if(s.kind==0&&s.near(p,.267))return 0;
 continue;
 }
 if(s.near(p,.225+s.space))return 0;
 }
 return 2;
 }
 int test(int i){''')
p=p.replace('if(test(i)==3){','int vt=viaType(i);if(vt){').replace('if(i/N!=j)push(side,i,i%N+j*N,g+scale*30);','if(i/N!=j&&(vt==1||j==2||j==0))push(side,i,i%N+j*N,g+scale*(vt==1?30:45));')
p=p.replace('track(n,0,pos(p[j]),pos(p[j]),.45,true);','track(n,viaType(p[j])==2?-2:0,pos(p[j]),pos(p[j]),.45,true);')
p=p.replace('fine.log','blind.log').replace('fail.txt','bfail.txt').replace('for(int s:{20,40})','for(int s:{10,20,40})').replace('Route r(n,s);auto p=r.search(a,b,200000,1.55);','Route r(n,s);if(s==10){r.offx=.0355;r.offy=-.0395;}auto p=r.search(a,b,500000,1.3);')
Path('blind.cpp').write_text(p)
p=Path('board.py').read_text().replace('  if int(l)==0:', '''  if int(l)<0:
   s=f'via blind (at {x} {y}) (size {w}) (drill 0.2) (layers "F.Cu" "In{abs(int(l))}.Cu")'
  elif int(l)==0:''')
Path('board.py').write_text(p)
