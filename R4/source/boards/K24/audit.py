"""Independent consistency checks on generated legacy board text plus a differential length estimate."""
from pathlib import Path
from collections import Counter,defaultdict
import math,json,hashlib,re,sys
raw=Path('input/ciaa_acc.kicad_pcb').read_text('utf8')
i=raw.index('  (zone ')
def audit(num):
    fn=Path(f'submit/{num:03}.kicad_pcb')
    data=fn.read_bytes()
    txt=data.decode('utf8').replace('\r\n','\n')
    assert txt.startswith(raw[:i]) and txt.endswith(raw[i:])
    add=txt[i:len(txt)-len(raw[i:])]
    tags=Counter(re.findall(r'^  \((\w+)\b',add,re.M))
    assert set(tags)=={'zone','via','segment'}
    sha=hashlib.sha256(data).hexdigest()
    result=Path(f'feedback/{num:03}.json')
    if result.exists():
        j=json.loads(result.read_text('utf8'))
        print('feedback id',j['sha'])
        print('score',j['rank'],j['eligible'],j['elapsed'])
    print(fn,sha,tags)
    netnames={int(q[0]):q[-1] for row in open('nets') if (q:=row.strip().split())}
    lens=defaultdict(float)
    vlength=defaultdict(float)
    via=defaultdict(list)
    touching=defaultdict(set)
    totals=defaultdict(float)
    wcount=Counter()
    layers={'TOP_L1.Sig':0,'BOT_L12.Sig':11,'L3.Sig':2,'L5.Sig':4,'L8.Sig':7,'L10.Sig':9}
    for line in add.splitlines():
        if '(segment ' in line:
            r=re.findall(r'[^ ()]+',line)
            x,y,u,v=map(float,(r[2],r[3],r[5],r[6]))
            w,l,n=float(r[8]),r[10],int(r[12])
            assert w>=.0889 and l in layers
            assert min(abs(x-u),abs(y-v),abs(abs(x-u)-abs(y-v)))<.000003,(x,y,u,v)
            length=math.hypot(x-u,y-v)
            assert length>0
            lens[n]+=length;totals[l]+=length;wcount[w]+=1
            for p in [(x,y),(u,v)]:touching[n,p].add(layers[l])
        elif '(via ' in line:
            r=re.findall(r'[^ ()]+',line)
            via[int(r[-1])].append((float(r[2]),float(r[3])))
    print('planar total mm',round(sum(lens.values()),4),'per layer', {l:round(y,3) for l,y in totals.items()})
    print('widths',wcount)
    for n,points in via.items():
        for pt in points:
            z=touching[n,pt]
            if z:vlength[n]+=(max(z)-min(z))*1.6/11
    pairmap={s:n for n,s in netnames.items()}
    pairs=[]
    for n,name in netnames.items():
        if name.endswith('_P') and (m:=pairmap.get(name[:-1]+'N')) and n in lens and m in lens:
            rawdiff=lens[n]-lens[m]
            diff=abs(rawdiff+vlength[n]-vlength[m])
            pairs.append((diff,name,n,m))
    print('approx pair differences, <=0.25 mm',sum(d<=.25 for d,*_ in pairs),'<=1mm',sum(d<=1 for d,*_ in pairs),'of',len(pairs))
    print('largest differences',[(round(d,3),s) for d,s,_,_ in sorted(pairs,reverse=True)[:8]])
    with open('pairs%03d.csv'%num,'w') as o:
        print('positive_net,negative_net,p_mm,n_mm,p_vias,n_vias,est_abs_diff_mm',file=o)
        for d,name,n,m in sorted(pairs,reverse=True):
            print(name,netnames[m],round(lens[n],5),round(lens[m],5),len(via[n]),len(via[m]),round(d,5),sep=',',file=o)
for a in sys.argv[1:]:audit(int(a))
