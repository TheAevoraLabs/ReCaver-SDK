'use strict';
const one = s => document.querySelector(s);
const all = s => Array.from(document.querySelectorAll(s));
const menu = one('#menu'), nav = one('#nav'), more = one('#more');
menu.hidden = false;
document.documentElement.classList.add('js');
function toggle(open) {
  nav.classList.toggle('open', open);
  menu.setAttribute('aria-expanded', String(open));
  menu.textContent = open ? 'Close ×' : 'Menu ☰';
}
menu.onclick = () => toggle(!nav.classList.contains('open'));
document.addEventListener('keydown', e => {
  if (e.key !== 'Escape') return;
  if (more.open) {more.open=false;more.querySelector('summary').focus()}
  else if (nav.classList.contains('open')) {toggle(false);menu.focus()}
});
document.addEventListener('click', e => {
  if (!more.contains(e.target)) more.open=false;
  if (!nav.contains(e.target) && !menu.contains(e.target)) toggle(false);
});
const filters = one('.filters');
if (filters) {
  const list=all('[data-entry]'), selects=all('.filters select');
  filters.hidden=false;
  const suggestion=one('[data-suggest]');
  if(suggestion){
    const ua=navigator.userAgent;
    const platform=/Android/.test(ua)?'Android':/Win64|WOW64/.test(ua)?'Windows x86-64':/Linux x86_64/.test(ua)?'Linux x86-64':'';
    if(platform) {
      suggestion.textContent='Suggested for this browser · '+platform;
      selects[0].value=platform;
    }
  }
  function filter(){
    const query=one('.filters input').value.trim().toLowerCase();
    let n=0;
    for(const el of list){
      const match=selects.every(s=>!s.value || (el.dataset[s.dataset.key]||'').split('|').includes(s.value));
      el.hidden=!(match && el.textContent.toLowerCase().includes(query));
      if(!el.hidden)n++;
    }
    one('#nothing').hidden=n!==0;
    one('output').textContent=n+' of '+list.length;
  }
  filters.addEventListener('input',filter);
  filters.addEventListener('change',filter);
  filter();
}
for (const pre of all('pre')) {
  if(!navigator.clipboard) continue;
  const b=document.createElement('button');
  b.textContent='Copy';
  b.onclick=async()=>{
    try {await navigator.clipboard.writeText(pre.querySelector('code').textContent);b.textContent='Copied'}
    catch {b.textContent='Select code to copy'}
    setTimeout(()=>b.textContent='Copy',2000);
  };
  pre.append(b);
}
function expire(){
  for(const a of all('a[data-expires]')){
    if(Date.now()>=Number(a.dataset.expires)*1000){
      a.removeAttribute('href');a.removeAttribute('data-expires');
      a.textContent='Catalog expired';a.setAttribute('aria-disabled','true');
    }
  }
}
expire();setInterval(expire,60000);
