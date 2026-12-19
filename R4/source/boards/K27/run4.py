import subprocess,sys,time,json
with open(sys.argv[1]+'.log','w') as f:
 print(json.load(open("feedback/clock.json")),file=f,flush=True)
 t=time.time()
 r=subprocess.run(['.\\route4.exe']+sys.argv[2:],stdout=f,stderr=f)
 print('return code',r.returncode,'wall',time.time()-t,file=f)
 sys.exit(r.returncode)

