from pathlib import Path
s=Path('pairs.py').read_text().replace('f.close()', '''# Switch power loops
trace(42,(1162,1155),(1171,1155),(1225,1155),(1268,1198),(1268,1240),(1274,1246))
trace(42,(1158,1136),(1162,1136),(1171,1145),(1171,1155))
trace(625,(1261,564),(1279,564),(1282,567),(1285,567),(1291,573),(1315,573))
trace(628,(1269,578),(1277,578),(1303,604))
f.close()''')
Path('critical.py').write_text(s)
