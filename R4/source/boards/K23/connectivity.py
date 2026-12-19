exec(open('info.py').read().split("print('board'")[0])
print([x for x in dir(b.GetConnectivity()) if not x.startswith('_')])
print([x for x in dir(k) if 'CONNECT' in x])
