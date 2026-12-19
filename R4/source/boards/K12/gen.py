from test import *
name=sys.argv[1]
Path(name+'.kicad_pcb').write_text(make(name+'.tr'),encoding='utf8')
shutil.copy('input/ulx3s.kicad_pro',name+'.kicad_pro')
