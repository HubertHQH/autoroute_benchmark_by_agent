import pathlib,json
with open('results.tsv','w') as f:
 print('id seconds valid missing done critical loose vias length_mm bends new_errors'.replace(' ','\t'),file=f)
 for path in sorted(pathlib.Path('feedback').glob('???.json')):
  d=json.load(open(path))
  r=d['rank']
  print(path.stem,round(d['elapsed'],1),d['eligible'],d['missing'],d['done'],d['critical_done'],d['loose'],r[5],r[6],r[7],d['new_errors'],sep='\t',file=f)
