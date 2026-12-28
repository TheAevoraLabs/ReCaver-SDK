"""Copy into the owned namespace only. Fail on missing or changed upstream paths."""
import json, subprocess, shutil, sys
from pathlib import Path
from sources import require, sha, ROOT

def inventory(root):
    files={}
    for p in root.rglob('*'):
        rel=p.relative_to(root)
        if rel.parts[0]=='.git': continue
        require(not p.is_symlink(),"Unexpected link: "+str(p))
        if rel.parts[0]!='site' and p.is_file(): files[str(rel)]=sha(p.read_bytes())
    return files

def baseline(root):
    hashes=inventory(root)
    original=[line.split('  ./',1)[1] for line in (ROOT/'initial-pages.sha256').read_text().splitlines()]
    for name in original: require(name in hashes,"Missing production file: "+name)
    return hashes

def compose(root,output):
    before=baseline(root)
    manifest=json.loads((output/'nexus.json').read_text())
    require(manifest['owner']=='Aevora Labs Nexus','Unknown source')
    require(manifest['catalogs']=={k:v for k,v in before.items() if k.endswith('/catalog')},'Stale build')
    require(all(not f.is_symlink() for f in output.rglob('*')), 'Unexpected output link')
    require(manifest['files']=={str(f.relative_to(output)):sha(f.read_bytes()) for f in output.rglob('*')
        if f.is_file() and f!=output/'nexus.json'}, 'Staged bytes changed')
    existing=root/'site'
    if existing.exists():
        old=json.loads((existing/'nexus.json').read_text())
        require(old['owner']=='Aevora Labs Nexus','Namespace collision')
        for p in existing.rglob('*'):
            if p.is_file() and p!=existing/'nexus.json':
                require(old['files'].get(str(p.relative_to(existing)))==sha(p.read_bytes()),'Unmanaged change in site')
        shutil.rmtree(existing)
    shutil.copytree(output,existing)
    require(before==inventory(root),'Distribution bytes changed')
    return before

if __name__=='__main__':
    base,source=map(Path,sys.argv[1:])
    files=compose(base,source)
    for name,digest in sorted(files.items()):print(digest,' '+name)
