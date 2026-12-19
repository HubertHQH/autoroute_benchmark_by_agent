import time,sys
start=time.time()
import wx
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as pcb
def info(s):print(s,round(time.time()-start,3),flush=True)
info('init')
b=pcb.LoadBoard('main_board.kicad_pcb')
info('loaded')
print(len(b.Zones()),len(b.GetTracks()),b.GetDesignSettings().m_CopperEdgeClearance,flush=True)
b.BuildConnectivity()
info('connected')
f=pcb.ZONE_FILLER(b)
f.Fill(b.Zones())
info('filled')
b.BuildConnectivity()
info('reconnected')
print(b.GetConnectivity().GetUnconnectedCount(False),flush=True)

