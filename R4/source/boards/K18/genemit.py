from pathlib import Path
s=Path('write.py').read_text().replace(' i=d.rindex', ''' for line in open('planes.txt'):
  if not line.strip() or line.startswith('#'):continue
  l,n,*pts=line.split()
  xy=' '.join(f'(xy {a} {b})' for a,b in zip(pts[0::2],pts[1::2]))
  s.append(f"""(zone (net {n})(net_name "{nets[int(n)].decode()}")(layer "In{l}.Cu")(uuid "{uuid.uuid4()}")(hatch edge 0.508)
  (connect_pads yes (clearance 0.125))(min_thickness 0.12)(filled_areas_thickness no)
  (fill yes (thermal_gap 0.3)(thermal_bridge_width 0.3))
  (polygon (pts {xy})))""")
 i=d.rindex''')
Path('emit.py').write_text(s)
