exec(open('ct.py').read().split('for net in')[0])
F=open('groups.txt','w')
gr=0
for net in [87,99,1]:
 seen=set()
 for p in [p for p in b.GetPads() if p.GetNetCode()==net]+[t for t in b.GetTracks() if t.GetNetCode()==net and t.GetClass()=='PCB_VIA']:
  if p.m_Uuid.AsString() in seen:continue
  items=c.GetConnectedItems(p)
  gr+=1
  count=0
  for i in items:
   seen.add(i.m_Uuid.AsString())
   if i.GetClass() not in ['PCB_VIA','PAD']:continue
   typ=8 if i.GetClass()=='PCB_VIA' or i.IsOnLayer(4) else 0 if i.IsOnLayer(0) else 3
   x,y=i.GetPosition()
   print(net,gr,x/1e6,y/1e6,typ,file=F)
   count+=1
  seen.add(p.m_Uuid.AsString())
  print(net,gr,count)
F.close()
