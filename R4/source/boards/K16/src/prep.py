from pathlib import Path
s=Path('quick.cpp').read_text().split('void commit')[0]
s=s.replace('a>178||','a>(b<139?179.35:178.48)||').replace('if((a<65.55','if(a>178.08&&min(abs(b-121.625),abs(b-126.375))<.68)tr[u]=tr[u+S]=tr[u+2*S]=via[u]=-1;\n if((a<65.55')
s=s.replace('int tr[N]', 'int anchor[N];int tr[N]').replace('if(dc<.2286', '''if(n==192 && (p.z==3||p.ref=="U17.0"||p.ref=="U18.0"||p.ref=="U19.0"||p.ref=="U21.0")&&dc<-.05)anchor[u]=1;
 if(dc<.2286''')
Path('neg.cpp').write_text(s)
