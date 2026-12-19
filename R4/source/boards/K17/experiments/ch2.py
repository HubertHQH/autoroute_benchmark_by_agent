from pathlib import Path
p=Path('route.cpp')
s=p.read_text().replace('void power(){','short anchor[S];\nvoid power(){').replace('g<.205','g<.135').replace('if((!v[i%S]','if(anchor[i%S]==n || (!v[i%S]',1).replace(' fo<<n<<" "<<i%S<<" "<<i%S<<" -1',' if(!anchor[i%S]){anchor[i%S]=n;fo<<n<<" "<<i%S<<" "<<i%S<<" -1',1).replace('mark(i,n,true);\n while','mark(i,n,true);}\n while').replace('h*14/10','h*17/10').replace('if(search1(P[a],P[b],40000))','if(search1(P[a],P[b],45000)||search1(P[b],P[a],80000))')
p.write_text(s)
