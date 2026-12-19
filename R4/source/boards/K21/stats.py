from collections import Counter
import json,sys
for path in sys.argv[1:]:
 a=json.load(open(path,encoding='utf8'))
 print(path,Counter((v['type'],v['severity']) for v in a['violations']),len(a['unconnected_items']))
 print(*[v for v in a['violations'] if v['severity']=='error'][:5],sep='\n')
 print(a['unconnected_items'][:2])
