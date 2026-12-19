import json,sys
from base import pads
def fmt(i):
 x,y=i['pos'].values()
 k=min(range(len(pads)),key=lambda k: abs(pads[k][2]-x)+abs(pads[k][3]-y))
 return f"{k} {i['description']} {x},{y}"
d=json.load(open(sys.argv[1]+'.json',encoding='utf8'))
for e in d['unconnected_items']:print(' - '.join(map(fmt,e['items'])))

