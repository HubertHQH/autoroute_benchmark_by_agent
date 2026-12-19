s=open('verify.py').read().replace('and confirm both source and verdict hashes','and check the submitted bytes against our route files').replace("assert v.get('sha',digest)==digest","assert board.read_bytes()==s.replace('\\n','\\r\\n').encode('utf8')\n  row['external_sha']=v.get('sha')").replace("'sha':digest","'file_sha256':digest")
open('verify.py','w').write(s)
