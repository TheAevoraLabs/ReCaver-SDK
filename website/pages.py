from datetime import timezone
from layout import *
from sources import PLATFORMS, PRODUCTS, ROOT
import re

WAY="https://github.com/TheAevoraLabs/CaverWaygate"
RUBY="https://github.com/TheAevoraLabs/RubyStudio"
RT="https://raw.githubusercontent.com/TheAevoraLabs/RubyTouch/3d82b030de494a037b576fa2e550b809638e21bc/fastlane/metadata/android/en-US/images/phoneScreenshots/2.png"
def feature(key,name,text,url,action):
    return f'<article class="feature">{icon(key)}<h3>{h(name)}</h3><p>{text}</p>{link(url,action+" →")}</article>'

def home(packages,history):
    nightly=[p for p in packages if p.product=="ReCaver Nightly" and p.status=="Current"]
    versions=sorted(set(p.version for p in nightly))
    release='ReCaver '+versions[0] if len(versions)==1 else 'Engine downloads'
    stamp=max((p.date for p in nightly),default='')
    newest=next((r for tag,r in history.items() if not tag.startswith('desktop-') and len(r.get('body') or '')>100),next(iter(history.values())))
    return f'''<div class="hero"><div class="wrap">{label('Swordigo community project')}
<h1>ReCaver</h1>
<p>A native engine for Swordigo. Play on desktop and Android, explore community mods, or build your own with the Aevora SDK.</p>
<div class="actions">{button("downloads.html","Downloads","download")}{button("engine.html","Explore engine","arrow","outline")}</div></div></div>
<aside class="news"><div class="wrap line"><span class="kicker">Engine feed</span><b>{h(release)}{" · Nightly" if nightly else ""}</b><time>{date(stamp) if stamp else ""}</time>{link("releases.html","Release notes "+icon("arrow"))}</div></aside>
<div class="wrap"><section>{label('The ecosystem')}<h2>Play, explore, build</h2>
<div class="grid">
{feature('gate','Play with Waygate','Import your copy of Swordigo, choose an engine and keep a separate save for each mod profile.','guide.html','Set up the launcher')}
{feature('box','Browse the Store','Check which mods run on your device and get their packages from the same catalog the launcher uses.','store.html','Visit Aevora Store')}
{feature('code','Build a mod','Inspect the engine headers, run a Lua example or compile a native extension.','sdk.html','Open the SDK')}
</div></section>
<section class="split"><div>{label("Inside ReCaver")}<h2>Two ways to render the same world</h2><p>Nightly supports Vulkan and programmable OpenGL. Light keeps a fixed-function path for older graphics hardware. Both use resources from your own game.</p>{link('engine.html','Compare engine editions →')}</div>
<figure>{link(RT,f'<img src="{RT}" width="1600" height="720" loading="lazy" alt="A cavern with stone arches over lava in the Ruby Touch scene editor">')}<figcaption>A Swordigo scene in Ruby Touch · Aevora Labs</figcaption></figure></section>
<section class="split"><div>{label('Latest detailed notes')}<h2>{h(release_name(newest))}</h2><p>{h(excerpt(newest))}</p>{link(newest["html_url"],"GitHub release ↗")}</div>
<div>{label('Community')}<h2>Work with Aevora Labs</h2><p>Read the public SDK, test a specific build or report a reproducible problem.</p>{link("about.html","Project and community →")}</div></section></div>'''

def downloads(packages):
    body=heading("Distribution","Downloads","Start with a launcher to manage profiles and game assets. Choose a standalone engine if you already have extracted resources.")
    body+='<noscript>Check the catalog expiry in the checksum section before downloading. Enable JavaScript to disable expired links automatically.</noscript><p data-suggest class="muted"></p>'+filters("Search packages",{"platform":[p.platform for p in packages],"product":[p.product for p in packages],"channel":[p.channel for p in packages]})
    body+='<div class="list">'
    notes={"Waygate":"Desktop launcher · Manages your game files, saves and mods.","ReLaunch":"Android launcher · Import a legally obtained copy of Swordigo.","ReCaver Nightly":"Standalone engine · Vulkan or programmable OpenGL.","ReCaver Light":"Standalone engine · Fixed-function OpenGL for legacy hardware."}
    for p in sorted(packages,key=lambda p:(p.product.startswith("ReCaver"),p.product.endswith("Light"),p.platform,p.status)):
        ext="APK" if p.platform=="Android" else "ZIP"
        if p.url:
            action=f'<a class="btn gold" data-expires="{p.expiry}" href="{h(p.url)}">{icon("download")}Download {ext}</a>'
            more=f'''<div class="meta"><strong>{h(p.version)}</strong> · {"Build " if ext=="ZIP" else ""}{h(p.build)} · {size(p.size)} · {date(p.date)}</div>
            <p>{notes[p.product]}</p><details><summary>Checksum &amp; release</summary>{code("SHA-256  "+p.digest)}
            {link(GH+"/releases/tag/"+p.tag,h(p.tag)+" ↗")} · Catalog #{p.sequence} · Valid until {datetime.fromtimestamp(p.expiry,timezone.utc).strftime("%d %b %Y %H:%M UTC")}</details>'''
        else:
            more=f'<p>{p.status} channel record. No current download from this feed.</p>'
            action=link("releases.html","View archive →")
        body+=f'''<article data-entry data-platform="{h(p.platform)}" data-product="{h(p.product)}" data-channel="{p.channel}">
        <div><div class="kicker">{h(p.platform)} · {p.channel}</div><h2>{h(p.product)}</h2>{more}</div>{action}</article>'''
    return body+'''</div><aside class="note">Nightly is an edition. The channel above each package comes from its signed catalog. SHA-256 identifies the release file. Check your local download before running it. <a href="guide.html">Installation guide →</a></aside>'''

