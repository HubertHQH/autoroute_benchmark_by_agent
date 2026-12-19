from pathlib import Path
s=Path('power.py').read_text()
s=s.replace('edges[x,y,l].append((d,(X,Y,l)))\n    edges[X,Y,l].append((d,(x,y,l)))','''steps=round(max(abs(X-x),abs(Y-y))*10)
    p=(x,y,l)
    for i in range(1,steps+1):
     q=(round(x+(X-x)*i/steps,1),round(y+(Y-y)*i/steps,1),l)
     edges[p].append((d/steps,q))
     edges[q].append((d/steps,p))
     p=q''')
s=s.replace("if p[0]==n and p[5]=='*.Cu':","""if p[0]==n and p[5]!='*.Cu':
    g=round(p[1],1),round(p[2],1),p[5]
    for u in list(edges):
     if u[2]==p[5] and abs(u[0]-p[1])<=p[3]/2+.05 and abs(u[1]-p[2])<=p[4]/2+.05:
      edges[u].append((math.dist(u[:2],g[:2]),g))
      edges[g].append((math.dist(u[:2],g[:2]),u))
   if p[0]==n and p[5]=='*.Cu':""")
Path('power.py').write_text(s)
