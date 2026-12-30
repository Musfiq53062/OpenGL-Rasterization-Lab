import {dda,midpoint} from './raster.mjs';
const el=id=>document.getElementById(id),canvas=el('plot'),ctx=canvas.getContext('2d'),S=10;
let a=[6,10],b=[55,41],chooseStart=true,timer=null,allD=[],allM=[];
const ids=['x1','y1','x2','y2'];
function stop(){if(timer!==null){clearInterval(timer);timer=null;}}
function fillInputs(){[...a,...b].forEach((v,i)=>{el(ids[i]).value=v;});}
function pixel(p,c){ctx.fillStyle=c;ctx.fillRect(p[0]*S+1,(63-p[1])*S+1,8,8);}
function grid(){ctx.fillStyle='#111e30';ctx.fillRect(0,0,640,640);ctx.strokeStyle='#25364a';ctx.lineWidth=1;ctx.beginPath();for(let i=0;i<=64;i++){ctx.moveTo(i*S+.5,0);ctx.lineTo(i*S+.5,640);ctx.moveTo(0,i*S+.5);ctx.lineTo(640,i*S+.5);}ctx.stroke();}
function house(){ctx.fillStyle='#4f91c2';ctx.fillRect(0,0,640,640);const rect=(x,y,w,h,c)=>{ctx.fillStyle=c;ctx.fillRect(x*10,(64-y-h)*10,w*10,h*10);};const poly=(pts,c)=>{ctx.fillStyle=c;ctx.beginPath();pts.forEach(([x,y],i)=>i?ctx.lineTo(x*10,(64-y)*10):ctx.moveTo(x*10,(64-y)*10));ctx.closePath();ctx.fill();};rect(0,0,64,15,'#52a363');rect(19,14,29,23,'#dbb27a');rect(10,14,9,23,'#b58559');poly([[19,37],[48,37],[42,51],[15,51]],'#b5303b');poly([[10,37],[19,37],[15,51]],'#8f2130');rect(29,14,7,15,'#33434e');rect(22,26,5,7,'#386687');rect(40,26,5,7,'#386687');rect(24,26,1,7,'#e3e0b8');rect(42,26,1,7,'#e3e0b8');}
function draw(){
 const mode=el('mode').value,count=Number(el('step').value);el('mode-label').textContent=mode.toUpperCase();el('step-value').value=count+' / '+allD.length;
 el('step').disabled=mode==='house';el('play').disabled=mode==='house';
 if(mode==='house'){house();return;}
 grid();const d=allD.slice(0,count),m=allM.slice(0,count),key=p=>p.join(',');
 if(mode!=='midpoint')d.forEach(p=>pixel(p,'#48d8ca'));if(mode!=='dda')m.forEach(p=>pixel(p,'#ffb25e'));
 if(mode==='compare'){const set=new Set(m.map(key));d.filter(p=>set.has(key(p))).forEach(p=>pixel(p,'#e8eef7'));}
 pixel(a,'#ff6586');if(count===allD.length)pixel(b,'#ff6586');
}
function update(){stop();allD=dda(a,b);allM=midpoint(a,b);const set=new Set(allM.map(p=>p.join(',')));el('dda-count').textContent=allD.length;el('mid-count').textContent=allM.length;el('shared-count').textContent=allD.filter(p=>set.has(p.join(','))).length;el('step').max=allD.length;el('step').value=allD.length;el('status').textContent='Line from ('+a.join(', ')+') to ('+b.join(', ')+').';draw();}
el('coordinates').addEventListener('submit',e=>{e.preventDefault();const values=ids.map(i=>Number(el(i).value));if(values.some(x=>!Number.isInteger(x)||x<0||x>63)){el('status').textContent='Use integer coordinates from 0 to 63.';return;}a=values.slice(0,2);b=values.slice(2);chooseStart=true;update();});
el('mode').addEventListener('change',()=>{stop();draw();});
el('step').addEventListener('input',()=>{stop();draw();});
el('reset').addEventListener('click',()=>{a=[6,10];b=[55,41];chooseStart=true;el('mode').value='compare';fillInputs();update();});
const presets={vertical:[[31,7],[31,57]],negative:[[7,54],[54,11]],steep:[[20,5],[37,59]],point:[[32,32],[32,32]]};
document.querySelectorAll('[data-preset]').forEach(button=>button.addEventListener('click',()=>{[a,b]=presets[button.dataset.preset].map(p=>[...p]);if(el('mode').value==='house')el('mode').value='compare';chooseStart=true;fillInputs();update();}));
canvas.addEventListener('click',e=>{if(el('mode').value==='house')return;const r=canvas.getBoundingClientRect();const x=Math.floor((e.clientX-r.left)*64/r.width),y=63-Math.floor((e.clientY-r.top)*64/r.height);if(x<0||x>63||y<0||y>63)return;if(chooseStart)a=[x,y];else b=[x,y];chooseStart=!chooseStart;fillInputs();update();el('hint').textContent=chooseStart?'Select a new start point.':'Select an end point.';});
el('play').addEventListener('click',()=>{stop();if(matchMedia('(prefers-reduced-motion: reduce)').matches){el('step').value=allD.length;draw();return;}el('step').value=1;draw();timer=setInterval(()=>{const next=Math.min(Number(el('step').value)+1,allD.length);el('step').value=next;draw();if(next===allD.length)stop();},65);});
update();
