from test import *
def strip(name):
 return [t for t in load(name) if not(t[0] in (56,57) and t[2]==.1778)]
if __name__=='__main__':check(strip(sys.argv[1]),'new'+sys.argv[1],True)
