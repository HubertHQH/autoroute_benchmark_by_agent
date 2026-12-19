from pathlib import Path
f=Path('pairs.py').read_text().replace('(x,26.5),(vx,26.6)','(x,26.85),(vx,26.95)')
f=f.replace('def make():','''
tied=[]
def grounds():
 tied.clear()
 for i,y in enumerate([38.19798,34.12298]):
  via(1,100.55,y)
  line(1,1,(100.55,y),(101.93,y),w=.23)
  tied.extend([f'U40{i+1}.{j}' for j in (3,8)])
 for x,p in [(115.35,45),(116.85,51)]:
  via(1,x,26.53)
  line(1,0,(x,25.45),(x,26.53),w=.22)
  tied.append(f'J701.{p}')
 for p,x in [('D401',99.35),('D402',102.35)]:
  line(1,0,(x,66.91),(x,67.77),w=.2)
  tied.append(p+'.8')
 line(1,1,(95.97,74.81),(95.97,75.67),w=.2)
 tied.append('D403.3')
 line(1,1,(126.21,47.5),(129.29,47.5),w=.18)
 tied.append('Module301.8')
 for a,b in [(1,3),(71,73),(73,75)]:
  x=104.35+(a-1)*.25
  line(1,0,(x,25.45),(x+.5,25.45),w=.25)
  tied.append(f'J701.{a}')
 for a,b in [(2,4),(12,14),(16,18),(70,72)]:
  x=104.6+(a-2)*.25
  line(130,0,(x,33),(x+.5,33),w=.45)
  tied.append(f'J701.{a}')
 for a in [77,81,85]:
  y=61.5+(a-77)*.2
  line(97,1,(129.29,y),(129.29,y+.4),w=.3)
  tied.append(f'Module301.{a}')
 Path('tied.txt').write_text(' '.join(tied))
def make():''').replace('ether();pcie()','ether();pcie();grounds()')
Path('fixed.py').write_text(f)
a=Path('combined.cpp').read_text()
a=a.replace('skip[n]=true;', 'skip[n]=!plane(n);').replace('for(int n=1;n<500;n++){if(skip[n])continue;', '''ifstream tied("tied.txt");vector<string> linked;while(tied>>record)linked.push_back(record);
 for(int n=1;n<500;n++){if(skip[n])continue;''').replace('if(a.l!=2&&a.id!=','if(find(linked.begin(),linked.end(),a.id)==linked.end()&&a.l!=2&&a.id!=')
Path('router.cpp').write_text(a)
