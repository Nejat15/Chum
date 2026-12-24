const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();const er=[];const c=await b.newContext({viewport:{width:1000,height:640},hasTouch:true});const p=await c.newPage();p.on('pageerror',e=>er.push(e.message));p.on('requestfailed',r=>er.push(r.url().split('/').pop()));
let n=0;const sh=async()=>{await p.waitForTimeout(450);await p.screenshot({path:`/tmp/v${String(n++).padStart(2,'0')}.png`})};const T=()=>p.evaluate(()=>who.textContent+': '+txt.textContent.slice(0,90)+' ['+[...document.querySelectorAll('#opts button')].map(b=>b.textContent.slice(0,22)).join(' / ')+']');
const boot=async(f)=>{await p.goto('http://localhost:8000/');await p.evaluate(()=>{app.className='';window.D=0});await p.evaluate(f)};
const until=async(re,max=14)=>{for(let i=0;i<max;i++){const t=await T();if(re.test(t))return t;await p.keyboard.press('1');await p.waitForTimeout(80)}return 'NOT FOUND '+re+await T()};
// hub + aurel
await boot(()=>{game.S.n=1;game.paint();game.hour().then(()=>D=1)});await sh();await p.keyboard.press('1');await p.waitForTimeout(80);await p.keyboard.press('1');await sh();
// radio, by the slider
await boot(()=>{game.S.n=1;game.paint();game.HOURS[1].go[2].f().then(()=>D=1)});await p.keyboard.press('1');await p.waitForTimeout(200);const R=[];for(const v of [19,47,80]){await p.evaluate(v=>{tune.value=v;tune.dispatchEvent(new Event('input'))},v);R.push(await p.evaluate(()=>txt.textContent.slice(0,40)))}await sh();console.log('radio',R);await p.click('#opts button');await p.waitForTimeout(200);console.log(await T());
// cards
await boot(()=>{game.S.n=1;game.paint();game.HOURS[1].go[1].f().then(()=>D=1)});await until(/Higher or lower.*Deal/);await p.keyboard.press('1');for(let i=0;i<5;i++){await p.waitForTimeout(120);if(i===3)await sh();await p.keyboard.press('1')}await sh();console.log('cards',await T());
// knocking, answered right, then wrong first
await boot(()=>{game.S.n=2;game.paint();game.HOURS[2].go[0].f().then(()=>D=1)});await p.keyboard.press('1');for(const c of [2,3,5]){await p.waitForFunction(()=>/Answer her/.test(txt.textContent));for(let i=0;i<c;i++){await p.keyboard.press('Space');await p.waitForTimeout(220)}await p.waitForFunction(()=>!/Answer her/.test(txt.textContent),{timeout:5000})}await p.waitForTimeout(500);console.log('knock',await T());await sh();
// Lise in the wall
await boot(()=>{game.S.n=4;game.paint();game.HOURS[4].go[0].f().then(()=>D=1)});await p.keyboard.press('1');await p.waitForTimeout(300);await p.keyboard.down('Space');await p.waitForTimeout(4200);await sh();await p.waitForFunction(()=>who.textContent==='Lise',{timeout:9000});await p.keyboard.up('Space');await sh();console.log('wall',await T());
// doctor removes a change
await boot(()=>{game.S.n=4;game.S.muts=['hands'];game.paint();game.HOURS[4].go[1].f().then(()=>D=1)});await until(/taken off/);await sh();await p.keyboard.press('1');await p.waitForTimeout(80);await p.keyboard.press('1');await sh();console.log('doctor',await p.evaluate(()=>game.S.muts.length));
await boot(()=>{game.S.n=4;game.paint();game.HOURS[4].go[2].f().then(()=>D=1)});await sh();await p.keyboard.press('1');await sh();
await boot(()=>{game.S.n=5;game.paint();game.HOURS[5].go[0].f().then(()=>D=1)});await sh();await boot(()=>{game.S.n=5;game.paint();game.HOURS[5].go[1].f().then(()=>D=1)});await p.keyboard.press('1');await sh();
for(const k of ['1','2','3']){await boot(()=>{game.S.n=5;game.S.comp=3;game.paint();game.HOURS[5].go[2].f().then(()=>D=1)});await p.keyboard.press('1');await p.waitForTimeout(80);if(k==='1')await sh();await p.keyboard.press(k);await p.waitForTimeout(120);const t=await T();for(let i=0;i<4;i++){await p.keyboard.press('1');await p.waitForTimeout(60)}console.log('captain',k,t.slice(0,90),await p.evaluate(()=>[game.S.comp,game.S.trust,game.S.f.blamed,D]))}
await boot(()=>{game.S.n=6;game.paint();game.HOURS[6].go[0].f().then(()=>D=1)});await p.keyboard.press('1');await sh();await p.keyboard.press('3');await p.waitForTimeout(80);console.log(await T());
await boot(()=>{game.S.n=6;game.S.muts=['hands','heat'];game.paint();game.HOURS[6].go[1].f().then(()=>D=1)});await sh();await boot(()=>{game.S.n=6;game.paint();game.HOURS[6].go[2].f().then(()=>D=1)});await p.keyboard.press('1');await sh();
console.log([...new Set(er)]);await b.close()})()
