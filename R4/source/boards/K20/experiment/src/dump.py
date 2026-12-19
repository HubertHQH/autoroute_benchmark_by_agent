import wx
app=wx.App(False);quiet=wx.LogNull()
import pcbnew as k, collections,os,sys
b=k.LoadBoard(os.path.abspath('test.kicad_pcb'))
print(b.GetCopperLayerCount(),len(b.GetPads()),b.GetConnectivity().GetUnconnectedCount(False))
p=b.GetPads()[0]
print([x for x in dir(p) if 'Clearance' in x or 'Mask' in x])
print(collections.Counter(p.GetNetname() for p in b.GetPads()).most_common(25))
print(collections.Counter(p.GetOrientationDegrees() for p in b.GetPads()))
print([(f.GetReference(), f.GetPadCount(),f.GetPosition()) for f in b.GetFootprints() if f.GetPadCount()>40])
sys.stdout.flush()
os._exit(0)

