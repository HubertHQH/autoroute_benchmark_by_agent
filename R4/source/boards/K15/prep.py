s=open('build.py').read().replace('for row in',open('power.py').read()+'\nfor row in').replace('p.rename(', 'if sys.argv[1]!="local": p.rename(')
open('powerbuild.py','w').write(s)
s=open('islands.py').read().replace("'submit/'+sys.argv[1]+'.kicad_pcb'","'candidate.tmp'").replace("print(i,round(o.Area()/1e12,2),len(v),v if len(v)<50 else '')","if i or len(v)<10:print(i,round(o.Area()/1e12,2),len(v),v if len(v)<10 else '')")
open('localfill.py','w').write(s)
