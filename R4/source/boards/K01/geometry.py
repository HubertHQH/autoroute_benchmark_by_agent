from pathlib import Path
import re,math
src=next(Path("input").glob("*.kicad_pcb"))
raw=src.read_bytes()
s=raw.decode()
P={}
for fp in s.split('\n\t(footprint ')[1:]:
    ref,val=re.findall(r'\(property "(?:Reference|Value)" "([^"]+)"',fp)[:2]
    x,y,*a=map(float,re.search(r'\(at ([^)]*)',fp)[1].split())
    t=-math.radians(a[0] if a else 0)
    for pad in fp.split('\n\t\t(pad ')[1:]:
        name=ref+'.'+pad.split('"')[1]
        dx,dy,*rot=map(float,re.search(r'\(at ([^)]*)',pad)[1].split())
        w,h=map(float,re.search(r'\(size ([^)]*)',pad)[1].split())
        if rot and rot[0]%180: w,h=h,w
        net=int(re.search(r'\(net (\d+)',pad)[1])
        P[name]=(round(x+dx*math.cos(t)-dy*math.sin(t),6),round(y+dx*math.sin(t)+dy*math.cos(t),6),net,w,h,pad.split()[2])
        if __name__=='__main__':print(name,P[name],val)
if __name__=='__main__':
    for n in sorted(set(p[2] for p in P.values())):print(n,[(k,*p[:2]) for k,p in P.items() if p[2]==n])
