s=open("core.h").read()
s=s.replace("Path search(Job &t){","Path search(Job &t,int start=-1,int stop=-1){").replace("Pad a=A[t.i],b=ground?Pad{}:A[t.j];","""Pad a=A[t.i],b=ground?Pad{}:A[t.j];
 if(start>=0)a.p=start%S,a.m=4+start/S;
 if(stop>=0)b.p=stop%S,b.m=4+stop/S,ground=false;
 """)
s=s.replace("((fm[k]&(u/S==0?1:u/S==5?2:0))||fm[k]==3?0:viaCost)","((fm[k]>=4?u/S==fm[k]-4:((fm[k]&(u/S==0?1:u/S==5?2:0))||fm[k]==3))?0:viaCost)")
s=s.replace("if(l!=1&&(p.m==3||(!l&&p.m==1)||(l==5&&p.m==2)))","if(p.m>=4?p.m==l+4:l!=1&&(p.m==3||(!l&&p.m==1)||(l==5&&p.m==2)))")
s=s.replace('if(valid(u,n)&&add(k,u,1,-1))','if(valid(u,n)&&(!hard||!occ[u].cnt)&&add(k,u,1,-1))')
s=s.replace('if(!valid(v,n)||(hard&&occ[v].cnt))','if(!valid(v,n)||(hard&&occ[v].cnt))')
s=s.replace('int vc=ownVia[p]?8:', 'int vc=ownVia[p]?8:')
s=s.replace('int am=iter<10?6:12;', 'int am=iter<12?12:20;')
s=s.replace('if(occ[u].cnt){\n int am','if(occ[u].cnt){\n int am')
s+=open('more.cpp').read().split('int main(')[0].split('\n',1)[1]
open('lc.h','w').write(s)
