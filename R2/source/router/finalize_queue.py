from evaluate import *
for n in [30,28]:
 d=root/('K%02d'%n)
 for i in range(480):
  if n==30:
   if (d/'multi0/finish.json').exists():break
  else:
   if (d/'extra62/route.json').exists() and all((d/x/'finish.json').exists() for x in ['last62trim','extend62trim','wide62trim']):
    if int(load(d/'extra62/route.json')['stages'][-1].split()[3]) or (d/'extra62trim/finish.json').exists():break
  time.sleep(2)
 else:raise TimeoutError
 subprocess.run([sys.executable,'-u','finalize.py',str(n)],check=True)
