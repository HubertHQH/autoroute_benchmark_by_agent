from pathlib import Path
s=Path('first.cpp').read_text().replace('14+S','14.015+S').replace('12+S','12.015+S').replace('x-14)','x-14.015)').replace('y-12)','y-12.015)')
s=s.replace('fixed&&dist<.32','fixed&&dist<.26&&p.ref!="U1.GND"').replace('12+min(x,y)*5','16+min(x,y)*7').replace('80000','230000').replace('g+420','g+320').replace('l==1?6:l==2?2','l==1?3:l==2?1')
s=s.replace('short *bl=', '''if(min(A.w,A.h)>min(B.w,B.h))swap(A,B),b=B.i();
 short *bl=''')
s=s.replace('priority_queue<Item>pq;', '''if(B.l!=15&&bl[b+(B.l==1?0:3)*N]&&bl[b+(B.l==1?0:3)*N]!=n) {cout<<"blocked "; return false;}
 priority_queue<Item>pq;''')
s=s.replace('for(int j=0;j<N;j++){','''for(auto p:P)if(p.n&&p.l!=15){
 int i=p.i()+N*(p.l==1?0:3);
 if(blk[i]&&blk[i]!=p.n)cout<<"bad "<<p.ref<<endl;
 }
 for(int j=0;j<N;j++){''')
s=s.replace('tasks.push_back({n,a,b,best});','''double scale=1;
 if(min({P[a].w,P[a].h,P[b].w,P[b].h})<.31)scale=.42;
 if((n>=117&&n<=125)||n==47||n==72||n==127||n==128)scale*=.33;
 tasks.push_back({n,a,b,best*scale});''')
s=s.replace('path.txt','second.txt')
Path('second.cpp').write_text(s)
