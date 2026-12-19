import subprocess as s,sys,time,json
with open(sys.argv[1],'w') as f:
 print(sys.argv[2:],json.load(open('feedback/clock.json')),file=f,flush=True)
 t=time.monotonic()
 c=s.run(sys.argv[2:],stdout=f,stderr=s.STDOUT)
 print('exit',c.returncode,round(time.monotonic()-t,3),file=f)
sys.exit(c.returncode)
