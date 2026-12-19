from geometry import *
from collections import Counter
import json,subprocess,sys,time
folder=Path('checks')
folder.mkdir(exist_ok=True)
cli=r'C:\Program Files\KiCad\10.0dsh\bin\kicad-cli.exe'
def test(tag):
    p=folder/src.name
    p.with_suffix('.kicad_pro').write_bytes(src.with_suffix('.kicad_pro').read_bytes())
    path=src if tag=='input' else Path('submit')/(tag+'.kicad_pcb') if tag.isdigit() else Path(tag+'.pcb')
    p.write_bytes(path.read_bytes())
    report=folder/(tag+'.drc.json')
    start=time.perf_counter()
    run=subprocess.run([cli,'pcb','drc','--format','json','--refill-zones','--all-track-errors','-o',str(report),str(p)],capture_output=True)
    (folder/(tag+'.log')).write_bytes(run.stdout+run.stderr)
    run.check_returncode()
    d=json.loads(report.read_bytes())
    issues=Counter((v['type'],v['severity']) for v in d['violations'])
    line=f"{tag} {time.perf_counter()-start:.2f}s exit {run.returncode}, missing {len(d['unconnected_items'])} issues {issues}"
    print(line)
    with open('tests.log','a') as f:print(line,file=f)
    for v in d['violations']:
        if v['severity']=='error':print(v)
    return d
if __name__=='__main__':
    for tag in sys.argv[1:]:test(tag)
