from verify import *
def prefill(data):
    p=folder/src.name
    p.with_suffix('.kicad_pro').write_bytes(src.with_suffix('.kicad_pro').read_bytes())
    p.write_bytes(data)
    tmp=folder/('filled_'+str(time.time_ns())+'.kicad_pcb')
    run=subprocess.run([str(Path(cli).parent/'python.exe'),'kfill.py',str(p),str(tmp)],capture_output=True)
    (folder/'pcbnew.log').write_bytes(run.stdout+run.stderr)
    run.check_returncode()
    tx=tmp.read_text(encoding='utf-8')
    polygons=re.findall(r'\n\t\t\(filled_polygon\b.*?\n\t\t\)',tx,re.S)
    assert polygons
    print('polygons',len(polygons),[len(x) for x in polygons])
    return ''.join(polygons)
