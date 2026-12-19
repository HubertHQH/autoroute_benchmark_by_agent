import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k,collections,glob,re,os,json,shutil
fn=glob.glob('input/*pcb')[0]
s=open(fn,encoding='utf8').read()
names={x.strip('"'):int(i) for i,x in re.findall(r'^  \(net (\d+) (.*)\)$',s,re.M)}
print(len(names))
shutil.copy(fn,'test.kicad_pcb');shutil.copy(fn[:-3]+'pro','test.kicad_pro')
b=k.LoadBoard(os.path.abspath('test.kicad_pcb'))
d=collections.Counter();cnt=collections.Counter()
out=open('pads','w')
for f in b.GetFootprints():
 for p in f.Pads():
  x,y=p.GetPosition();w,h=p.GetSize();a=p.GetOrientationDegrees()%180
  ds=p.GetDrillSize();sh=p.GetShape()
  r=min(w,h)/2 if sh in (k.PAD_SHAPE_CIRCLE,k.PAD_SHAPE_OVAL) else 0
  if a==90:w,h=h,w
  d[sh,a]+=1
  nm=p.GetNetname()
  n=names.get(nm,0)
  if nm and not n:print('missing',nm)
  l=15 if ds.x else 1 if p.IsOnLayer(k.F_Cu) else 8
  print(n,l,x/1e6,y/1e6,w/1e6,h/1e6,r/1e6,ds.x/1e6,a,f.GetReference()+'.'+p.GetNumber(),file=out)
  cnt[n]+=1
print(d,cnt.most_common(30),sum(cnt.values()),len(cnt))
out.close()
json.dump({v:k for k,v in names.items()},open('names.json','w'))
