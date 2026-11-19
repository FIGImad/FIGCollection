import fs from 'node:fs';
import path from 'node:path';
const [root,dest]=process.argv.slice(2);
const read=f=>fs.readFileSync(path.join(root,f+'.cs'),'utf8').replaceAll('\r','').replace(/\/\*[\s\S]*?\*\/|\/\/[^\n]*/g,'');
const types=["StudyCycleDir","StudyCrossSEMMA","StudyMajorTrends","StudyFlag","StudyLineTrendEx","StudyTrend2SEM","StudyTrend3SEM","StudyTrend3MA","StudyPivot2Cycles","StudyPivotStatus","StudyCycleTrendEx"];
function method(source,name){
    const m=source.match(new RegExp('\\bvoid '+name+'\\([^)]*\\)\\s*\\{'));
    if(!m)throw Error(name);
    const start=m.index+m[0].length;let i=start,d=1;
    for(;d && i<source.length;i++){if(source[i]==='{')d++;if(source[i]==='}')d--;}
    return source.slice(start,i-1);
}
let code='', exprs={};
for(const name of types) {
    const source=read(name);
    const declarations=[...source.slice(0,source.indexOf('public '+name+'Params(')).matchAll(/public (?:decimal|int)\?? (\w+)\s*=\s*(-?[\d.]+|null)M?;/g)].map(m=>'        double '+m[1]+'='+(m[2]==='null'?'NAN':m[2])+';');
    const inputs=[];
    function lower(nameOfMethod) {
        let s=method(source,nameOfMethod);
        s=s.replace('if (cStudy == null) return;',''); let history=s.includes('ppParam == null')?2:s.includes('pParam == null')?1:0;
        s=s.replace(/(?:var [cp]+Param = [^;]+;|BarStudy\? [cp]+Study = [^;]+;|if \((?:priceList == null|cParam == null|cStudy == null|price == null)[^)]*\)\s*\{\s*(?:return;|throw [^;]+;)\s*\}|var price = priceList.Get\(0\);)/g,'');
        s=s.replace(/var publish = [^;]+;/g,'').replace(/if \(publish\[\d+\]\)\s*/g,'');
        s=s.replace(/if \(publication\?\.IsEnabled\((\d+)\) != false\)\s*cStudy\[publication\?\.Key\(\d+\) \?\? .*?\]\s*=\s*([^;]+);/g,'out($1,$2);');
        s=s.replace(/\(([di]\w+)\??\)\s*\(?\s*(c|p|pp)Study\[(CachedKeys\[\d+\]|[^\]]+)\]\)?(?:\s*\?\?\s*([\w.]+))?/g,(_,type,bar,expr,fallback)=>{
            expr=expr.trim();let slot=inputs.indexOf(expr);if(slot<0){slot=inputs.length;inputs.push(expr);}
            return bar+'.read(input['+slot+'],'+(fallback||'NAN')+')';
        });
        s=s.replace(/(\.read\(input\[\d+\],[\w.]+\))\);/g,"$1;").replace(/MAC\s*\?\?\s*0M?/g,"(std::isnan(MAC)?0.:MAC)");
        s=s.replace(/\bcStudy\.Price\.(\w+)/g,(_,k)=>'c.'+k.toLowerCase()).replace(/\bpStudy\.Price\.(\w+)/g,(_,k)=>'p.'+k.toLowerCase())
            .replace(/\b(var|decimal|int)\s+(\w+)\s*=/g,'auto $2 =').replace(/\bauto (\w+) = (-?\d+);/g,'double $1 = $2;')
            .replace(/(\d)[Mm]\b/g,'$1').replace(/\bstudies\.Count/g,'bars').replace(/(\w+) == null/g,'std::isnan($1)')
            .replace(/(\w+) \?\? (\d+(?:\.\d+)?)/g,'(std::isnan($1)?$2:$1)').replaceAll('UpdateStudyValues(cStudy, cParam);','publish();')
            .replace('MACSupportResistanceFn(studies);','support(c,p,pp,bars);');
        return (history?'if(bars<='+history+') return;\n':'')+s;
    }
    const calc=lower('Calc');
    const extra=name==='StudyCrossSEMMA'?'void support(Bar& c,const Bar& p,const Bar& pp,size_t bars){'+lower('MACSupportResistanceFn')+'}\nvoid publish(){'+lower('UpdateStudyValues')+'}\n':'';
    code+='struct '+name+' final : Node {\n    using Node::Node;\n    struct State {\n'+declarations.join('\n')+'\n    } cParam,pParam,ppParam;\n'+extra+'void step(Bar& c,const Bar& p,const Bar& pp,size_t bars) override { ppParam=pParam; pParam=cParam; calc(c,p,pp,bars); }\nvoid calc(Bar& c,const Bar& p,const Bar& pp,size_t bars){'+calc+'}\n};\n';
    exprs[name]=inputs;
}
fs.writeFileSync(path.join(dest,'indicators.inc'),code);
fs.writeFileSync(path.join(dest,'expressions.json'),JSON.stringify(exprs,null,2));

