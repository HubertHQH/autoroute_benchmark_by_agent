import wx,os,sys
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k
b=k.LoadBoard(os.path.abspath('test.kicad_pcb'))
cc=b.GetConnectivity()
print([x for x in dir(cc) if x.startswith('Get')])
print([x for x in dir(b.Zones()[-1]) if 'Filled' in x])
print([x for x in dir(k) if 'KICAD_T' in x or 'VIA_T' in x])
print(cc.GetConnectedItems.__doc__)
sys.stdout.flush();os._exit(0)
