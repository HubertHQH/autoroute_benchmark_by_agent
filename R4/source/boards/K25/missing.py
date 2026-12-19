from run import *
def show(f):
 d=json.load(open(f+'.json',encoding='utf8'))
 for v in d['unconnected_items']:
  print(*[(x['description'],round(x['pos']['x'],3),round(x['pos']['y'],3)) for x in v['items']])
if __name__=='__main__':show(sys.argv[1])
