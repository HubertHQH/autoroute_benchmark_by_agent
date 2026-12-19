import json,collections
P=json.load(open('pads.json'))
print(collections.Counter((p[1],p[9],p[11]) for p in P if p[0] in [1,10]))
for p in P:
 if p[9]!=3 and (p[6]>2 or p[7]>2) or p[0]==0 or p[1].startswith('usb'):print(*p[:12])
