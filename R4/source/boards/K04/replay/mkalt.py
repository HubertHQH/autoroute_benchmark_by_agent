s=open('manual.cpp').read()
s=s.replace('  if(mode==3)continue;', '''  if(mode==3)continue;
  if(r==139&&getenv("ALT15"))edges[r].b=edges[110].b;
  if(r==140&&getenv("ALT82"))for(auto pad:nets[82])if(pads[pad].ref=="U3.14")edges[r].a=pad;''')
s=s.replace('if(edges[i].n!=n||edges[i].a!=a||edges[i].b!=b)return 3;', 'if(edges[i].n!=n)return 3;edges[i].a=a;edges[i].b=b;')
open('alt.cpp','w').write(s)
