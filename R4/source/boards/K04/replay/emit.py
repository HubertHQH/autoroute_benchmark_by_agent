from extract import *
import sys,uuid,os,shutil,subprocess,time,json
def writeboard(raw,zone=''):
 lines=[]
 seen=set()
 for row in open(raw):
  if row in seen:continue
  seen.add(row)
  n,z,a,b,c,d,w=row.split()
  if z=='2':body=f'via (at {a} {b}) (size 0.9) (drill 0.5) (layers "F.Cu" "B.Cu")'
  else:body=f'segment (start {a} {b}) (end {c} {d}) (width {w}) (layer "{"FB"[int(z)]}.Cu")'
  lines.append(f'\t({body} (net {n}) (uuid "{uuid.uuid4()}"))\n')
 body=board.replace('\t(embedded_fonts no)\n)', ''.join(lines)+zone+'\t(embedded_fonts no)\n)')
 assert len(body)>len(board)
 pathlib.Path('interf_u.kicad_pcb').write_text(body,encoding='utf8')
def submit(num):
 target=f'submit/{int(num):03}.kicad_pcb'
 assert not os.path.exists(target)
 shutil.copyfile('interf_u.kicad_pcb','tmp.kicad_pcb')
 os.rename('tmp.kicad_pcb',target)
 print(target)
def drc(label):
 shutil.copyfile('input/interf_u.kicad_pro','interf_u.kicad_pro')
 fn=label+'.json'
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',fn,'interf_u.kicad_pcb'],check=True,stderr=open(label+".log","w"),stdout=subprocess.DEVNULL)
 a=json.load(open(fn,encoding='utf-8'))
 print(collections.Counter((v['type'],v['severity']) for v in a['violations']),len(a['unconnected_items']))
 for v in a['violations']:
  if v['severity']=='error' or 'dangling' in v['type']:print(v)
if __name__=='__main__':
 writeboard(sys.argv[1])
 if sys.argv[2].isdigit():submit(sys.argv[2])
 else:drc(sys.argv[2])

