import sys,collections,json
a=json.load(open('pads.json')); d=collections.defaultdict(list)
for s in open(sys.argv[1]):
 v=s.split()
 if len(v)==9 and v[1]=='net':d[v[0]].append(v)
 elif v[0]=='empty':print(v)
for k,arr in d.items():
 v=arr[len(arr)//2];i,j=map(int,v[4].split('->'));print(k,a[i][2],a[i][0],a[j][0] if j!=-1 else 'pwr',len(arr),v[6:])
