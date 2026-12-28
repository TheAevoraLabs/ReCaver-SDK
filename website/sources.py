"""Read-only distribution adapters. Verify original bytes before parsing."""
from __future__ import annotations
import base64, hashlib, json, os, re, subprocess, tempfile, time
from dataclasses import dataclass
from datetime import datetime
from pathlib import Path
from urllib.request import Request, urlopen
from urllib.parse import quote

ROOT=Path(__file__).resolve().parent
REPO="TheAevoraLabs/ReCaver-SDK"
GH="https://github.com/"+REPO
ORIGIN="https://theaevoralabs.github.io/ReCaver-SDK/"
PLATFORMS={"linux-x86_64":"Linux x86-64","windows-x86_64":"Windows x86-64","android":"Android"}
PRODUCTS={"recaver/nightly":"ReCaver Nightly","recaver/light":"ReCaver Light","waygate/launcher":"Waygate","android":"ReLaunch"}
def require(ok, why):
    if not ok: raise ValueError(why)

def sha(data):
    return hashlib.sha256(data).hexdigest()

def signed(path:Path,key:str):
    raw=path.read_bytes()
    require(0<len(raw)<=(4194304 if key=="store" else 8192),"Invalid envelope size")
    payload,signature,end=raw.split(b"\n")
    require(not end,"Trailing bytes")
    data=base64.b64decode(payload,validate=True)
    with tempfile.NamedTemporaryFile() as f:
        f.write(base64.b64decode(signature,validate=True))
        f.flush()
        subprocess.run(["openssl","dgst","-sha256","-verify",ROOT/"keys"/(key+".pem"),
                        "-signature",f.name],input=data,check=True,stdout=subprocess.DEVNULL)
    return data.decode()

def page(number):
    headers={"Accept":"application/vnd.github+json","User-Agent":"Aevora-Pages"}
    if token:=os.environ.get("GITHUB_TOKEN"): headers["Authorization"]="Bearer "+token
    url=f"https://api.github.com/repos/{REPO}/releases?per_page=100&page={number}"
    with urlopen(Request(url,headers=headers),timeout=40) as r:
        return json.load(r)

def releases(get=page):
    found={}
    for n in range(1,101):
        rows=get(n)
        require(isinstance(rows,list),"Release API unavailable")
        for r in rows:
            if r.get("draft") or not r.get("published_at"): continue
            tag=r["tag_name"]
            if not re.match(r"^(?:desktop-(?:waygate|recaver)-(?:stable|beta)-\d+$|relaunch-(?:(?:stable|beta)-\d+$|\d)|(?:waygate|recaver(?:-sdk)?)-\d)",tag): continue
            require(re.fullmatch(r"[\w.-]+",tag) and r["html_url"]==GH+"/releases/tag/"+tag,"Release origin")
            datetime.fromisoformat(r["published_at"].replace("Z","+00:00"))
            for a in r["assets"]:
                require(a['size']>0 and a["browser_download_url"].startswith(GH+"/releases/download/"+tag+"/"),"Asset origin")
            if tag in found: require(found[tag]["id"]==r["id"],"Tag conflict")
            found[tag]=r
        if len(rows)<100:break
    else:raise ValueError("Pagination failed")
    require(found,"Empty release index")
    return dict(sorted(found.items(),key=lambda item:item[1]["published_at"],reverse=True))

@dataclass(frozen=True)
class Package:
    product:str
    platform:str
    channel:str
    version:str
    build:str
    sequence:int
    expiry:int
    size:int
    digest:str
    tag:str
    status:str
    date:str
    url:str

