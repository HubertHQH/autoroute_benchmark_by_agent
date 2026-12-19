import wx,os,glob,sys,collections
app=wx.App(False); quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath(glob.glob('*.kicad_pcb')[0]))
c=b.GetConnectivity()
print(c.GetConnectedItems.__doc__,c.GetConnectedPads.__doc__,c.GetConnectedPadsAndVias.__doc__,c.GetZoneIslandConnections.__doc__)
print(c.GetRatsnestForNet.__doc__,k.ZONE_FILLER.Fill.__doc__)
