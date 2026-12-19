import subprocess,sys,os
from split import split
from sized import make,pcb
def process(src,index):
 t='r'+index+'.txt'; w='w'+index+'.txt'
 split(src,t)
 with open('width'+index+'.log','w') as f:subprocess.run(['size.exe',t,w],stdout=f,check=True)
 make(w,pcb.name)
 os.rename(pcb.name,'submit/'+index+'.kicad_pcb')
if __name__=='__main__':process(*sys.argv[1:])
