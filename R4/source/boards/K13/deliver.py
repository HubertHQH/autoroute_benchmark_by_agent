import sys,shutil,subprocess
i,key=sys.argv[1:]
for ext in ('','.bin'):
 shutil.copyfile('routes'+key+'.txt'+ext,'routes'+i+'.txt'+ext)
shutil.copyfile('routes'+key+'.txt','routes.txt')
subprocess.run([sys.executable,'build.py',i],check=True)
