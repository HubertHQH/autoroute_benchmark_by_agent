from pathlib import Path
import sys,json,statistics,collections,math,datetime,re,time,csv,os,shutil
sys.path.insert(0,str(Path(__file__).resolve().parent/'manager'))
from control import read,put,ROOT,sha,stamp,frozen,pcb
from scoring import rate,evalrow
R3=ROOT.parent/'Astra63_R3_Blind'
pub=ROOT/'release'
minutes=['5','15','30','60']
def csvout(p,rows):
 if not rows:return
 with p.open('w',newline='',encoding='utf-8-sig') as f:
  w=csv.DictWriter(f,fieldnames=list(rows[0]));w.writeheader();w.writerows(rows)
def readlog(path):
 return [json.loads(s) for s in path.read_text(encoding='utf8').splitlines() if s.strip()]
def validate():
 assert (ROOT/'CLOSED.json').is_file()
 close=read(ROOT/'CLOSED.json')
 assert close['freeze']==sha(ROOT/'freeze.json')=='d39156be791146d374925b5f721a8ef1611f29d08c48e474cd0748471c258908'
 assert frozen()==read(ROOT/'freeze.json')['files']
 assert sha(R3/'CLOSED.json')=='f4d601eaf356ea5687e39d7defacee0099f871622966422a89e73fa6fc8681ab'
 assert sha(R3/'freeze.json')=='bae0bad88638c753aa3f195be94eb41f8a91059a49ef077a1e5a194c737f9ecd'
 index=read(ROOT/'index.json');r3index={v['id']:v for v in read(R3/'index.json')}
 seen=set()
 for item in index:
  sid=item['id'];d=ROOT/'evidence'/item['token']
  seal=read(d/'sealed.json')
  assert close['seals'][sid]==sha(d/'sealed.json') and sha(d/'manifest.json')==seal['manifest']
  assert all(sha(d/f)==h for f,h in read(d/'manifest.json').items()),sid
  assert seal['prompt']==sha(ROOT/'PROMPT.txt') and seal['freeze']==close['freeze']
  if seal['thread']:
   assert seal['thread'] not in seen;seen.add(seal['thread'])
  for name,h in r3index[sid]['hashes'].items():
   file=ROOT.parent/r3index[sid]['project']/('unrouted' if name.endswith('.kicad_pcb') else 'original')/name
   assert sha(file)==h
  assert all(sha(d/'base'/k)==h for k,h in item['base'].items())
  assert all(sha(d/'base'/'input'/k)==h for k,h in item['files'].items())
  l=R3/'ledger'/item['r3case']
  assert sha(l/'sealed.json')==read(R3/'CLOSED.json')['seals'][item['r3case']]
 print('verified',len(index),'unique sessions',len(seen),flush=True)
def metrics(rows,kind):
 v=[r['m'][kind] for r in rows]
 def s(key):return sum(a[key] for a in v)
 init=sum(x['initial'] for x in rows)
 return dict(n=len(v),initial=init,missing=s('missing'),targets=s('targets'),done=s('done'),critical=s('critical'),cdone=s('cdone'),cc=rate(init-s('missing'),init),nc=rate(s('done'),s('targets')),cq=rate(s('cdone'),s('critical')),full=s('full'),clean=s('clean'),macro_cc=round(statistics.mean(a['cc'] for a in v),4),median_cc=statistics.median(a['cc'] for a in v),macro_nc=round(statistics.mean(a['nc'] for a in v),4),no_gain=sum(a['missing']>=x['initial'] for a,x in zip(v,rows)),carried=sum(a.get('carried',False) for a in v),vias=s('vias'),length_mm=round(s('length_mm'),3),bends=s('bends'),critical_vias=s('critical_vias'))
def paired(rows,t,other):
 a=metrics(rows,t);b=metrics(rows,other)
 diffs=[v['m'][other]['missing']-v['m'][t]['missing'] for v in rows]
 return dict(n=len(rows),fewer=sum(n>0 for n in diffs),equal=diffs.count(0),more=sum(n<0 for n in diffs),reduction=sum(diffs),full=a['full']-b['full'],clean=a['clean']-b['clean'],gain_cc=round(a['cc']-b['cc'],5),gain_nc=round(a['nc']-b['nc'],5),gain_cq=round(a['cq']-b['cq'],5) if a['cq'] is not None and b['cq'] is not None else None,median_gain=statistics.median([v['m'][t]['cc']-v['m'][other]['cc'] for v in rows]),new_full=[v['id'] for v in rows if v['m'][t]['full'] and not v['m'][other]['full']],lost_full=[v['id'] for v in rows if v['m'][other]['full'] and not v['m'][t]['full']])
