from pathlib import Path
s=Path('second.cpp').read_text().replace('?.384:.333','?.39:.338').replace('12.008','12.007').replace('13.993','13.996')
s=s.replace('bool route(Task task)','bool route(Task task,int trial=0)').replace('if(min(A.w,A.h)>min(B.w,B.h))','if((min(A.w,A.h)>min(B.w,B.h))!=(trial==1))')
s=s.replace('16+min(x,y)*7','(trial?22:14)+min(x,y)*(trial?9:6)').replace('230000','400000').replace('l==1?3:l==2?1','l==1?9:l==2?5').replace('!route(t)','!route(t)&&!route(t,1)')
s=s.replace('short blk','short owned[N*4]; short blk')
s=s.replace('if(pl?(vbl[j]==0||vbl[j]==n)', 'if(pl?(vbl[j]==0||vbl[j]==n||owned[i]==n)').replace('if(pl)path.push','if(pl&&owned[end]!=n)path.push')
s=s.replace('nv+=via;', 'nv+=via;if(pl){owned[i]=n;if(via)for(int t=0;t<4;t++)owned[i%N+N*t]=n;}')
s=s.replace('second.txt','third.txt')
Path('third.cpp').write_text(s)
