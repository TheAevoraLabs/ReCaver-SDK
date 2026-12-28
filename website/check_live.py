"""Check the HTTP response bodies against the exact publication checkout."""
import sys
from pathlib import Path
from urllib.parse import quote
from urllib.request import urlopen
from guard import baseline
from sources import ORIGIN,require,sha

def check(base):
    files=baseline(base)
    for p in (base/'site').rglob('*'):
        if p.is_file():files[str(p.relative_to(base))]=sha(p.read_bytes())
    for name,digest in sorted(files.items()):
        if name=='.nojekyll':continue  # Pages configuration marker
        with urlopen(ORIGIN+quote(name),timeout=25) as response:
            require(sha(response.read())==digest,'HTTP mismatch '+name)
        print('OK',name)

if __name__=='__main__': check(Path(sys.argv[1]))
