import wx,os,sys
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath('work.kicad_pcb'))
zlist=b.Zones()
fill=k.ZONE_FILLER(b)
fill.Fill(zlist)
for z in zlist:
 if z.GetIsRuleArea():continue
 pol=z.GetFilledPolysList(z.GetLayer())
 print(z.GetNetname(),b.GetLayerName(z.GetLayer()),pol.OutlineCount())
 if b.GetLayerName(z.GetLayer()) in ['In2.Cu','In3.Cu']:
  print(pol.Deflate.__doc__,pol.Contains.__doc__,[i for i in dir(pol) if 'Clone' in i or 'Inflate' in i or 'Unit' in i or 'Outline' in i])