def pack(v,r,rows,processing,runs,private,publicevents):
 sid=v['id'];token=v['token'];d=ROOT/'evidence'/token;base=d/'base';original=read(base/'baseline.json')
 s=read(d/'sealed.json');events=readlog(d/'events.jsonl');initial=read(base/'input.nets.json')
 assert original['missing']==r['initial'] and original['project']==r['rule']
 assert sorted(x['elapsed'] for x in events)==[x['elapsed'] for x in events]
 assert r['source']==sha(pcb(base/'input'))
 assert sha(ROOT.parent/(sid+'_'+r['project'])/'original'/pcb(base/'input').name)==r['human_source']
 r3sealed=read(R3/'ledger'/v['r3case']/'sealed.json')
 inp=r['m']['input'];init=r['initial']
 subs=[e for e in events if e['type']=='entry'];verdicts=[e for e in events if e['type']=='verdict']
 submitted={e['candidate']:e['elapsed'] for e in subs}
 use=s['usage'] or {}
 active=ROOT/'agents'/token
 sess=dict(board=sid,session=sha(d/'stdout.jsonl'),sessionID_hash=__import__('hashlib').sha256((s['thread'] or '').encode()).hexdigest(),state=s['state'],start=s['start'],stop=s['closed'],duration=s['elapsed'],agent_s=s['agent_elapsed'],completed_turns=s['turns'],commands=s['items'].get('command_execution',0),edits=s['items'].get('file_change',0),submissions=len(subs),verdicts=len(verdicts),eligible=sum(e['eligible'] for e in verdicts),first_submission_s=min(submitted.values(),default=None),first_valid_s=min((e['elapsed'] for e in verdicts if e['eligible'] and e['missing']<init),default=None),input_tokens=use.get('input_tokens'),cached_input_tokens=use.get('cached_input_tokens'),output_tokens=use.get('output_tokens'),reasoning_tokens=use.get('reasoning_output_tokens'),input_intact=s['initial_intact'],event_hash=sha(d/'events.jsonl'))
 runs.append(sess)
 valid=[e for e in verdicts if e['eligible'] and e['elapsed']<=3600 and e['missing']<init]
 first=valid[0] if valid else None
 winner=s['points']['60'];firstgap=first['missing'] if first else init
 sess.update(first_id=first['candidate'] if first else None,first_missing=firstgap if first else None,
   later_reduction=firstgap-winner['missing'] if first else None,
   later_full=bool(first and firstgap and winner['missing']==0),
   final_id=winner['candidate'],final_verified_s=winner['verified_s'],remaining=winner['missing'],
   first_full_s=min((e['elapsed'] for e in valid if not e['missing']),default=None),
   total_verification_s=round(sum(e.get('seconds',0) for e in verdicts),3),
   total_drc_s=round(sum(e.get('drc_s',0) for e in verdicts),3))
 rules=read(base/'rules.json')
 audit=read(d/'submissions'/winner['candidate']/'audit.json') if first else None
 defaults=rules['classes'].get('Default',{})
 spec=dict(board=sid,project_hash=r['rule'],min_width=rules['minima']['w'],min_clearance=rules['minima']['c'],default_width=defaults.get('track_width'),default_clearance=defaults.get('clearance'),classes=len(rules['classes']),nondefault=audit['nondefault'] if audit else None,track_segments_mm=json.dumps(audit['widths']) if audit else None,via_counts_mm=json.dumps(audit['vias']) if audit else None)
 publicevents[sid]=dict(events=[dict(candidate=e['candidate'],time=e['elapsed'],missing=e['missing'],done=e['done'],rank=e['rank'],sha256=e['sha']) for e in verdicts if e['eligible']],baseline=init,source=r['source'])
 for sub in subs:
  key=sub['candidate'];q=next((e for e in verdicts if e['candidate']==key),{})
  processing.append(dict(board=sid,candidate=key,submitted_s=sub['elapsed'],verdict_s=q.get('elapsed'),eligible=q.get('eligible',False),reason=' | '.join(q.get('reasons',['no completed verdict'])),missing=q.get('missing'),done=q.get('done'),critical_done=q.get('critical_done'),drc_s=q.get('drc_s'),verify_s=q.get('seconds'),entry_sha=sub['sha'],pcb_sha=q.get('sha'),added_errors=json.dumps(q.get('new_errors',{})),track_errors=json.dumps(q.get('track_errors',{}))))
 m={'input':inp,'human':r['m']['human']};err={'input':r['errors']['input'],'human':r['errors']['human']}
 local={};detail=ROOT/'boards'/sid;detail.mkdir(parents=True,exist_ok=True)
 nets={};latest=init
 for k in minutes:
  mk='R3_'+k;prior=r['m'][k];z=r3sealed['checkpoints'][k]
  assert prior['missing']==z['missing'] and prior['done']==z['done']
  m[mk]=prior;err[mk]=r['errors'][k]
  saved=s['points'][k]
  q=min([e for e in verdicts if e['eligible'] and e['elapsed']<=60*int(k) and e['missing']<init],default=None,key=lambda x:x['rank'])
  if q:
   p=d/'submissions'/q['candidate'];path=pcb(p/'pcb')
   assert sha(path)==q['sha']==saved['board'] and sha(path.with_suffix('.kicad_pro'))==original['project']
   assert not q['track_errors'] and not q['new_errors']
   ns=read(p/'pcb.nets.json')
   row=evalrow(read(p/'pcb.stats.json'),ns,initial,init,q['errors'],q['warnings'])
   err[k]=q['errors'];drc=p/'drc.json'
   assert row['cdone']==q['critical_done']==saved['critical_done']
  else:
   ns=initial;path=pcb(base/'input');drc=base/'drc0.json';row=inp.copy();err[k]=err['input']
  assert (q['candidate'] if q else 'input')==saved['candidate'] and row['done']==saved['done']
  assert row['missing']==saved['missing']<=latest and saved['verified_s']<=60*int(k)
  row.update(trial=saved['candidate'],commit_s=saved['verified_s'],carried=saved['carried'])
  m[k]=row;latest=row['missing'];nets[k]=ns
  local[k]=[path.relative_to(ROOT).as_posix(),drc.relative_to(ROOT).as_posix()]
 private[sid]=dict(token=token,paths=local,r3case=v['r3case'])
 for tag,rec in m.items():
  rows.append(dict(board=sid,project=v['name'],group='R3' if tag.startswith('R3_') else 'R4' if tag in minutes else tag,budget_min=tag.split('_')[-1] if tag not in ['input','human'] else None,initial=init,layers=r['layers'],parts=r['parts'],pads=r['pads'],nets=r['nets'],**{h:t for h,t in rec.items() if h not in ['trial','commit_s','carried']},trial=rec.get('trial'),verified_s=rec.get('commit_s'),carried=rec.get('carried'),errors=json.dumps(err[tag],sort_keys=True),rule_hash=r['rule']))
 p3=R3/'cases'/v['r3case'];sel=r['m']['60']['trial'];nets['R3']=read(p3/'input.nets.json' if sel=='input' else p3/sel/'pcb.nets.json');nets['human']=read(R3/'comparison'/sid/'pcb.nets.json')
 nrows=[]
 for n,x in initial.items():
  if not x['open']:continue
  nr=dict(net=("'"+n) if n.startswith(('=','+','-','@')) else n,critical=x['critical'],input_open=x['open'])
  for tag,net in nets.items():
   for h in ['open','via','length','bends']:nr[tag+'_'+h]=net.get(n,{}).get(h)
  nrows.append(nr)
 csvout(detail/'nets.csv',nrows)
 meta={h:r[h] for h in ['project','layers','parts','pads','nets','width_mm','height_mm','initial','rule','human_mode','source','human_source']}
 return dict(**meta,id=sid,session=sess,spec=spec,m=m,errors=err,reason_counts=dict(collections.Counter(why for e in verdicts for why in e.get('reasons',[]))),seal=sha(d/'sealed.json'))
