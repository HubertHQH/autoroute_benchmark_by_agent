from pathlib import Path
s=Path('polish.cpp').read_text().replace('int main(', '#include "share.h"\nint main(').replace(' if(atoi(argv[2])<=-3)', ' if(atoi(argv[2])>5)share(atoi(argv[2]));\n else if(atoi(argv[2])<=-3)')
s=s.replace('viacost=','viacost=')
Path('refine.cpp').write_text(s)
s=Path('polish.h').read_text().replace('if(!plane(tasks[i].n))order.push_back(i);','if(!plane(tasks[i].n)&&!(tasks[i].n>=117&&tasks[i].n<=125)&&tasks[i].n!=275&&tasks[i].n!=276)order.push_back(i);')
Path('polish.h').write_text(s)
