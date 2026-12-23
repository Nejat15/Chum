const {chromium}=require('playwright');
const POL={del:{taste:4,feed:'catch',re:[/Pans first/,/tea towel/,/Go to bed/,/Plates break/,/local variety/,/Stay out/,/Leave it on/],end:/Cook the seventh/},esc2:{taste:3,feed:'clean',re:[/Sit down/,/cold water/,/Eat nothing/,/Count people/,/Tell him/,/lock your door/,/Just go/],end:/every flame/}};
(async()=>{const b=await chromium.launch();
for(const [name,po] of Object.entries(POL)){
 const p=await b.newPage({viewport:{width:900,height:640}});const er=[];p.on('pageerror',e=>er.push(e.message));
 await p.goto('http://localhost:8000/');
 await p.evaluate(()=>{const g=window.game;g.G_.cut=async()=>85;g.G_.clean=async()=>window.Z??95;g.G_.work=async()=>window.Y??95;g.G_.heat=async()=>90});
 let log=[],taste=0,st=0,last='';
 for(let i=0;i<500;i++){
  const r=await p.evaluate(()=>({w:who.textContent,t:txt.textContent,o:[...document.querySelectorAll('#opts button')].map(b=>[b.textContent,b.disabled]),sheet:!sheet.hidden,s:{...game.S}}));
  if(r.sheet){await p.screenshot({path:'/tmp/end_menu.png'});await p.click('#cl');continue}
  if(r.o[0]?.[0]==='Back to the harbour'){await p.waitForTimeout(100);await p.screenshot({path:`/tmp/end_${name}.png`});log.push(r.t);log.push(JSON.stringify(r.s));await p.click('#opts button');const e=await p.evaluate(()=>who.textContent+' '+txt.textContent);log.push(e.slice(-90));break}
  let k=r.o.findIndex(o=>!o[1]);
  const f=x=>r.o.findIndex(o=>!o[1]&&x.test(o[0]));
  if(r.o.some(o=>o[0]==='Taste it'))k=taste++<po.taste?0:1;
  else if(r.w==='What will you cook?'){k=f(/catch/);if(k<0)k=f(/Clean|grey/);if(k<0)k=f(/Bread/)}
  else if(r.w==='Staff meal'&&r.o.length>1)k=po.feed==='clean'?(f(/Clean|grey/)<0?1:f(/Clean|grey/)):1;
  else if(r.w==='The seventh course'){if(name=='del')await p.screenshot({path:'/tmp/end_7.png'});k=f(po.end);if(k<0){log.push('END BLOCKED '+JSON.stringify(r.o));k=0}}
  else{for(const x of po.re){const q=f(x);if(q>=0){k=q;break}}}
  if(/undefined|NaN|null/.test(r.w+r.t+r.o))log.push('BAD '+r.w+r.t);
  await p.click(`#opts button[data-i="${k}"]`);
 }
 console.log('==',name,er,log.join('\n'));await p.close()}
await b.close()})()
