exec(open("extract.py").read().split("pads=[]")[0].replace("extract.log","detail.log"))
for t in b.GetPads():
 if (t.GetShape()>=5 or t.GetParentAsString() in ('C25','U13','U15','U3') and t.GetNumber() in ('','1','2','5','6')):
  print(t.GetParentAsString(),t.GetNumber(),xy(t.GetPosition()),xy(t.GetSize()),t.GetShape(),list(t.GetLayerSet().Seq()),xy(t.GetBoundingBox().GetOrigin()),xy(t.GetBoundingBox().GetSize()))
sys.stdout.flush();os._exit(0)