def release_name(r):
    tag=r['tag_name']
    if tag.startswith("desktop-") and tag==r["name"] and (r.get("body") or "").strip():
        return ("Waygate" if "waygate" in tag else "ReCaver")+" · "+r['body'].strip().splitlines()[0][:85]
    return r["name"] or tag

def excerpt(r):
    lines=[s.strip(" -*#") for s in (r.get('body') or '').splitlines() if s and not s.startswith('#')]
    return (lines or [r["tag_name"]])[0][:250]

def archive(history):
    rows=[];products=set();platforms=set();tracks=set()
    for tag,r in history.items():
        names=' '.join(a['name'] for a in r['assets']).lower()
        text=(tag+' '+release_name(r)+' '+names).lower()
        group=[n for n in ('ReCaver','Waygate','ReLaunch','SDK') if n.lower() in text]
        hosts=[n for n in ('Linux','Windows','Android') if n.lower() in text or (n=='Android' and '.apk' in names)]
        track=next((x for x in ('stable','beta','preview','candidate') if '-'+x in tag),'untagged')
        products.update(group);platforms.update(hosts);tracks.add(track)
        files=''.join('<li>'+link(a['browser_download_url'],h(a['name']))+' · '+size(a['size'])+'</li>' for a in r['assets'])
        rows.append(f'''<article class="record" data-entry data-product="{'|'.join(group)}" data-channel="{track}" data-platform="{'|'.join(hosts)}">
        <div class="meta"><strong>{date(r['published_at'])}</strong> · {track} · {'GitHub prerelease' if r['prerelease'] else 'GitHub release'} · {', '.join(hosts) or 'See notes'}</div>
        <h2>{h(release_name(r))}</h2><small>{h(tag)}</small>
        <details><summary>Release notes &amp; {len(r['assets'])} files</summary><div class="notes">{h(r['body'] or 'See the original release.')}</div><ul>{files}</ul></details>
        {link(r['html_url'],'Original release ↗')}</article>''')
    return heading("History","Release archive",'Official publications in reverse date order. Historical files may have been superseded. For current channel selections use <a href="downloads.html">Downloads</a>.')+filters("Search notes, tags and files",{"product":products,"platform":platforms,"channel":tracks})+''.join(rows)

def mod_name(m):return m.get("name") or m["id"]
def mod_hosts(m):
    mapping={"windows-x64":"Windows x86-64","linux-x86_64":"Linux x86-64","arm64-v8a":"Android ARM64","armeabi-v7a":"Android ARMv7"}
    return [mapping.get(x,x) for x in (m.get("platforms") or [])] or (["Android · ABI unspecified"] if "for Android" in m.get("description","") else ["Unspecified"])

def store_page(modlist,detail=False):
    if not detail:
        html=heading("Community mods","Aevora Store","Browse the signed launcher catalog. Check the platform and engine notes before importing a ZIP. Native mods run with your account permissions.")
        html+=filters("Search titles, authors and descriptions",{"platform":[p for m in modlist for p in mod_hosts(m)]})
    else:html=heading("Aevora Store",mod_name(modlist[0]),link("store.html","← Back to all mods"))
    for m in modlist:
        img=f'<img alt="" width="104" height="104" src="icons/{m["id"]}.png">' if m.get("icon") else icon("box")
        hosts=mod_hosts(m)
        html+=f'''<article class="record storeitem" data-entry data-platform="{h('|'.join(hosts))}">{img}<div>
        <h2>{h(mod_name(m))}</h2><div class="meta">{h(m.get("author") or "Author not listed")} · {h(m["version"])} · {size(m["bytes"])} {h(m.get("releaseDate",""))}</div>
        <p>{h(m.get("description",""))}</p><p><strong>{h(' / '.join(hosts))}</strong></p>'''
        if detail:
            html+=f'''<p>{h(m.get("longDescription") or "No further build requirements were published in the listing.")}</p>
            {button(m['url'],"Download ZIP","download")}{code("SHA-256  "+m["sha256"])}{link("guide.html#mods","Install in a new profile →")}'''
        else:html+=link("mod-"+m["id"]+".html","Compatibility & download →")
        html+='</div></article>'
    return html+link(ORIGIN+'mods/catalog','Original catalog ↗')
