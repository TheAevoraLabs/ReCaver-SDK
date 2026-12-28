from html import escape
from sources import GH,ORIGIN
from datetime import datetime
URL=ORIGIN+'site/'
def h(s):return escape(str(s),quote=True)
def date(s):return datetime.fromisoformat(s[:10]).strftime("%d %b %Y").lstrip("0")
def size(n):return f'{n/1048576:.2f} MiB' if n>=1048576 else f'{n/1024:.1f} KiB'
def link(url,label,kind=''):
    return f'<a class="{kind}" href="{h(url)}">{label}</a>'
def doc(path,label):
    return link(GH+'/blob/main/'+path,label+' ↗')
def icon(key):
    paths={
    'download':'M12 2v13m-5-5 5 5 5-5M4 15v5h16v-5',
    'arrow':'M3 12h17m-7-7 7 7-7 7',
    'code':'m7 7-5 5 5 5m10-10 5 5-5 5M14 3l-4 18',
    'box':'m2 7 10-5 10 5v11l-10 5-10-5ZM2 7l10 5 10-5m-10 5v11M7 4.5l10 5V13',
    'gate':'M2 21h20M4 21V9l3-5 5-2 5 2 3 5v12M8 21V10l4-3 4 3v11M2 9h5m10 0h5M12 2v4',
    'sword':'m5 19 4-4m-5-3 8 8M7 14l10-11 5-1-1 5-11 10M3 18l3 3-2 1-2-2Z',
    'book':'M12 6 7 4H2v15h5l5 2 5-2h5V4h-5l-5 2v15',
    'phone':'M6 2h12v20H6zM11 19h2',
    'github':'M9 22v-3.5c-4 1-4-2-6-2.5m12 6v-4c0-1-.4-1.5-1-2 3-.4 6-1.6 6-6 0-1.3-.5-2.6-1.5-3.5.3-.9.3-2.3-.1-3.5-1.5 0-3 .8-4 1.5-1.6-.4-3.3-.4-4.9 0C8.5 3.8 7 3 5.6 3c-.5 1.2-.5 2.6-.2 3.5C4.5 7.4 4 8.7 4 10c0 4.4 3 5.6 6 6-.6.6-1 1.4-1 2.5'}
    return f'<svg aria-hidden="true" class="ico" viewBox="0 0 24 24"><path d="{paths[key]}"/></svg>'
def label(s):return f'<div class="label">{h(s)}</div>'
def button(url,title,ico='arrow',style='gold'):
    return link(url,icon(ico)+title,'btn '+style)
def code(s):
    return '<pre><code>'+h(s)+'</code></pre>'
def heading(eyebrow,title,intro):
    return f'<div class="intro">{label(eyebrow)}<h1>{h(title)}</h1><p>{intro}</p></div>'
def filters(placeholder,groups):
    options=''
    for k,items in groups.items():
        options+=f'<select aria-label="Filter by {k}" data-key="{k}"><option value="">All {k}s</option>'+''.join(f'<option>{h(i)}</option>' for i in sorted(set(items)))+'</select>'
    return f'<div class="filters" hidden><input type="search" aria-label="{placeholder}" placeholder="{placeholder}">{options}<output aria-live="polite"></output></div><p hidden id="nothing">No matches. Try a shorter search or choose another filter.</p>'
def page(slug,title,desc,body):
    nav={'index':'Home','downloads':'Downloads','store':'Aevora Store','sdk':'Modding','releases':'Releases'}
    more={'engine':'ReCaver engine','ecosystem':'Ecosystem','guide':'Install guide','about':'About & community'}
    def links(group):
        return ''.join('<a href="'+k+'.html"'+(' aria-current="page"' if k==slug else '')+'>'+v+'</a>' for k,v in group.items())
    brand='<a class="brand" href="index.html"><img width="37" height="42" src="crest.svg" alt="">Aevora Labs</a>'
    return f'''<!doctype html>
<html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{h(title)} · Aevora Labs</title><meta name="description" content="{h(desc)}">
<meta property="og:title" content="{h(title)} · Aevora Labs"><meta property="og:description" content="{h(desc)}"><meta property="og:image" content="{URL}dusk.webp"><meta property="og:type" content="website">
<link rel="canonical" href="{URL}{slug}.html"><link rel="icon" href="crest.svg">
<link rel="preload" href="BreeSerif-Regular.ttf" as="font" type="font/ttf" crossorigin>
<link rel="stylesheet" href="theme.css"><script defer src="site.js"></script></head>
<body><a href="#main" class="skip">Skip to content</a><header><div class="wrap bar">{brand}
<button hidden id="menu" aria-expanded="false" aria-controls="nav">Menu ☰</button>
<nav id="nav">{links(nav)}<details id="more"><summary>Explore</summary><div>{links(more)}</div></details></nav>
{link(GH,icon('github')+'GitHub ↗','git')}</div></header>
<main id="main">{"<div class=wrap>" if slug!="index" else ""}{body}{"</div>" if slug!="index" else ""}</main>
<footer><div class="wrap"><div class="bar">{brand}<div>{links(more)}</div></div>
<p>Independent community software for Swordigo. Swordigo belongs to Touch Foo. Game content is not included. · {link("credits.html","Credits & licenses")} · {link(GH,"SDK source ↗")}</p></div></footer></body></html>'''
