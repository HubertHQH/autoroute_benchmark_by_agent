from verify import *
def fill(path):
    p=folder/src.name
    p.with_suffix('.kicad_pro').write_bytes(src.with_suffix('.kicad_pro').read_bytes())
    p.write_bytes(path.read_bytes())
    run=subprocess.run([cli,'pcb','drc','--format','json','--refill-zones','--save-board','-o',str(folder/'fill.drc.json'),str(p)],capture_output=True)
    (folder/'fill.log').write_bytes(run.stdout+run.stderr)
    run.check_returncode()
    tx=p.read_text(encoding='utf-8')
    polygons=re.findall(r'\n\t\t\(filled_polygon\b.*?\n\t\t\)',tx,re.S)
    assert polygons
    print('polygons',len(polygons),[len(x) for x in polygons])
    return ''.join(polygons)
if __name__=='__main__':fill(Path(sys.argv[1]))
