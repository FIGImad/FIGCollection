import fs from 'node:fs';
import path from 'node:path';
const dir=process.argv[2];
const graph=JSON.parse(fs.readFileSync(path.join(dir,'graph.json')));
function emit(s,cycle=false) {
    const key=k=>cycle&&k.includes('C1') ? k.split('C1').map(x=>JSON.stringify(x)).join('+label+') : JSON.stringify(k);
    const list=xs=>'{'+xs.map(key).join(',')+'}';
    let input=s.inputs, output=s.outputs.map((k,i)=>k||'');
    if(s.type==="StudyTrend3SEM") output=output.map(k=>s.writes.includes(k)?k:"");
    if(s.type==="StudyBaseSignal") input=[s.fields.maKey,s.fields.matKey];
    if(cycle || ['StudyExtended','StudyCycleDir','StudyCrossSEMMA'].includes(s.type)) output=s.writes;
    if(s.type==='StudyLowerUpper') {
        const first=s.reads[0].slice(3),last=s.reads.at(-1).slice(3);
        return '    { auto inputs=cycle_range('+first+','+last+',min_period,lookback,inc); add<StudyLowerUpper>(inputs,'+list(output)+',inputs); }';
    }
    if(s.type==='StudyL2ADX') output=['','ADXFast_PDI','ADXFast_NDI'];
    if(s.type==='StudyBaseSignal') input=[s.fields.maKey,s.fields.matKey];
    if(s.type==='Study_L2') return '    require('+list(s.reads)+');';
    const t=s.type, extra=t==='StudyExtended'?', '+(cycle?'period':s.fields.period)+', d1,d2':'';
    return '    add<'+t+'>('+list(input)+','+list(output)+','+list(s.type==='StudyBaseSignal'?[...s.reads,...s.writes]:s.reads)+extra+');';
}
let lines=['for (int64_t period=min_period;period<=max_period;period+=inc) {','    std::string label="C"+std::to_string(period/inc);',...graph.slice(0,4).map(s=>emit(s,true)),'}'];
lines.push(...graph.slice(21*4).map(s=>emit(s)));
fs.writeFileSync(path.join(dir,'layout.inc'),lines.join('\n'));

