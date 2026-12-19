import subprocess,sys
name=sys.argv[1]
with open(name+'.log','w') as f:r=subprocess.run(['finish.exe',name+'.txt',*sys.argv[2:]],stdout=f,stderr=f)
print(r.returncode,open(name+'.log').read()[-1300:])
sys.exit(r.returncode)
