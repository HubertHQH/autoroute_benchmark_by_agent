from pathlib import Path
import hashlib
import four,build
build.output("paths012")
local=Path("ButterStick.kicad_pcb").read_bytes()
submitted=Path("submit/012.kicad_pcb").read_bytes()
assert local==submitted
print("012 byte-for-byte match, SHA-256",hashlib.sha256(local).hexdigest())
