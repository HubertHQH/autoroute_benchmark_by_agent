from finish import *
import hashlib
def audit():
 path=pathlib.Path('submit/010.kicad_pcb')
 text=path.read_text(encoding='utf8')
 left,tail=board.split('\t(embedded_fonts no)\n)')
 assert text.startswith(left) and text.endswith('\t(embedded_fonts no)\n)'+tail)
 orig=__import__('extract')
 orig.board=text
 doc=orig.parse()
 orig.board=board
 suffix=doc[len(root)-1:-1]
 assert doc[:len(root)-1]+[doc[-1]]==root
 print('Unchanged PCB input nodes. Added',collections.Counter(x[0] for x in suffix))
 assert all(x[0] in ('zone','segment','via') for x in suffix)
 assert all(field(x,'net')==['100'] for x in allof(doc,'zone'))
 print('GND layers', [field(x,'layer') for x in allof(doc,'zone')])
 print('Via nets', [names[int(field(x,'net')[0])] for x in allof(doc,'via')])
 print('Track widths',collections.Counter(field(x,'width')[0] for x in allof(doc,'segment')))
 for p in sorted(pathlib.Path('submit').glob('*.kicad_pcb')):
  f=json.load(open('feedback/'+p.stem+'.json'))
  assert f['eligible'] and f['candidate']==p.stem
  print('file sha256',hashlib.sha256(p.read_bytes()).hexdigest())
  print(f['candidate'],f['elapsed'],f['done'],f['critical_done'],f['missing'],f['loose'],f['new_errors'],*f['rank'][5:])
 report=json.load(open('feedback/010.drc.json',encoding='utf8'))
 print('External DRC',collections.Counter((u['severity'],u['type']) for u in report['violations']))
 print('Unconnected items',len(report['unconnected_items']))
def robustness():
 shutil.copy('input/interf_u.kicad_pcb','interf_u.kicad_pcb')
 drc('original')
 for gap,size in [(.285,.32),(.29,.36)]:
  print('Ground zone clearance',gap,'minimum feature',size)
  writeboard('release',ground(gap=gap,minimum=size))
  drc('stress'+str(round(size*100)))
 shutil.copy('submit/010.kicad_pcb','interf_u.kicad_pcb')
 drc('confirmed')
if __name__=='__main__':
 audit()
 robustness()

