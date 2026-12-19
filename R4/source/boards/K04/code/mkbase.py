s=open("rip.cpp").read().replace("if(n!=100)edges.","edges.")
s=s.replace("if(p.net==100 && p.z==1)","if(false)").replace("if(p.net==100&&p.z==1)","if(false)")
s=s.replace("rad[b]+.282","rad[b]+.274").replace(".20,.45",".175,.45")
s=s.replace('min(360,13+epoch*5)','min(360,15+epoch*6)').replace('epoch<135','epoch<180')
s=s.replace('   auto p=route(e);','''   viaPrice=(epoch<rounds?price*3:price);
   if((pads[e.a].z==0||pads[e.b].z==0)&&((e.n>=57&&e.n<=58)||e.n==61||e.n==62||e.n==69))viaPrice=min(420,price);
   auto p=route(e);''')
open('base.cpp','w').write(s)
