from pathlib import Path
import os,sys,subprocess,json,shutil,time,datetime,hashlib
ROOT=Path(__file__).resolve().parent.parent
BIN=Path(r'C:\Program Files\KiCad\10.0dsh\bin')
def stamp():return datetime.datetime.now().astimezone().isoformat()
def sha(p):return hashlib.sha256(p.read_bytes()).hexdigest()
def read(p):return json.loads(p.read_text(encoding='utf-8-sig'))
def put(p,a):
 t=p.with_suffix('.tmp')
 t.write_text(json.dumps(a,ensure_ascii=False,indent=1),encoding='utf8');t.replace(p)
def args():
 cmd=[shutil.which('codex'),'exec','-m','gpt-6.3-astra','-c','model_reasoning_effort="high"','--ephemeral','--json','--skip-git-repo-check','--ignore-user-config','-s','workspace-write','-c','web_search="disabled"','-c','approval_policy="never"','-c','windows.sandbox="unelevated"']
 for flag in ['apps','browser_use','memories','multi_agent','multi_agent_v2','plugins']:
  cmd+=['--disable',flag]
 return cmd+['--enable','skip_host_skill_discovery','-']
def env():
 return {k:v for k,v in os.environ.items() if not k.startswith('CODEX_') or k=='CODEX_HOME'}
if __name__=='__main__':
 name=sys.argv[1]
 with (ROOT/(name+'.jsonl')).open('wb') as out,(ROOT/(name+'.err')).open('wb') as err:
  p=subprocess.run(args(),input=(ROOT/'check.txt').read_bytes(),cwd=ROOT/'pilot',env=env(),stdout=out,stderr=err,timeout=180)
 print(p.returncode)

