import subprocess,sys,shutil,time
name=sys.argv[1]
subprocess.run([sys.executable,'board.py',name],check=True)
start=time.time()
with open(name+'.log','w') as f:
 subprocess.run([r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe','pcb','drc','--refill-zones','--format','json','-o',name+'.json','video.kicad_pcb'],stdout=f,stderr=f,check=True)
print("Time",time.time()-start)
subprocess.run([sys.executable,'check.py',name+'.json'])

