from pathlib import Path
s=Path('finish.py').read_text().replace("in open('planes.txt'):","in list(open('planes.txt'))+list(open('localplanes.txt')):").replace("  xy=","  layer=l if l=='F' else 'In'+l\n  xy=").replace('(layer "In{l}.Cu")(uuid "{uuid.uuid4()}")(hatch edge 0.508)\n  (connect_pads yes (clearance 0.125))(min_thickness 0.12)', '(layer "{layer}.Cu")(uuid "{uuid.uuid4()}")(hatch edge 0.508)\n  (connect_pads yes (clearance 0.125))(min_thickness 0.12)')
Path('finalize.py').write_text(s)
Path('stage.py').write_text(Path('post.py').read_text().replace('from finish','from finalize'))
