import sys
p=[a.split() for a in open("pad") if " U1 " in a and "fid" not in a]
d={(float(x),float(y)):int(n) for n,x,y,*r in p}
for y in sorted(set(y for x,y in d)):print(y,' '.join(('%3s'%d.get((x,y),'.')).replace('  2','  G') for x in sorted(set(x for x,y in d))))
