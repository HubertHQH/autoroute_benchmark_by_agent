import json,sys,collections,math
nm=json.load(open('nets.json'));rs=collections.defaultdict(lambda:collections.Counter())
for row in open(sys.argv[1]):
 n,l,x,y,u,v,*w=map(float,row.split());n=nm[int(n)]
 if l<0:rs[n]['via']+=1
 else:
  rs[n]['seg']+=1;rs[n]['len']+=math.hypot(x-u,y-v)
  rs[n][int(l)]+=math.hypot(x-u,y-v)
tot=collections.Counter()
for s in rs.values():tot.update(s)
print('Total',tot)
for n in ['GND','+5V','+12V','-12V']+[n for n in rs if 'CLK' in n or n in ['_RST','_RESET']]:print(n,rs[n]['via'],round(rs[n]['len'],2),rs[n]['seg'],*(round(rs[n][k]) for k in range(4)))
print('longest',sorted([(round(s['len']),n,s['via']) for n,s in rs.items()],reverse=True)[:15])
