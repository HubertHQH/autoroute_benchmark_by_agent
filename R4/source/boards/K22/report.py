from emit import *
from collections import Counter
byid={q[-1]:q for q in p}
def fmt(a):
 if a['uuid'] in byid:
  q=byid[a['uuid']]
  return q[0]+'.'+q[1]
 return a['description'].split('[')[0].strip()+('F' if 'F.Cu' in a['description'] else 'B')
def nn(a):return a['description'].split('[')[-1].split(']')[0]
def report(key):
 d=json.load(open(key+'.json',encoding='utf8'))
 c=Counter()
 print(Counter(v['type'] for v in d['violations']),len(d['unconnected_items']))
 for v in d['unconnected_items']:
  a,b=v['items']
  print(nn(a),fmt(a),fmt(b),*(round(x,2) for q in (a,b) for x in q['pos'].values()))
  c.update([fmt(q).split('.')[0] for q in (a,b)])
 print(c)
if __name__=='__main__':report(sys.argv[1])
