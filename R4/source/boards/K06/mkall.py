s=open('clo.cpp').read().replace('if(b.net<2)','if(b.net<1)').replace('for(int n=2','for(int n=1').replace('r<50','r<80').replace('int p=b.pos();\n  for','int p=b.pos();if(b.net==1&&b.y<78.5)p+=5*W;\n  for')
s=s.replace('if(blobs[u].size()<blobs[v].size())','if(blobs[u].size()<blobs[v].size())').replace('12*max(u,v)+5*min(u,v)','11*max(u,v)+4*min(u,v)').replace('clo"+','all"+')
s=s.replace('if(par[p]!=-1&&abs(p-par[p])!=N&&p-par[p]!=off[k])c+=32;', '''if(par[p]!=-1&&abs(p-par[p])!=N&&p-par[p]!=off[k]){
    int dot=(X(p)-X(par[p]))*(X(q)-X(p))+(Y(p)-Y(par[p]))*(Y(q)-Y(p));
    c+=dot>0?34:dot==0?110:300;
   }''').replace('if(r>1)','if(r>1)').replace('r*10','r*6')
open('all.cpp','w').write(s)
