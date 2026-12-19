import wx
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew,sys,os
b=pcbnew.LoadBoard(os.path.abspath('filled.kicad_pcb'))
zones=b.Zones()
pcbnew.ZONE_FILLER(b).Fill(zones)
print('filled',len(zones),flush=True)
print(pcbnew.SaveBoard(os.path.abspath(sys.argv[1]+'.kicad_pcb'),b),flush=True)
sys.stdout.flush()
os._exit(0)
