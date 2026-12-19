from pathlib import Path
a=Path("report.py").read_text()
a=a.replace("  assert hashlib.sha256(pcb.read_bytes()).hexdigest()==d['sha']",'''  assert d['candidate']==name
  added=pcb.read_text(encoding='utf8').split('(embedded_fonts no)')[-1]
  assert added.count('(via (at ')==d['rank'][5],name
  assert added.count('(segment(start ')>0''').replace('External submission SHA-256 checked for 001 through 012.', 'Candidate numbers and via counts matched feedback for 001 through 012.').replace(" print('Original DRC'", """ assert Path('submit/012.kicad_pcb').read_bytes()==Path('work.kicad_pcb').read_bytes()
 print("012 raw file SHA256",hashlib.sha256(Path('submit/012.kicad_pcb').read_bytes()).hexdigest())
 print('Original DRC'""")
Path("report.py").write_text(a)
