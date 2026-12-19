exec(open('nettest.py').read().split('print(')[0])
print('filling',flush=True)
b.BuildConnectivity()
f=k.ZONE_FILLER(b);print(f.Fill(b.Zones()))
b.BuildConnectivity()
c=b.GetConnectivity()
c.RecalculateRatsnest()
print('unc',c.GetUnconnectedCount(False),flush=True)
for net in [87,99,1]:
 ps=[p for p in b.GetPads() if p.GetNetCode()==net]
 seen=set()
 for p in ps:
  if str(p.m_Uuid.AsString()) in seen:continue
  items=c.GetConnectedItems(p)
  seen.update(str(i.m_Uuid.AsString()) for i in items)
  print(net,len(items),collections.Counter(i.GetClass() for i in items),p.GetParentFootprint().GetReference())
  seen.add(str(p.m_Uuid.AsString()))

