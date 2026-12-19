from pathlib import Path
def graft(dest,src1,src2,nets):
 a=[row for row in Path(src1+'.sol').read_text().splitlines() if int(row.split()[0]) not in nets]
 b=[row for row in Path(src2+'.sol').read_text().splitlines() if int(row.split()[0]) in nets]
 Path(dest+'.sol').write_text('\n'.join(a+b)+'\n')
graft('mix','op3','op2',[79])
