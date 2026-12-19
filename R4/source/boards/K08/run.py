import subprocess,sys,time,pathlib
exe,prefix,*args=sys.argv[1:]
def stamp(f):
 print(pathlib.Path('feedback/clock.json').read_text(),file=f,flush=True)
with open(prefix+'.log','w') as f:
 stamp(f)
 r=subprocess.run([exe+'.exe',prefix,*args],stdout=f,stderr=f)
 stamp(f)
 print('exit',r.returncode,file=f)
