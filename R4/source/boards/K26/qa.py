from pathlib import Path
import math,csv,sys,json,re
from collections import Counter
from verify import getdata,writepairs
def qa(tag):
 original=next(Path('input').glob('*pcb')).read_bytes().rstrip()[:-1]
 board=Path('submit',tag+'.kicad_pcb')
 data,nets,via,total,h=getdata(board,original);writepairs(tag,data,nets)
 s=board.read_bytes()[len(original):].decode()
 pads=[a for a in map(str.split,open('pads')) if a[11]!='0']
 hits=[]
 for m in re.finditer(r'^  \(via (blind )?\(at (\S+) ([^\)]+)\).*?\(net (\d+)\)',s,re.M):
  x,y=map(float,m.group(2,3))
  for p in pads:
   if p[0]!=m[4] or p[11]=='3' or (m[1] and p[11]=='2'):continue
   if float(p[3])<=x<=float(p[5]) and float(p[4])<=y<=float(p[6]):
    hits.append((p[12],p[13],nets[int(m[4])],x,y,'F-In2' if m[1] else 'F-B'))
 with open(tag+'-pad-vias.csv','w',encoding='utf-8-sig',newline='') as f:
  w=csv.writer(f);w.writerow(['Ref','Pad','Net','X_mm','Y_mm','Layers']);w.writerows(hits)
 print('via centers inside own pad bounding box',Counter(p[0] for p in hits))
 pairs=list(csv.DictReader(open(tag+'-pairs.csv',encoding='utf-8-sig')))
 for key in ('DQS','GTX','FMC_IO','GTR_REFCLK','CK'):
  subset=[row for row in pairs if key in row['Pair']]
  if subset:print(key,len(subset),max(subset,key=lambda row:float(row['AbsDifference_mm'])))
 print('copper segments',sum(d[1] for d in data.values()),'zones',s.count('(zone (net '),'added via count',sum(via.values()),'output file SHA256',h)
if __name__=='__main__':qa(sys.argv[1])