def channels(root:Path,history:dict,now=None):
    now=int(time.time()) if now is None else now
    feeds=[(f"update/desktop/{p}/stable/{host}/{edition}/catalog","stable") for k in PRODUCTS if "/" in k
           for p,edition in [k.split("/")] for host in PLATFORMS if host!="android"]
    feeds += [(f"update/{track}/catalog",track) for track in ("beta","stable")]
    for path,key in feeds:
        raw=signed(root/path,key)
        withdrawn=False
        if path.startswith("update/desktop"):
            d=json.loads(raw)
            require(d["schema"]=="Waygate-Desktop/1" and path=="update/desktop/{product}/{channel}/{platform}/{edition}/catalog".format(**d),"Desktop scope")
            product=d["product"]+"/"+d["edition"]
            platform=d["platform"]
            expiry,size,digest=d["expires"],d["size"],d["sha256"]
            seq,art=d["sequence"],d["artifact"]
            require(0<art<=seq and d["build"]>0 and expiry-now<=32*86400 and type(d['withdrawn'])==bool,"Desktop metadata")
            version,build,withdrawn=d["version"],str(d["build"]),d["withdrawn"]
            tag=f"desktop-{d['product']}-{key}-{art}"
            ext=".zip"
        else:
            lines=raw.splitlines()
            require(len(lines)==14 and lines[:3]==["ReLaunch-APK/2","in.aevora.launcher",key],"APK scope")
            seq,issued,expiry,code,api,size=map(int,lines[3:9])
            require(0<issued<=now and issued<expiry and seq>0 and code>0 and api>0,"APK metadata")
            product=platform="android"
            digest=lines[9]
            art=int(lines[13])
            require(0<art<=seq,"APK artifact")
            tag=f"relaunch-{key}-{art}"
            version=f"versionCode {code}"
            build=f"API {api}+"
            ext=".apk"
        require(re.fullmatch("[0-9a-f]{64}",digest) and 0<size<=384<<20,"Invalid size or SHA-256")
        status="Withdrawn" if withdrawn else ("Expired" if expiry<=now else "Current")
        url=date=""
        if status=="Current":
            r=history[tag]
            matches=[a for a in r["assets"] if a["name"]==digest+ext]
            require(len(matches)==1 and matches[0]["size"]==size and matches[0].get("digest") in (None,"sha256:"+digest),"Release mismatch")
            url=matches[0]["browser_download_url"]
            require(url==GH+"/releases/download/"+tag+"/"+digest+ext,"Unexpected destination")
            date=r["published_at"][:10]
            if platform=="android":
                body=r["body"] or ""
                title=re.search(r"(?:ReLaunch|Aevora Launcher) (\d+\.\d+(?:\.\d+)?)",body)
                if title: version=title.group(1)+" · "+version
                if "ARM64" in body and "ARMv7" in body:build+=" · ARM64 + ARMv7"
        yield Package(PRODUCTS[product],PLATFORMS[platform],key,version,build,seq,expiry,size,digest,tag,status,date,url)

def mods(root:Path):
    doc=json.loads(signed(root/"mods/catalog","store"))
    require(doc['schema']=='aevora-mods/1' and doc['mods'],"Empty or invalid mod catalog")
    seen=set()
    for m in doc["mods"]:
        digest=m["sha256"]
        require(re.fullmatch(r"[A-Za-z0-9_-]+(?:\.[A-Za-z0-9_-]+)*",m["id"]) and m["id"] not in seen,"Duplicate or invalid mod")
        seen.add(m["id"])
        require(m['version'] and re.fullmatch('[0-9a-f]{64}',digest) and 0<m["bytes"]<=64<<20,"Invalid mod metadata")
        p=root/"mods"/(digest+".zip")
        require(p.stat().st_size==m["bytes"] and sha(p.read_bytes())==digest,"Mod archive mismatch")
        if icon:=m.get("icon"):
            require(icon.startswith(ORIGIN+"mods/") and re.fullmatch("[a-zA-Z0-9_-]+[.]png",icon.split("/")[-1]) and icon==ORIGIN+"mods/"+icon.split("/")[-1] and (root/"mods"/icon.split("/")[-1]).is_file(),"Mod icon")
        # Verified metadata from this exact ZIP's mod.toml and ELF header.
        # Never transfer those observations across package updates.
        if digest=="3605cf703b440536e2b611e369e058138ee4fb76a7218a41d6cbb8cf8f29d24b":
            m.setdefault("author","Quantum Creeper / Aevora Labs")
            m.setdefault("platforms",["arm64-v8a"])
        yield dict(m,url=ORIGIN+"mods/"+p.name)
