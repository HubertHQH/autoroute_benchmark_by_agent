s=open("make.py").read()
s=s.replace("if not l&L or N==n and (l!=3 or not p):continue","if not l&L or N==n and (l!=3 or not p or vip and p==1):continue").replace(".225,c,1)",".225,c,2)")
s=s.replace(" for n in zones:\n  count=0", """ vip=False
 for x,y in [(166.5,130.5),(166.5,174.48),(210.52,174.48),(210.52,130.48)]:add(-1,3,x,y,0,0,2,0,1)
 for x,y in [(123.82,127.98),(123.83,102.64),(169.968,102.656),(123.83,120.654),(136.83,102.66)]:add(-1,2,x,y,1.03,.94,0,0,1)
 for n in zones:
  count=0
  done=[]
  left=[]""").replace("   if ref in ['J13','J14','J15','J16','J9']:continue","   if False:continue")
s=s.replace("):count+=1;break\n  print(n,count)", """):count+=1;done.append((l,x,y));break
   else:left.append((l,x,y,c,ref))
  vip=True
  for l,x,y,c,ref in left:
   if any(d<3 and link(n,l,x,y,X,Y,.16,c) for d,X,Y in sorted((math.hypot(X-x,Y-y),X,Y) for L,X,Y in done if l==L)):done.append((l,x,y));count+=1;continue
   if ok(n,3,x,y,.225,c):
    res.append(via(n,x,y));add(n,3,x,y,0,0,.225,c,2);count+=1;done.extend([(1,x,y),(2,x,y)])
  vip=False
  print(n,count)""")
open('early.py','w').write(s)
