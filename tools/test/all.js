const {chromium}=require('playwright');
const POL={boat:{taste:0,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him everything/,/lock your door/,/overboard/,/coming with you/],end:/./},
 shore:{taste:4,feed:'catch',re:[/Sit down/,/cold water/,/learn the sixth/,/House secret/i,/Leave it on/],end:/Cook the seventh/},
 self:{taste:4,feed:'catch',re:[/Pans first/,/tea towel/,/Go to bed/,/Plates break/],end:/You are the seventh/},
 empty:{taste:3,feed:'clean',re:[/Pans first/,/tea towel/,/Eat nothing/,/Count people/,/Stay out/,/lock your door/],end:/every flame/},
 emptyEsc:{taste:1,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him/,/lock your door/,/Just go/,/Take the ring/,/ring in his/],end:/every flame/},del:{taste:4,feed:'catch',re:[/Pans first/,/tea towel/,/Go to bed/,/Plates break/,/local variety/,/Stay out/,/Leave it on/],end:/Cook the seventh/},esc2:{taste:3,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him/,/lock your door/,/Just go/],end:/every flame/},eat:{taste:4,feed:'catch',re:[/Sit down/,/cold water/,/learn the sixth/,/in my pocket/,/snack/,/I was hungry/,/Leave it on/],end:/You are the seventh/},starve:{taste:4,feed:'catch',re:[/Sit down/,/cold water/,/learn the sixth/,/in my pocket/,/Go hungry/,/Leave it on/],end:/Cook the seventh/},boat3:{taste:0,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him everything/,/lock your door/,/overboard/,/coming with you/],end:/./}};
(async()=>{const b=await chromium.launch();const seen={},fails=new Set();let steps=0;
const names=Object.keys(POL),runs=[...names.map(n=>[n,'first']),...names.map(n=>[n,'rand']),...names.map(n=>[n,'rand'])];
for(const [name,mode] of runs){const po=POL[name];const p=await b.newPage({viewport:{width:900,height:640}});
 p.on('pageerror',e=>fails.add('ERR '+e.message));p.on('requestfailed',r=>fails.add('MISSING '+r.url().split('/').pop()));
 await p.goto('http://localhost:8000/');
 await p.evaluate(({name,mode})=>{const g=game.G_;g.cut=async()=>85;g.clean=async()=>95;g.work=async()=>95;g.heat=async()=>90;const y=(v)=>async()=>v;
  g.lean=async(k,l,lines)=>{(window.LINES||=[]).push(...lines);return mode==='first'||Math.random()<.6};g.knock=async()=>Math.random()<.6;g.radio=async l=>{(window.LINES||=[]).push(...l.map(x=>x[1]));return 3};g.lift=async()=>{};g.cards=async()=>Math.random()<.5},{name,mode});
 let taste=0,end='',words=0,last='';const path=[];
 for(let i=0;i<900;i++){const r=await p.evaluate(()=>({w:who.textContent,t:txt.textContent,o:[...document.querySelectorAll('#opts button')].map(b=>[b.textContent,b.disabled]),sheet:!sheet.hidden,s:{n:game.S.n,f:game.S.fate,tr:game.S.trust,k:game.S.knows,fed:game.S.fed,m:game.S.muts.length}}));
  if(r.sheet){await p.click('#cl');continue}
  if(r.t!==last){words+=r.t.split(/\s+/).length;last=r.t;steps++}
  if(r.o[0]?.[0]==='Back to the harbour'){end=r.w+' '+JSON.stringify(r.s)+' '+r.t.slice(0,0);await p.click('#opts button');break}
  if(/undefined|NaN|null|\[object|=>/.test(r.w+r.t+r.o))fails.add('BAD '+r.w+': '+r.t.slice(0,80)+r.o);
  let k=r.o.findIndex(o=>!o[1]);const f=x=>r.o.findIndex(o=>!o[1]&&x.test(o[0]));
  if(r.o.some(o=>o[0]==='Taste it'))k=taste++<po.taste?0:1;
  else if(r.w==='What will you cook?'){k=f(/catch/);if(k<0)k=f(/Clean|grey/);if(k<0)k=f(/Bread/)}
  else if(r.w==='Staff meal'&&r.o.length>1)k=po.feed==='clean'?(f(/Clean|grey/)<0?1:f(/Clean|grey/)):1;
  else if(r.w==='The seventh course'){k=f(po.end);if(k<0)k=0}
  else{let hit=false;for(const x of po.re){const q=f(x);if(q>=0){k=q;hit=true;break}}if(!hit&&mode==='rand'){const e=r.o.map((o,j)=>[o,j]).filter(o=>!o[0][1]);k=e[Math.floor(Math.random()*e.length)][1]}}
  if(r.o.length>1){const key=r.w+' > '+r.o[k][0];seen[key]=(seen[key]||0)+1;if(/An hour off|Still time|captain’s ball/.test(r.w))path.push(r.o[k][0].slice(0,18))}
  await p.click(`#opts button[data-i="${k}"]`)}
 console.log(name,mode,end,words+' words');await p.close()}
console.log([...fails]);require('fs').writeFileSync('seen.json',JSON.stringify(seen,null,1));
await b.close()})()
