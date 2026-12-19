from pathlib import Path
s=Path('third.cpp').read_text().replace('third.txt','fourth.txt').replace('short owned','short cost[4*N],vc[N];short owned')
s=s.replace('if(blk[i]&&blk[i]!=p.n)', '''if(min(p.w,p.h)<.32&&nets[p.n].size()>1){
 int r=(p.w>p.h)?1:W;
 int k=(p.w>p.h)?W:1;
 for(int a=-23;a<=23;a++)for(int b=-6;b<=6;b++){
 int j=i+a*r+b*k;
 if(abs(b)<5)mark(cost[j],p.n);
 if(abs(a)<18)mark(vc[j%N],p.n);
 }
 }
 if(blk[i]&&blk[i]!=p.n)''')
s=s.replace('g+(d<4?10:14)','g+(cost[i+dd]&&cost[i+dd]!=n?45:0)+(d<4?10:14)').replace('g+320','g+350+((vc[j]&&vc[j]!=n)?850:0)').replace('l==1?9:l==2?5','l==1?12:l==2?5')
s=s.replace('pl?(vbl[j]', 'pl?(vbl[j]').replace('400000','200000')
s=s.replace('pq.pop(); if(g>st[i].g)continue;', 'pq.pop(); if(g!=st[i].g)continue; st[i].g=-1;')
s=s.replace('22:14','21:13').replace('.42;', '.32;')
Path('fourth.cpp').write_text(s)
