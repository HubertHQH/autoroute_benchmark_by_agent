from pathlib import Path
def trim(src,dst):
 s=Path(src).read_text()
 # Trim the three short double-backs that terminate within pads.
 skip=['5 0 170.736328 95.497157 170.536328 95.497157','465 1 168.636328 99.097157 168.636328 99.197157','465 0 167.536328 93.297157 167.536328 93.497157']
 s='\n'.join(row for row in s.splitlines() if not any(row.startswith(t) for t in skip))+'\n'
 s=s.replace('45 0 154.036328 111.297157 155.936328 111.297157','45 0 154.036328 111.297157 154.436328 110.897157 0.140000\n45 0 154.436328 110.897157 155.936328 110.897157').replace('45 0 155.936328 111.297157','45 0 155.936328 110.897157').replace('159.536328 107.697157','159.136328 107.697157')
 Path(dst).write_text(s)
if __name__=='__main__':
 import sys
 trim(*sys.argv[1:])
