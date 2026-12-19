from pathlib import Path
s=Path('refine.cpp').read_text().replace('bool route(Task&t','inline int margin(int,int);\nbool route(Task&t')
s=s.replace('int main(', '#include "rails.h"\nint main(').replace(' if(atoi(argv[2])>5)', ' if(atoi(argv[2])==1||atoi(argv[2])==2)rail(atoi(argv[2]));\n else if(atoi(argv[2])>5)')
s=s.replace('if(hard&&c.par>=0', 'if(hard)dc+=margin(u,n);\n if(hard&&c.par>=0')
Path('rails.cpp').write_text(s)
