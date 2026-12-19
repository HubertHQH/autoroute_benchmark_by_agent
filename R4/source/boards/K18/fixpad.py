from pathlib import Path
p=Path('extract.py')
s=p.read_text().replace("  pads.append","""  if not (t.IsOnLayer(0) or t.IsOnLayer(2)):continue
  if t.GetShape()==6:
   r=t.GetBoundingBox()
   pads.append((t.GetNetCode(),f.GetReference(),t.GetNumber(),*xy(r.GetCenter()),*xy(r.GetSize()),0,1,0,0,f.GetLayer(),0,t.GetNetname()))
   continue
  pads.append""")
p.write_text(s)
