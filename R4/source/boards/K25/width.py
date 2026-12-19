from run import *
with open('widths','w') as f:
 for i,n in enumerate(N):
  t=100
  if i in (1,2):t=225
  if i in (4,5,7,8,420,421,432,482,512) or n.endswith('SW)') or i in (392,393,394,395,396,397,398,399,401,402,403,409,411):t=450
  if i in (3,6,9,104,400,405,406,407,412,561,550) or n.endswith(('V_{IO}','V_{IO_OUT}','V_{CLAMP}')):t=320
  if i in (422,423):t=140
  print(i,t,file=f)
