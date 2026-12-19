import subprocess,json,sys,time,collections
def check(key):
 t=time.time()
 r=subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--all-track-errors','--format','json','-o',key+'.json','ready.kicad_pcb'],stdout=open(key+'.log','w'),stderr=subprocess.STDOUT)
 print(time.time()-t,r.returncode)
if __name__=='__main__':
 key=sys.argv[1]
 if len(sys.argv)<3:check(key)
 j=json.load(open(key+'.json',encoding='utf8'))
 print(len(j['unconnected_items']),collections.Counter((v['type'],v['severity']) for v in j['violations']))
 for v in [x for x in j['violations'] if x['severity']=='error'][:30]:print(v['description'],[(a['description'],a['pos']) for a in v['items']])

