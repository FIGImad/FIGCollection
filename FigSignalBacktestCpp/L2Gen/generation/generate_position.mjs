import fs from 'node:fs';
import path from 'node:path';
const [source, keyfile, dest] = process.argv.slice(2);
const read = file => fs.readFileSync(path.join(source,file),'utf8').replaceAll('\r','').replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*/g,'');
const keys = JSON.parse(fs.readFileSync(keyfile,'utf8'));
const fields = read('Study_L2.TriggerContext.cs');
const study = read('Study_L2.cs');
const props = [...study.split('public Study_L2Params()')[0].matchAll(/public (decimal|int) (\w+) = 0M?;/g)].map(m=>m[2]);
const selectors = read('Study_L2.TriggerSelection.cs');
const captured = [...new Set([...selectors.matchAll(/\bcParam\.(\w+)/g)].map(m=>m[1]))];
const header = fs.readFileSync(path.join(dest,'static_rules.hpp'),'utf8');
const frameKeys = [...header.split('struct RuleBar')[1].split('struct RuleFrame')[0].matchAll(/double (\w+__\w+)\{\};/g)].map(m=>m[1]);
const key = k => { if(!Object.hasOwn(keys,k))throw Error(k);return JSON.stringify(keys[k]); };
const normalized = fields.replace(/Convert\.ToInt32\(/g,"(int?)").replace(/\((int|decimal)\??\)\(/g,"($1?)").replace(/\]\) \?\?/g,"] ??");
const loads = [...normalized.matchAll(/context\.(\w+) = \((decimal|int)\?\)([cp])Study\[keys\.(\w+)\] \?\? [^;]+;/g)].map(([,name,type,bar,k])=>'    ctx.'+name+' = static_cast<'+(type==='int'?'int':'double')+'>('+bar+'.get('+key(k)+'));');
for(const [,name,k] of normalized.matchAll(/context\.(\w+) = \(decimal\?\)cStudy\["([^"]+)"\]/g)) loads.push("    ctx."+name+" = c.get("+JSON.stringify(k)+");");
for(const [,name] of fields.matchAll(/public (?:decimal|int) (\w+) \{ get;/g)) {
    if(!loads.some(l=>l.startsWith('    ctx.'+name+' =')) && !['cHigh','cClose','cLow'].includes(name)) throw Error('Missing context input '+name);
}
let reset=study.slice(study.indexOf('cParam.trigger_H = cParam.trigger_H == 0'),study.indexOf('if (cParam.trigger_DL1 == 0 && cParam.Side == 0)'));
reset=reset.replace(/\b([cp])Param\.(\w+)/g,(_,bar,field)=>bar==='c'?'s.'+field:'prev.'+field).replace(/(\d)M\b/g,'$1');
let names=[...fields.matchAll(/public (?:decimal|int) (\w+) \{ get;/g)].map(m=>m[1]);
reset=reset.replace(/\b\w+\b/g,(token,offset)=>names.includes(token)&&reset[offset-1]!=='.'?'ctx.'+token:token);
const publish=[...study.matchAll(/cStudy\[keys\.(Output__\w+)\] = cParam\.(\w+);/g)].map(([,k,f])=>'    bar.set('+key(k)+',state.'+f+');');
const lines=[
'#pragma once','#include "static_rules.hpp"','namespace fig::l2 {',
'struct PositionState {',...props.map(n=>'    double '+n+'{};'),'};',
'template<class Bar> Context position_inputs(const Bar& c,const Bar& p) { Context ctx{};',
'    ctx.cHigh=c.high; ctx.cLow=c.low; ctx.cClose=c.close;',...loads,'    return ctx;','}',
'template<class Bar> RuleBar predicate_inputs(const Bar& c) { RuleBar out{}; out.Low=c.low; out.High=c.high; out.Close=c.close; out.Open=c.open;',
...frameKeys.map(k=>'    out.'+k+'=c.get('+key(k)+');'),'    return out;','}',
'inline void reset_switches(PositionState& s,const PositionState& prev, Context& ctx, int signal) {',
'    s.C2_MAC_SupRes_Local=ctx.C2_MAC_SupRes;',reset,...captured.map(n=>'    ctx.cParam.'+n+'=s.'+n+';'),'}',
'template<class Bar> void publish_state(Bar& bar,const PositionState& state,const Context& ctx) {',...publish,
'    bar.set("L2_ADXBIAS",bar.adx_bias); bar.set("L2_STRENGTH",ctx.pdiVal>ctx.ndiVal?1:-1);',
'    bar.set("L2_LOWERMAS",std::min({ctx.MAL1,ctx.MAC1,ctx.MAC2,ctx.MAC3,ctx.MAC4,ctx.MAC5,bar.get("MAC6"),bar.get("MAC7"),ctx.MAC8}));',
'    bool active=false; for(const char* key : {"C6_SEMTrend","C7_SEMTrend","C8_SEMTrend","C9_SEMTrend","C10_SEMTrend","C11_SEMTrend","C12_SEMTrend","C13_SEMTrend"}) active |= bar.get(key)>=1;',
'    bar.set("L2_ACTIVESEMTREND",active?1:0);','}','}'];
fs.writeFileSync(path.join(dest,'position_inputs.hpp'), lines.join('\n'));
