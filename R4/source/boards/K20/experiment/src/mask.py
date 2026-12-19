import re
s=open('test.kicad_pcb',encoding='utf8').read()
with open('mask','w') as o:
 for m in re.findall(r'\(gr_line \(start (.*?)\) \(end (.*?)\).*?\(layer B.Mask',s):print(*m,file=o)
s=open('second.cpp').read().replace('ifstream e("edge");','ifstream em("mask");while(em>>x>>y>>w>>h)obstacle((x+w)/2,(y+h)/2,abs(x-w)/2+.51,abs(y-h)/2+.51,0,2,.1,-1);ifstream e("edge");')
open('secondb.cpp','w').write(s)
