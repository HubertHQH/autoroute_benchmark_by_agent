from check import *
def errors(d):
 return collections.Counter(v['type'] for v in d['violations'] if v['severity']=='error')
def verify(fn,num=None):
 d=run(fn)
 e=errors(d)-errors(json.load(open('base.json',encoding='utf8')))
 if e:
  print(e)
  for v in [v for v in d['violations'] if v['type'] in e][:8]:print(v['description'],[(i['description'],i['pos']) for i in v['items']])
 elif num:submit(num)
if __name__=='__main__':verify(*sys.argv[1:])
