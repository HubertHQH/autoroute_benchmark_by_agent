from metrics import net
from collections import defaultdict
d=defaultdict(list)
for s in open('pads.txt'):
 a=s.split();n=int(a[0])
 if not n or len(a)<14:continue
 d[n].append((a[1],a[2],float(a[3]),float(a[4]),a[11]))
for n in (66,224,273,459,460,461,463,465,602,641,42,55,76,575,576,579,582,583,584,586,587,588,589,625,628,633,640,550,551):
 print(n,net[n],' '.join(f'{r}({x:.1f},{y:.1f})'+('*' if s=='2' else '') for r,k,x,y,s in d[n] if n!=459 or r.startswith(('R','U','L','Q'))))
