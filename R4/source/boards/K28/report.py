import json,sys,collections,pathlib
def report(f):
 if f.isnumeric():
  print(pathlib.Path('feedback/'+f+'.json').read_text(encoding="utf8"))
  f='feedback/'+f+'.drc'
 d=json.load(open(f+'.json',encoding='utf8'))
 print(collections.Counter(k['type'] for k in d['violations']))
 for k in d['unconnected_items'][:110]:
  print(*('%s %.2f %.2f'%(a['description'].split(',')[0],*a['pos'].values()) for a in k['items']))
if __name__=='__main__': report(sys.argv[1])
