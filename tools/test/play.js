const {chromium}=require('playwright');
const POL={
 boat:{taste:0,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him everything/,/lock your door/,/overboard/,/coming with you/],end:/./},
 shore:{taste:4,feed:'catch',re:[/Sit down/,/cold water/,/learn the sixth/,/House secret/i,/Leave it on/],end:/Cook the seventh/},
 self:{taste:4,feed:'catch',re:[/Pans first/,/tea towel/,/Go to bed/,/Plates break/],end:/You are the seventh/},
 empty:{taste:3,feed:'clean',re:[/Pans first/,/tea towel/,/Eat nothing/,/Count people/,/Stay out/,/lock your door/],end:/every flame/},
 emptyEsc:{taste:1,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him/,/lock your door/,/Just go/,/Take the ring/,/ring in his/],end:/every flame/}};
(async()=>{const b=await chromium.launch();
for(const [name,po] of Object.entries(POL)){
 const p=await b.newPage({viewport:{width:900,height:640}});const er=[];p.on('pageerror',e=>er.push(e.message));
 await p.goto('http://localhost:8000/');
 await p.evaluate(()=>{const g=window.game;g.G_.cut=async()=>85;g.G_.clean=async()=>window.Z??95;g.G_.work=async()=>window.Y??95;g.G_.heat=async()=>90});
 let log=[],taste=0,st=0,last='';
 for(let i=0;i<500;i++){
  const r=await p.evaluate(()=>({w:who.textContent,t:txt.textContent,o:[...document.querySelectorAll('#opts button')].map(b=>[b.textContent,b.disabled]),sheet:!sheet.hidden,s:{...game.S}}));
  if(r.sheet){await p.click('#cl');continue}
  if(r.o[0]?.[0]==='Back to the harbour'){log.push(r.t);log.push(JSON.stringify(r.s));await p.click('#opts button');const e=await p.evaluate(()=>who.textContent+' '+txt.textContent);log.push(e.slice(-90));break}
  let k=r.o.findIndex(o=>!o[1]);
  const f=x=>r.o.findIndex(o=>!o[1]&&x.test(o[0]));
  if(r.o.some(o=>o[0]==='Taste it'))k=taste++<po.taste?0:1;
  else if(r.w==='What will you cook?'){k=f(/catch/);if(k<0)k=f(/Clean|grey/);if(k<0)k=f(/Bread/)}
  else if(r.w==='Staff meal'&&r.o.length>1)k=po.feed==='clean'?(f(/Clean|grey/)<0?1:f(/Clean|grey/)):1;
  else if(r.w==='The seventh course'){k=f(po.end);if(k<0){log.push('END BLOCKED '+JSON.stringify(r.o));k=0}}
  else{for(const x of po.re){const q=f(x);if(q>=0){k=q;break}}}
  if(/undefined|NaN|null/.test(r.w+r.t+r.o))log.push('BAD '+r.w+r.t);
  await p.click(`#opts button[data-i="${k}"]`);
 }
 console.log('==',name,er,log.join('\n'));await p.close()}
await b.close()})()
