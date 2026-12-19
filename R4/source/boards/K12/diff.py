from test import *
def issues(key):
 return json.loads(Path(key+'.json').read_text(encoding='utf8'))['violations']
def newitems(key,typ):
 return [v for v in issues(key) if v['type']==typ and any('\u8d70\u7ebf' in i['description'] or '\u8fc7\u5b54' in i['description'] or '\u8986\u94dc' in i['description'] for i in v['items'])]
if __name__=='__main__':
 for typ in ['solder_mask_bridge','clearance','shorting_items','hole_clearance','copper_edge_clearance']:
  a=newitems(sys.argv[1],typ)
  print(typ,len(a))
  for v in a[:(3 if typ=='hole_clearance' else 12)]:print(*(str(i['pos'])+i['description'] for i in v['items']))
