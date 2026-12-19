import json,collections,sys,os
def read(fn):
 d=json.load(open(fn,encoding='utf8'))
 print('unconnected',len(d['unconnected_items']))
 for sev in ['error','warning']:
  a=[v for v in d['violations'] if v['severity']==sev]
  print(sev,collections.Counter(v['type'] for v in a))
  if sev=='error':
   for v in a[:20]:print(v['description'],[(i.get('description'),i.get('pos')) for i in v['items']])
 return d
if __name__=='__main__':read(sys.argv[1])
