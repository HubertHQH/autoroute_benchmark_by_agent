from verify import *
import hashlib
from ast import literal_eval
from spacing import checks,pad,seg
def wkeys(d):
    return Counter((v['severity'],v['type'],tuple(sorted(k['uuid'] for k in v['items']))) for v in d['violations'])
baseline=wkeys(json.loads((folder/'input.drc.json').read_bytes()))
def audit(tag):
    path=Path('submit')/(tag+'.kicad_pcb')
    dat=path.read_bytes()
    feed=json.loads(Path('feedback',tag+'.json').read_bytes())
    drc=json.loads(Path('feedback',tag+'.drc.json').read_bytes())
    assert feed['eligible'] and not feed['errors'] and feed['missing']==0 and feed['loose']==0
    print('local SHA256',hashlib.sha256(dat).hexdigest())
    assert wkeys(drc)==baseline
    i=raw.rindex(b'\t(embedded_fonts no)')
    assert dat.startswith(raw[:i]) and dat.endswith(raw[i:])
    ts=list(map(literal_eval,Path(tag+'.log').read_text().splitlines()[2:]))
    assert len(ts)==dat.count(b'(segment ')
    assert dat.count(b'(via ')==0
    print(tag,feed['elapsed'],feed['rank'],'total segments',len(ts),'original contents and warning identities OK')
    return ts
def final(tag):
    ts=audit(tag) if tag.isdigit() else list(map(literal_eval,Path(tag+'.log').read_text().splitlines()[2:]))
    d=test(tag)
    assert wkeys(d)==baseline and not d['unconnected_items']
    p=folder/src.name
    report=folder/(tag+'.cached.drc.json')
    run=subprocess.run([cli,'pcb','drc','--format','json','--all-track-errors','-o',str(report),str(p)],capture_output=True)
    (folder/(tag+'.cached.log')).write_bytes(run.stdout+run.stderr)
    run.check_returncode()
    d=json.loads(report.read_bytes())
    print('Cached, no refill',len(d['unconnected_items']),Counter(v['type'] for v in d['violations']))
    assert wkeys(d)==baseline and not d['unconnected_items']
    print('track clearance',checks(ts))
    for net in (2,12):
        print(net,'closest foreign track to pad',min((pad(p,a,b)-w/2,k,m) for k,p in P.items() if p[2]==net for m,l,w,a,b in ts if m!=net))
if __name__=='__main__':
    for f in sorted(Path('submit').glob('*.kicad_pcb')):audit(f.stem)
    final(sys.argv[1])
