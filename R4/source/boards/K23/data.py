exec(open('info.py').read().split("print('board'")[0])
print([(z.GetNetname(),list(z.GetLayerSet().CuStack()),box(z)) for z in b.Zones() if not z.GetIsRuleArea()])
print(collections.Counter((tuple(z.GetLayerSet().CuStack()),z.GetDoNotAllowTracks(),z.GetDoNotAllowVias(),z.GetDoNotAllowZoneFills()) for z in b.Zones()))
print([(f.GetReference(),len(f.Zones())) for f in b.GetFootprints() if len(f.Zones())])
print(collections.Counter((p.GetNetClassName(),p.GetNetCode()) for p in list(b.GetPads())[:5]))
print([(p.GetNetCode(),p.GetNetname()) for p in b.GetPads() if p.GetNetname()=='GND'][:1])
print([(p.GetParentFootprint().GetReference(),p.GetNumber(),box(p)) for p in b.GetPads() if p.GetShape()==6][:20])
print([(i.GetNetCode(),i.GetNetname()) for i in list(b.GetNetsByNetcode().values())[:6]])

