from board import *
def pick(folder,name):
 p=Path(folder)
 for row in sorted((p/'stats.log').read_text().splitlines(),key=lambda r:float(r.split()[0]))[:10]:
  print(row,flush=True)
  seed=row.split()[1]
  b=make(p/(seed+'.txt'),conn='',gap=.36).replace('thermal_bridge_width 0.45','thermal_bridge_width 0.4')
  r=test(b,name+'_'+seed)
  if not r['unconnected_items'] and not any(v['severity']=='error' for v in r['violations']): break
if __name__=='__main__':pick(*sys.argv[1:])
