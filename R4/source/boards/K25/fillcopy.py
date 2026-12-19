import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard('glasgow.kicad_pcb')
k.ZONE_FILLER(b).Fill(b.Zones())
print('Saved copy',k.SaveBoard('filled.kicad_pcb',b))
