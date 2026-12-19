import math,sys,re,collections
s=open('test.kicad_pcb',encoding='utf8').read()
names={int(n):name.strip('"') for n,name in re.findall(r'^  \(net (\d+) (.*)\)$',s,re.M)}
def stats(file):
 dist=collections.Counter();vs=collections.Counter();layers=collections.defaultdict(collections.Counter)
 for l in open(file):
  n,x,y,a,u,v,b,*w=l.split();n=int(n)
  if a!=b:vs[n]+=1
  else:
   d=math.hypot(float(x)-float(u),float(y)-float(v));dist[n]+=d;layers[n][a]+=d
 return dist,vs,layers
if __name__=='__main__':
 d,v,l=stats(sys.argv[1])
 print('total',sum(d.values()),sum(v.values()))
 for n,name in names.items():
  if re.search('HTX|AUX|D[+-]$|USB.*D[PM]|(TX|RX|CLK|CK|DQS|LANE)[0-9]?_?[PN]$|DQS|DCLK|SCK[01]',name,re.I) and d[n]:
   print(n,name.split('/')[-1],round(d[n],2),v[n],', '.join('%s %.1f'%e for e in l[n].items() if e[1]>1.))
 print('longest',[(n,names[n].split('/')[-1],round(s,1),v[n]) for n,s in d.most_common(18)])
 print('power',[(n,name) for n,name in names.items() if not name.startswith(('/','Net-')) and (re.match('[0-9+]|V|IPS',name) or 'VCC' in name or '5V' in name)])
