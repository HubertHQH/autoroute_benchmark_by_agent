from write import *
p=sys.argv[1]
with open(p+'g','wb') as f: subprocess.run(['st.exe',p],stdout=f,check=True)
make(open(p).readlines()+open(p+'g').readlines())
check(p+'.json')
