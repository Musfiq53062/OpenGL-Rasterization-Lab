import test from 'node:test';
import assert from 'node:assert/strict';
import {spawnSync} from 'node:child_process';
import {dda,midpoint} from '../raster.mjs';
test('all pairs in a signed 7x7 grid match native C++ output exactly',()=>{
 const inputs=[];for(let x=-3;x<=3;x++)for(let y=-3;y<=3;y++)for(let u=-3;u<=3;u++)for(let v=-3;v<=3;v++)inputs.push([x,y,u,v]);
 inputs.push([-10000,-9999,10000,9999],[0,0,0,0],[0,2,0,-2]);
 const r=spawnSync(process.env.RASTER_DUMP||'build/dump_pixels',{input:inputs.map(v=>v.join(' ')).join('\n')+'\n',encoding:'utf8',maxBuffer:20*1024*1024});
 assert.equal(r.status,0,r.stderr);const rows=r.stdout.trim().split('\n');assert.equal(rows.length,inputs.length);
 for(let i=0;i<inputs.length;i++){const [x,y,u,v]=inputs[i];assert.deepEqual([dda([x,y],[u,v]),midpoint([x,y],[u,v])],JSON.parse(rows[i]),inputs[i].join(','));}
 assert.equal(inputs.length,2404);
});
test('bounds and malformed coordinates rejected',()=>{for(const fn of [dda,midpoint])for(const p of [[10001,0],[.5,0],[NaN,0],['2',0],[],null])assert.throws(()=>fn(p,[0,0]),RangeError);});
