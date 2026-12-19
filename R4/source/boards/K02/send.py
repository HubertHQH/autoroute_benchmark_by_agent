from board import *
p=Path(sys.argv[1])
r=json.loads((p/'drc.json').read_text(encoding='utf8'))
assert not r['unconnected_items'] and not any(v['severity']=='error' for v in r['violations'])
submit((p/pcb.name).read_text(encoding='utf8'),sys.argv[2])
