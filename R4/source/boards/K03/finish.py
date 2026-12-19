from pcb import *
from copper import scan
def finish(tag):
 p=Path('pic_programmer.kicad_pcb')
 t=p.read_text(encoding='utf8')
 assert t.startswith(data.rstrip()[:-1])
 polys=scan(tag,p)
 for l in 'FB':
  main=max((a,len(s)) for k,a,_,s in polys if k==l)
  print(l,main)
  assert main[1]==40
 f=Path(tag+'pcb.kicad_pcb').read_text(encoding='utf8')
 z=f[f.index('\n\t(zone\n'):f.index('\n\t(embedded_fonts no)')]
 assert z.count('(zone\n')==2 and z.count('(net "GND")')==2
 revised=t[:t.index('\n (zone (net')]+z+'\n)\n'
 assert revised.startswith(data.rstrip()[:-1])
 p.write_text(revised,encoding='utf8')
 for k,opt in [('raw',[]),('refilled',['--refill-zones'])]:
  report=tag+k
  subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc',*opt,'--all-track-errors','--format','json','-o',report+'.json',str(p)],check=True,stderr=open(report+'.log','w'))
  j=json.load(open(report+'.json',encoding='utf8'))
  print(report,len(j['unconnected_items']),collections.Counter((a['type'],a['severity']) for a in j['violations']))
  assert not j['unconnected_items'] and all(a['severity']=='warning' and a['type']=='lib_footprint_issues' for a in j['violations'])
 print('Final OK')
if __name__=='__main__':finish(sys.argv[1])
