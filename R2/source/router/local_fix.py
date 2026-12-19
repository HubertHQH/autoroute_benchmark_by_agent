from touchup import *
from trim import trim
d=root/'K13'
r=variant(d,'custom62','thermal')
p=r/'paths.txt'
p.write_text(p.read_text()+'5001 1 V 62.250000 101.400000\n')
trim(d,'thermal')
d=root/'K15'
r=variant(d,'custom62','extend')
p=r/'paths.txt'
p.write_text(p.read_text()+'''89 4 T 160.798400 116.826010 160.390000 116.826010 0
201 6 T 156.638400 113.706010 157.110000 113.706010 0
''')
trim(d,'extend')
