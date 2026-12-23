// after good cuts, on several dishes, at every place the blade crosses the hand
const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();const er=[];
for(const [lo,hi] of [[62,70],[72,80],[84,95],[100,114]]){const p=await b.newPage({viewport:{width:900,height:600}});p.on('pageerror',e=>er.push(e.message));
await p.goto('http://localhost:8000/');
const at=(lo,hi)=>p.evaluate(([lo,hi])=>new Promise(r=>{const f=()=>{const x=+/\(([-\d.]+)/.exec(kn.getAttribute('transform')||'(999')[1]+228;if(x>lo&&x<hi){dispatchEvent(new KeyboardEvent('keydown',{code:'Space'}));r()}else requestAnimationFrame(f)};f()}),[lo,hi]);
const start=k=>p.evaluate(k=>{app.className='';game.S.n=1;game.paint();window.Q=null;game.G_.cut(k).then(q=>window.Q=q)},k);
await start('bream');await p.keyboard.press('Space');const early=await p.evaluate(()=>txt.textContent);for(const m of [170,235,300])await at(m-4,m+4);await p.waitForTimeout(800);const q=await p.evaluate(()=>window.Q);
await start('bream');await at(166,174);await p.waitForTimeout(200);await at(lo,hi);const t1=await p.evaluate(()=>txt.textContent);await p.waitForTimeout(700);await at(lo,hi);await p.waitForTimeout(500);
console.log(lo,'good dish',Math.round(q),'| early press:',early.slice(0,20),'|',t1.slice(0,30),'|',await p.evaluate(()=>who.textContent),await p.evaluate(()=>game.S.f.finger));await p.close()}
console.log(er);await b.close()})()
