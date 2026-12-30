const limit=10000;
const check=p=>{if(!Array.isArray(p)||p.length!==2||p.some(n=>!Number.isSafeInteger(n)||Math.abs(n)>limit))throw new RangeError('Coordinates must be integers in [-10000, 10000]');};
const nearest=(n,d)=>Math.sign(n)*Math.floor(Math.abs(n)/d+0.5);
export function dda(a,b){
 check(a); check(b);const dx=b[0]-a[0],dy=b[1]-a[1],steps=Math.max(Math.abs(dx),Math.abs(dy));
 if(!steps)return [[...a]];
 return Array.from({length:steps+1},(_,i)=>[nearest(a[0]*steps+i*dx,steps)||0,nearest(a[1]*steps+i*dy,steps)||0]);
}
export function midpoint(a,b){
 check(a);check(b);
 const reverse=a[0]>b[0]||(a[0]===b[0]&&a[1]>b[1]);let [x,y]=reverse?b:a;const [tx,ty]=reverse?a:b;
 const dx=Math.abs(tx-x),dy=-Math.abs(ty-y),sx=x<tx?1:-1,sy=y<ty?1:-1;let error=dx+dy;const out=[];
 for(;;){out.push([x,y]);if(x===tx&&y===ty)break;const twice=2*error;if(twice>=dy){error+=dy;x+=sx;}if(twice<=dx){error+=dx;y+=sy;}}
 return reverse?out.reverse():out;
}