def build():
 validate();a=read(R3/'release'/'results.json');prev={v['board']:v for v in a['data']}
 rows=[];candidates=[];runs=[];paths={};verdicts={}
 data=[pack(v,prev[v['id']],rows,candidates,runs,paths,verdicts) for v in sorted(read(ROOT/'index.json'),key=lambda x:x['id'])]
 fields=[*minutes,*['R3_'+k for k in minutes],'human']
 groups={'all':data,'K01-K10':data[:10],'K11-K20':data[10:20],'K21-K30':data[20:]}
 groups['uninterrupted']=[v for v in data if v['session']['state']!='interrupted']
 groups['complex_valid']=[v for v in data[20:] if v['session']['state']!='interrupted']
 for name,pred in [('complete_sessions',lambda v:v['session']['state']=='completed'),('excl_K10',lambda v:v['id']!='K10'),('excl_K30',lambda v:v['id']!='K30')]:
  subset=[v for v in data if pred(v)]
  if subset:groups[name]=subset
 summary={g:{p:metrics(group,p) for p in fields} for g,group in groups.items()}
 changes={g:{k:paired(group,k,'R3_'+k) for k in minutes} for g,group in groups.items()}
 both={}
 for k in ['R3_60','human']:
  sample=[v for v in data if v['m'][k]['full'] and v['m']['60']['full']]
  both[k]=dict(ids=[v['id'] for v in sample],values={j:metrics(sample,j) for j in ['60',k]} if sample else {})
 report=dict(summary=summary,changes=changes,both=both,data=data,close=read(ROOT/'CLOSED.json')['time'],start=read(ROOT/'freeze.json')['when'],digest=sha(ROOT/'freeze.json'),closed_hash=sha(ROOT/'CLOSED.json'))
 put(ROOT/'local.json',paths);put(pub/'results.json',report);put(pub/'eligible.json',verdicts)
 csvout(pub/'metrics.csv',rows);csvout(pub/'candidates.csv',candidates);csvout(pub/'sessions.csv',runs)
 csvout(pub/'dimensions.csv',[v['spec'] for v in data])
 csvout(pub/'summary.csv',[dict(sample=group,series=k,**q) for group,val in summary.items() for k,q in val.items()])
 csvout(pub/'paired.csv',[dict(sample=group,minutes=k,**q) for group,val in changes.items() for k,q in val.items()])
 print('R4',summary['all']['60'],flush=True)
if __name__=='__main__':build()
