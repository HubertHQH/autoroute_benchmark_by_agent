import subprocess,sys,json,collections,time
s=time.time()
out=sys.argv[1]+'.json'
subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',out,'ButterStick.kicad_pcb'],check=True,stderr=open("kicad.log","w"))
a=json.load(open(out,encoding='utf8'))
print(time.time()-s,len(a['unconnected_items']),collections.Counter((i['type'],i['severity']) for i in a['violations']))
for i in [i for i in a['violations'] if i['severity']=='error'][:1]:print(i)
