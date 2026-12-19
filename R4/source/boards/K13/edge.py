import glob,re
s=open(glob.glob('input/*.kicad_pcb')[0],encoding='utf8').read()
for g in re.findall(r'\n\t\(gr_.*?\n\t\)',s,re.S):
 if 'Edge.Cuts' in g or '.Cu"' in g: print(' '.join(g[:115].split()))
print(s[-600:])
print(re.findall(r'\(net ".*?\)',s)[:10])
