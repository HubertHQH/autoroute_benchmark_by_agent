from matched import *
for _ in range(360):
 todo=[]
 for d in sorted(root.glob('K??')):
  for part in ['strict','result']:
   if (d/(part+'.time.json')).exists():continue
   if not (d/(part+'.stats.json')).exists():todo.append(d.name);continue
   cfg=load(d/'selection.json')
   if part=='result' and cfg['strict']==cfg['result'] and (d/'strict.time.json').exists():
    if not board(d/part).read_bytes()==board(d/'strict').read_bytes():todo.append(d.name);continue
    for ext in ['.time.json','.log','.json']:shutil.copyfile(d/('strict'+ext),d/('result'+ext))
   else:matched(d,part)
 if not todo:break
 time.sleep(4)
