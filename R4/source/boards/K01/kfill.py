import wx,sys,os
app=wx.App(False)
quiet=wx.LogNull()
import pcbnew
b=pcbnew.LoadBoard(os.path.abspath(sys.argv[1]))
zf=pcbnew.ZONE_FILLER(b)
zf.Fill(b.Zones())
print(pcbnew.SaveBoard(os.path.abspath(sys.argv[2]),b),flush=True)
