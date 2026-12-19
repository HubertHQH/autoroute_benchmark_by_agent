from pathlib import Path
s=Path("polish.cpp").read_text().split("void load(")[0]
t=Path("path.cpp").read_text()
s+=t[t.index("int main("):]
s=s.replace("vc=430,turn=27,factor=115","vc=720,turn=39,factor=121").replace("planeVia=280","planeVia=355").replace("roundno<80","roundno<48").replace("12+roundno*5","18+roundno*7").replace("history(8+roundno/4)","history(14+roundno/4)")
Path('seed.cpp').write_text(s)

