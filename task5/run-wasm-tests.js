const fs=require('fs');
const wasm=new WebAssembly.Instance(new WebAssembly.Module(
  fs.readFileSync(process.argv[2] || 'c-wasm-test.wasm'))).exports;
function reason(args) {
  const ptr=wasm.reason_test(...args);
  if(!ptr) return '';
  const mem=new Uint8Array(wasm.memory.buffer);
  let end=ptr; while(mem[end]) ++end;
  return Buffer.from(mem.slice(ptr,end)).toString('utf8');
}
const cases=[
 ['zero',[0,0,0,0,0,60],5000],
 ['below first',[0,9,0,0,0,60],5900],
 ['first boundary',[0,10,0,0,0,60],6000],
 ['above first',[0,11,0,0,0,60],6150],
 ['below second',[0,19,0,0,0,60],7350],
 ['second boundary',[0,20,0,0,0,60],7500],
 ['above second',[0,21,0,0,0,60],7700],
 ['peak',[0,10,0,0,480,60],6200],
 ['cross 08:00',[0,10,0,0,450,60],6100],
 ['cross 18:00',[0,10,0,0,1050,60],6100],
 ['midnight',[0,10,0,0,1410,60],6000],
 ['rollover',[99998,3,0,1,0,60],5500],
 ['decreasing',[10,5,0,0,0,60],-1],
 ['meter range',[0,100000,0,0,0,60],-1],
 ['connection',[0,10,2,0,0,60],-1],
 ['ambiguous rollover',[0,10,0,1,0,60],-1],
 ['start range',[0,10,0,0,1440,60],-1],
 ['zero duration',[0,10,0,0,0,0],-1],
 ['long duration',[0,10,0,0,0,1441],-1]
];
let processed=0,rejected=0,failures=0,lines=[];
for(const [label,args,expected] of cases) {
 const actual=Number(wasm.calculate_test(...args)), why=reason(args);
 const pass=actual===expected && (expected===-1?!!why:!why);
 if(!pass) ++failures;
 if(why) ++rejected; else ++processed;
 lines.push(label+' | '+(pass?'PASS':'FAIL')+' | '+(why?'rejected: '+why:actual+' paise'));
}
for(let i=0;i<100000;i++){
 const args=[0,i%100,0,0,450,60];
 if(reason(args)){++rejected;++failures;} else ++processed;
}
lines.push('processed='+processed+' rejected='+rejected+' failures='+failures);
const baseCases=[
 [[100,110,0,0,0],6000],[[100,100,0,0,0],5000],
 [[0,10,0,0,0],6000],[[0,11,0,0,0],6150],
 [[0,20,0,0,0],7500],[[0,21,0,0,0],7700],
 [[10,5,0,0,0],-1],[[99998,3,0,0,1],5500],
 [[0,100000,0,0,0],-1],[[0,1,3,0,0],-1],
 [[0,10,1,1,0],7400],[[0,10,0,0,1],-1]
];
let baseLines=baseCases.map(([args,expected])=>{
 const actual=Number(wasm.base_test(...args));
 if(actual!==expected) ++failures;
 return args.join(' ')+' | expected '+expected+' | actual '+actual+' | '+(actual===expected?'PASS':'FAIL');
});
fs.writeFileSync('task5/interval-output.txt',lines.join('\n')+'\n');
fs.writeFileSync('task4/wasm-tests.txt',baseLines.join('\n')+'\n');
if(failures) process.exitCode=1;
console.log(lines.join('\n')); console.log(baseLines.join('\n'));
