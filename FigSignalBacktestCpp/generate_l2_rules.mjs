// Build the static L2Gen trigger decision trees from the same rule source as the managed collection.
import { readFileSync, writeFileSync, mkdirSync } from 'node:fs';
import { resolve, dirname } from 'node:path';
const [root, destination] = process.argv.slice(2);
const read = name => readFileSync(resolve(root, name), 'utf8').replace(/\/\*[\s\S]*?\*\//g,'').replace(/\/\/[^\n]*/g,'');
const source = read('Study_L2.TriggerSelection.cs');
const definitions = read('Study_L2.TriggerContext.cs');
const fields = [...definitions.matchAll(/public (decimal|int) (\w+) \{ get; internal set; \}/g)];
const state = [...new Set([...source.matchAll(/\bcParam\.(\w+)/g)].map(m=>m[1]))];
function body(signature, input = source) {
    const start = input.indexOf(signature);
    if (start < 0) throw Error('Missing L2Gen method ' + signature);
    let first=input.indexOf('{',start), depth=1, i=first+1;
    while(i<input.length && depth) {
        if(input[i]==='{') depth++;
        if(input[i]==='}') depth--;
        i++;
    }
    if(depth) throw Error('Incomplete L2Gen method');
    return input.slice(first+1,i-1);
}
function expressions(code) {
    return code.replace(/\bvar (\w+) = context\.(\w+);/g,'const auto& $1 = context.$2;')
        .replace(/\b(\d+(?:\.\d+)?)M\b/g,'$1')
        .replace(/\b(?:Math|decimal)\.Min\(/g,'minimum(').replace(/\b(?:Math|decimal)\.Max\(/g,'maximum(');
}
let basic=expressions(body('public override List<L2BasicTrigger> GetBasicTriggerValue'))
    .replace('List<L2BasicTrigger>? matches = getAll ? new List<L2BasicTrigger>() : null;', 'std::vector<double> matches;')
    .replace(/return \[CreateBasicTrigger\(context, ([\d.]+)\)\];/g,'return {$1};')
    .replace(/matches!\.Add\(CreateBasicTrigger\(context, ([\d.]+)\)\);/g,'matches.push_back($1);')
    .replace('return matches is { Count: > 0 } ? matches : [CreateBasicTrigger(context, 9.15)];','if(matches.empty()) matches.push_back(9.15);\n        return matches;');
let trigger=expressions(body('public override L2Trigger GetTriggerValue'))
    .replace(/CreateTrigger\(context,\s*([-\d.]+),\s*([-\d.]+),\s*basicTrigger([^()]*)\)/g,(_,value,side,options)=>{
        let start='nullptr',stop='nullptr',zero=true;
        for(const token of options.split(',').map(s=>s.trim()).filter(Boolean)) {
            if(/^StartRule_\w+$/.test(token)) start=token;
            else if(/^additionalStopCondition:\s*StopRule_\w+$/.test(token)) stop=token.split(':')[1].trim();
            else if(token==='requireZeroSideCounter: false') zero=false;
            else throw Error('Unknown trigger option: '+token);
        }
        return 'Trigger{'+[value,side,start,stop,zero].join(', ')+'}';
    });
if(!/return triggers\[0\];/.test(body('public override L2Trigger? SelectTrigger'))) throw Error('Review changed L2 candidate priority');
const predicates = [];
const startStopKeys = new Set();
for (const file of ['StartRules','StopRules']) {
    const rules = read('Study_L2.'+file+'.cs');
    for (const [,name] of rules.matchAll(/private bool ((?:Start|Stop)Rule_\w+)\(/g)) {
        let code = body('private bool '+name+'(', rules);
        const prelude = /var cParam = candidateParameters \?\? \(Study_L2Params\?\)paramHist\.Items\[0\];\s*var pParam = \(Study_L2Params\?\)paramHist\.Items\[1\];\s*BarStudy\? cStudy = studies\.Items\[0\];\s*BarStudy\? pStudy = studies\.Items\[1\];\s*if \(cParam == null \|\| pParam == null \|\| cStudy == null \|\| pStudy == null\)\s*\{\s*return false;\s*\}/;
        if(!prelude.test(code)) throw Error('Review changed preconditions in '+name);
        code = expressions(code.replace(prelude,'if (!frame.has_previous) return false;'))
            .replace(/\((?:int|decimal)\?\)([cp])Study\[FieldKeys\.(\w+)\] \?\? 0(?:\.0)?/g,(_,bar,key)=>{
                startStopKeys.add(key);
                return (bar==='c'?'frame.current.':'frame.previous.')+key;
            })
            .replace(/\bdecimal\b/g,'double').replace(/\bint (\w+) = frame\./g,'auto $1 = frame.')
            .replace(/([cp])Study\.Price\.(\w+)/g,(_,bar,key)=>(bar==='c'?'frame.current.':'frame.previous.')+key)
            .replaceAll('cParam.SideCounter','counter');
        predicates.push('inline bool '+name+'(const RuleFrame& frame, [[maybe_unused]] double& counter) {'+code+'}');
    }
}
const header = [
    '// Generated from the L2Gen static trigger rules. Regenerate with generate_l2_rules.mjs.',
    '#pragma once','#include <algorithm>','#include <vector>','namespace fig::l2 {',
    'struct Parameters {',...state.map(name=>'    double '+name+'{};'),'};',
    'struct Context {','    Parameters cParam;',...fields.map(([,type,name])=>'    '+(type==='decimal'?'double':'int')+' '+name+'{};'),'};',
    'struct RuleBar { double Low{}, High{}, Open{}, Close{};',...Array.from(startStopKeys,k=>'    double '+k+'{};'),'};',
    'struct RuleFrame { bool has_previous{}; RuleBar current, previous; };',
    'using Predicate = bool (*)(const RuleFrame&, double&);',
    'struct Trigger { double value, side; Predicate start_rule; Predicate stop_rule; bool require_zero; std::vector<Trigger> side_candidates{}; };',
    'inline Trigger WithSideCandidates(Trigger first, Trigger second) { auto result=first; result.side_candidates={first,second}; return result; }',
    'inline double minimum(double a,double b) { return std::min(a,b); }',
    'inline double maximum(double a,double b) { return std::max(a,b); }',
    ...predicates,
    'inline std::vector<double> basic_triggers(const Context& context,bool getAll) {',basic,'}',
    'inline Trigger trigger_value(const Context& context,double basicTrigger) {',trigger,'}','}'
].join('\n');
mkdirSync(dirname(destination),{recursive:true});
writeFileSync(destination,header);
