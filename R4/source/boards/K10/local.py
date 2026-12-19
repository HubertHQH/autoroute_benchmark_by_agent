from emit import *
import subprocess,json,shutil
def local(a,name,zones=None):
 folder=Path('check');folder.mkdir(exist_ok=True)
 shutil.copyfile('input/Hades.kicad_pro',folder/'Hades.kicad_pro')
 save(a,folder/'Hades.kicad_pcb',zones)
 with open('kicad.log','wb') as f:subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','check/Hades.kicad_pcb'],stdout=f,stderr=f,check=True)
 d=json.load(open(name+'.json',encoding='utf8'))
 err=collections.Counter(v['type'] for v in d['violations'] if v['severity']=='error')
 print('miss',len(d['unconnected_items']),'errors',err,'warn',collections.Counter(v['type'] for v in d['violations'] if v['severity']=='warning'))
 return d
if __name__=='__main__':local(read(sys.argv[1]+'.txt'),sys.argv[1])
