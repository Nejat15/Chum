const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();const er=[];let n=0;
const p=await b.newPage({viewport:{width:1000,height:640}});p.on('pageerror',e=>er.push(e.message));p.on('requestfailed',r=>er.push(r.url().split('/').pop()));
const boot=async()=>{await p.goto('http://localhost:8000/')};
const cases=[['rag',1,30,95,'', 'hal','bream'],['raw',1,90,20,'under','voss','bream'],['burnt',2,90,20,'over','cor','squid'],['rag',3,30,95,'','cor','lid'],['raw',5,90,20,'under','cor','fillet'],['burnt',5,90,20,'over','voss','fillet'],['raw',6,90,20,'under','nine','five'],['rag',4,30,95,'','voss','teeth']];
for(const [l,N,a,h,side,who,item] of cases){await boot();await p.evaluate(([N,a,h,side,who,item])=>{const S=game.S;S.n=N;S.f.told=1;app.className='';game.paint();game.G_.cut=async()=>a;game.G_.heat=async()=>{game.G_.side=side;return h};game.cook({who,item,nm:'x',want:'lemon',hint:'h',good:'GOOD',bad:'BAD',clean:'CLEAN'}).then(()=>document.title='done')},[N,a,h,side,who,item]);
 let seen=[];for(let i=0;i<14;i++){await p.waitForTimeout(60);const r=await p.evaluate(()=>[document.getElementById('who').textContent,txt.textContent,opts.textContent]);if(/Something in it|One piece short|By midnight|wasn’t finished|Sent back/.test(r[0])){await p.waitForTimeout(400);await p.screenshot({path:`/tmp/c${n++}.png`})}seen.push(r[0]);if(await p.title()==='done')break;await p.keyboard.press('1')}
 console.log(l,N,seen.join(' > '),await p.evaluate(()=>JSON.stringify([game.S.stores,game.S.lost,game.S.comp,game.S.f.loose])))}
// five complaints, whole run, always serving anyway
for(const [mode,side] of [['serve','under'],['redo','over']]){await boot();await p.evaluate(()=>localStorage.clear());await boot();await p.evaluate(([mode,side])=>{let c=0;game.G_.cut=async()=>{c++;return mode==='redo'&&c%2===0?95:20};game.G_.heat=async()=>{game.G_.side=c%2===0&&mode==='redo'?'':side;return mode==='redo'&&c%2===0?95:20}},[mode,side]);
 let log=[];for(let i=0;i<500;i++){const r=await p.evaluate(()=>({w:who.textContent,t:txt.textContent,o:[...document.querySelectorAll('#opts button')].map(b=>[b.textContent,b.disabled]),sh:!sheet.hidden,s:{...game.S}}));if(r.sh){await p.click('#cl');continue}
  if(/undefined|NaN/.test(r.w+r.t))log.push('BAD '+r.t);if(/The new chef/.test(r.w)&&!log.some(x=>/new chef/.test(x))){await p.waitForTimeout(400);await p.screenshot({path:'/tmp/c8.png'});log.push('new chef at night '+r.s.n)}
  if(/Mr. Dole/.test(r.w)&&/omplaint|two\.|Three|Four|Five|liked/.test(r.t))log.push('n'+r.s.n+' '+r.t.slice(0,34)+' stores'+r.s.stores);if(/no plate for Pim/.test(r.t))log.push('no plate');
  if(r.o[0]?.[0]==='Back to the harbour'){log.push(r.t.slice(0,170));break}
  let k=r.o.findIndex(o=>!o[1]);const re=r.o.findIndex(o=>/start again/.test(o[0])&&!o[1]);if(mode==='redo'&&re>=0)k=re;await p.keyboard.press(String(k+1));await p.waitForTimeout(4)}
 console.log('==',mode,log.join('\n   '))}
console.log([...new Set(er)]);await b.close()})()
