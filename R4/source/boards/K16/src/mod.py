from verify import *
def bridge(f):
 L=[s for s in Path(f).read_text().splitlines() if not s.startswith('217 ')]
 L+= [s for s in Path('ebr').read_text().splitlines() if s.startswith('217 ') or s.startswith('218 1 ') and s.endswith('0.2032')]
 Path(f+'b').write_text('\n'.join(L)+'\n');Path(f+'b.plane').touch()
 return f+'b'
if __name__=='__main__':verify(bridge(sys.argv[1]))
