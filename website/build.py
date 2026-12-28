"""Build a new, isolated subtree. Nothing under the distribution input is writable here."""
from argparse import ArgumentParser
from html.parser import HTMLParser
import json,shutil,subprocess,sys,re
from pathlib import Path
from urllib.parse import urlsplit
from sources import ROOT,channels,mods,releases,require,sha
from pages import home,downloads,store_page,archive
from content import developer,articles
from layout import page,URL

class Check(HTMLParser):
    def __init__(self):
        super().__init__()
        self.ids=set()
        self.refs=[]
        self.headings=0
    def handle_starttag(self,tag,attrs):
        d=dict(attrs)
        if 'id' in d:
            require(d['id'] not in self.ids,'duplicate ID')
            self.ids.add(d['id'])
        if tag=='img':require('alt' in d,'Missing alt')
        if tag=='h1':self.headings+=1
        if tag in ('img','script','a','link'):
            self.refs.append(d['href' if tag in ('a','link') else 'src'])

def validate(out):
    pages={}
    for file in out.glob('*.html'):
        scan=Check()
        content=file.read_text()
        require(not re.search(r'gh[pousr]_[A-Za-z0-9]{20,}|github_pat_|-----BEGIN [A-Z ]*PRIVATE KEY|/home/[^/ ]+/',content),'Potential private data')
        scan.feed(content)
        require(scan.headings==1,'Page heading')
        pages[file.name]=scan
    for name,info in pages.items():
        for ref in info.refs:
            u=urlsplit(ref)
            if u.scheme:
                require(u.scheme=='https' and u.netloc in ['github.com','raw.githubusercontent.com','theaevoralabs.github.io'],ref)
                continue
            target=u.path or name
            require(not u.netloc and (out/target).is_file(),name+' → '+ref)
            if u.fragment:require(u.fragment in pages[target].ids,'Missing anchor '+ref)
    print(len(pages),'pages;',sum(len(p.refs) for p in pages.values()),'references checked')

def build(base,out,history):
    require(not out.exists(),'Build into a fresh empty path')
    require(not out.resolve().is_relative_to(base.resolve()),'Build outside Pages')
    packages=list(channels(base,history))
    listings=list(mods(base))
    headers=subprocess.check_output(['git','ls-tree','-r','--name-only','HEAD','include'],cwd=ROOT.parent,text=True).splitlines()
    headers=[p for p in headers if p.endswith(('.h','.hpp'))]
    require(headers,'Missing SDK headers')
    files=set(subprocess.check_output(['git','ls-tree','-r','--name-only','HEAD'],cwd=ROOT.parent,text=True).splitlines())
    if (base/'site/nexus.json').is_file():
        previous=json.loads((base/'site/nexus.json').read_bytes())
        require(len(history)>=previous['records'],'Release index shrank; review upstream changes before publishing')
    shutil.copytree(ROOT/'static',out)
    (out/'icons').mkdir()
    for m in listings:
        if m.get('icon'):
            shutil.copyfile(base/'mods'/m['icon'].split('/')[-1],out/'icons'/(m['id']+'.png'))
    sections=[
        ('index','ReCaver','The independent Swordigo runtime, launchers, mod catalog and development kit.',home(packages,history)),
        ('downloads','Downloads','Current signed channels for Windows, Linux and Android.',downloads(packages)),
        ('releases','Release archive','Historical releases, notes and packages.',archive(history)),
        ('store','Aevora Store','Search community mods and check host requirements.',store_page(listings)),
        ('sdk','Developer portal','Build a first extension and search the ReCaver headers.',developer(headers)),
        *articles()]
    for m in listings:sections.append(('mod-'+m['id'],m['name'],m['description'],store_page([m],True)))
    sitemap=''
    for slug,title,desc,body in sections:
        (out/(slug+'.html')).write_text(page(slug,title,desc,body))
        sitemap+=f'<url><loc>{URL}{slug}.html</loc></url>\n'
    (out/'sitemap.xml').write_text('<urlset xmlns="http://www.sitemaps.org/schemas/sitemap/0.9">'+sitemap+'</urlset>')
    (out/'robots.txt').write_text('User-agent: *\nAllow: /ReCaver-SDK/site/\nSitemap: '+URL+'sitemap.xml\n')
    (out/'nexus.json').write_text(json.dumps({'owner':'Aevora Labs Nexus','catalogs':{str(p.relative_to(base)):sha(p.read_bytes()) for p in sorted(base.rglob('catalog')) if '.git' not in p.parts and 'site' not in p.parts},'records':len(history),'files':{str(p.relative_to(out)):sha(p.read_bytes()) for p in sorted(out.rglob('*')) if p.is_file()}},indent=2))
    validate(out)
    for file in out.glob('*.html'):
        for path in re.findall(r'github.com/TheAevoraLabs/ReCaver-SDK/blob/main/([^"#]+)"',file.read_text()):
            require(path in files,'Missing SDK target '+path)
    print(len(headers),'headers;',len(history),'releases;',len(listings),'mods;',len(packages),'channels')
if __name__=='__main__':
    parser=ArgumentParser()
    parser.add_argument('base',type=Path)
    parser.add_argument('output',type=Path)
    parser.add_argument('--fixture',type=Path)
    a=parser.parse_args()
    build(a.base,a.output,releases(lambda n: json.loads(a.fixture.read_text())[100*(n-1):100*n]) if a.fixture else releases())
