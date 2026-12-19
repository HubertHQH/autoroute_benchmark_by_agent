from pathlib import Path
import sys
src=Path('input/ButterStick.kicad_pcb').read_text(encoding='utf8').rstrip()[:-1]
names=dict(l.strip().split(' ',1) for l in open('nets') if l.strip()!='0')
def xy(i):
 return f'{107.5+(i%1601)*.05:.4f} {81.2+(i//1601)*.05:.4f}'
layers=['F.Cu','B.Cu','In2.Cu','In5.Cu','In4.Cu','In3.Cu','In6.Cu']
def zone(n,l,x=107.8,y=81.5,u=187.2,b=129.9):
 return f'''  (zone (net {n}) (net_name "{names[str(n)]}") (layer "In{l}.Cu") (hatch edge 0.5)
 (connect_pads yes (clearance 0.1)) (min_thickness 0.1)
 (fill yes (thermal_gap 0.2) (thermal_bridge_width 0.25))
 (polygon (pts (xy {x} {y})(xy {u} {y})(xy {u} {b})(xy {x} {b}))))\n'''
z=zone(1,1)+zone(1,6)+zone(2,3)+zone(176,4,115.5,92,138.2,115)+zone(7,4,138.35,91,165,120)
def output(path='paths'):
 out=[]
 for line in open(path):
  n,i,j,l,*w=map(int,line.split())
  if l<0:out.append(f'  (via (at {xy(i)}) (size 0.4) (drill 0.2) (layers "F.Cu" "B.Cu") (net {n}))')
  else:out.append(f'  (segment (start {xy(i)}) (end {xy(j)}) (width {(w or [100])[0]/1000}) (layer "{layers[l]}") (net {n}))')
 Path('ButterStick.kicad_pcb').write_text(src+'\n'.join(out)+'\n'+z+')\n',encoding='utf8')
if __name__=='__main__':output(*sys.argv[1:])
