from push import *
for n in (15,37):
 for layer in (0,1):
  name=f'deb{n}l{layer}'
  with open(name+'.log','w') as f:
   subprocess.run(['.\\debug.exe','k_4',name,'473','1','48','0',str(n),str(layer),'0'],stderr=f,check=True)
  print(n,layer,open(name+'.log').read()[:710])
