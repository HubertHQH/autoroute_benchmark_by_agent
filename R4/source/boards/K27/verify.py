import sys,contextlib
from audit import *
from wide import emit
from report import read as drc
def main():
 with open('verification.log','w',encoding='utf8') as log,contextlib.redirect_stdout(log):
  audit()
  for fn in ['deep.txt','opt2.txt','tuned.txt','reduced1.txt','last.txt']:measure(fn)
  best=min((json.loads(p.read_bytes()) for p in Path('feedback').glob('???.json') if json.loads(p.read_bytes())['eligible']),key=lambda t:t['rank'])
  print("Best verified",best)
  drc('feedback/'+best['candidate']+'.drc.json')
  print('Last candidate regeneration from last.txt')
  write(emit('last.txt'),'regenerated.pcb')
  test=Path('regenerated.pcb')
  assert test.read_bytes()==Path('submit/012.kicad_pcb').read_bytes()
  print("Regenerated PCB byte-identical to 012")
  test.unlink()
if __name__=='__main__':main()
