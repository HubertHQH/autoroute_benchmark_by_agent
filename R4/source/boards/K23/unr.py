from collections import Counter
import json,sys,re
j=json.load(open(sys.argv[1],encoding='utf8'))
a=j['unconnected_items']
def net(i):
 return re.findall(r'\[(.*?)\]',i['items'][0]['description'])[0]
print(len(a),Counter(map(net,a)).most_common(30))
for i in a[:int(sys.argv[2])]:
 print(net(i),*[str(list(q['pos'].values()))+q['description'].split('[')[0] for q in i['items']])
