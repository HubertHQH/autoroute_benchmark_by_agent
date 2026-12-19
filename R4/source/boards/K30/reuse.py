from pathlib import Path
s=Path('opt.h').read_text().replace('#include "neg.h"','#include "neg.h"\nint plated[S];').replace('V[prev%S].own>0?1:viaCost','(V[prev%S].own>0||plated[prev%S]==e.n)?1:viaCost').replace('if(T[p].own&&T[prev].own)len=1;', 'if(T[p].own&&T[prev].own){len=0;last=0;dir=0;}')
Path('re_opt.h').write_text(s)
s=Path('local.h').read_text().replace('#include "opt.h"','#include "re_opt.h"').replace('if(T[p].own&&T[q].own)len=1;', 'if(T[p].own&&T[q].own)return 0;').replace('&&pass(v,n)&&v.own>=0&&(soft||!v.occ)','&&(plated[r]==n||pass(v,n)&&v.own>=0&&(soft||!v.occ))').replace('int vc=(v.own?1:viaCost)+(v.occ?soft*4:0);','int vc=plated[r]==n?1:(v.own?1:viaCost)+(v.occ?soft*4:0);')
s=s.replace('int prev=-1;','''int prev=-1;
 if(bynet[n].size()>=2&&hc==0){
 for(int j:bynet[n]){
 auto&pp=E[j].P;
 for(int t=0;t<pp.size();t+=4){
 int p=pp[t];int x=X(p),y=Y(p);
 int w=min(11,radius),l=max(-604,x-w),h=min(604,x+w);
 for(int j=max(-861,y-w);j<=min(861,y+w);j++)fill(mask+id(l,j),mask+id(h,j)+1,stamp);
 }
 }
 }''')
Path('re_local.h').write_text(s)
s=Path('move.cpp').read_text().replace('#include "local.h"','#include "re_local.h"').replace('init();masks();links();restore(argv[1]);','init();masks();links();restore(argv[1]);for(auto&a:A)if(a.d&&a.n>2)plated[a.p]=a.n;')
Path('reuse.cpp').write_text(s)
s=Path('tree.py').read_text().replace('def tree(n,es):','plated={(int(n),grid(gx/5,gy/5)) for n,x,y,w,h,s,d,l,b,c,t,k,gx,gy,u,v in geo if d and n>2}\ndef tree(n,es):').replace('adj[r][r+S*j]=adj[r+S*j][r]=260','adj[r][r+S*j]=adj[r+S*j][r]=0 if (n,r) in plated else 260')
Path('tree2.py').write_text(s)
