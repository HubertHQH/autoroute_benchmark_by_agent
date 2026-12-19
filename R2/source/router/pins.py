from touchup import *
from trim import trim
d=root/'K18';r=variant(d,'reach1','pinAccess')
p=r/'paths.txt'
p.write_text(p.read_text()+'''1124 550 T 127.070000 54.820000 126.860000 55.030000 0
1241 626 T 124.100000 54.820000 124.280000 55.000000 0
1245 628 T 127.160000 57.880000 126.780000 57.880000 0
1259 636 T 124.100000 58.060000 124.290000 57.870000 0
''')
trim(d,'pinAccess')
