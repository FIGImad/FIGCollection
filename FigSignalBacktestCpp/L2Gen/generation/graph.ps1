param([Parameter(Mandatory)][string]$Destination)
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot/../../..").Path
$src=(Resolve-Path "$root/../FIGSignalCollection/FIG.StudyCollections.L2Gen/bin/Release - Static/net10.0/FIG.StudyCollections.L2.dll").Path
$base=(Resolve-Path "$root/FIGSignalBacktest/bin/Release/net10.0").Path
$asp=(Get-ChildItem 'C:/Program Files/dotnet/shared/Microsoft.AspNetCore.App/10.*'|Select-Object -Last 1).FullName
Get-ChildItem $asp -Filter 'Microsoft.Extensions.*.dll' | ForEach-Object {try{[Reflection.Assembly]::LoadFrom($_.FullName) | Out-Null}catch [IO.FileLoadException]{}}
foreach($n in 'FIGCommon','FIG.Studies.Core','FIG.Studies.Common'){[Reflection.Assembly]::LoadFrom((Join-Path $base ($n+'.dll'))) | Out-Null}
$a=[Reflection.Assembly]::LoadFrom($src)
$cfg=[FIGCommon.Models.StudyColRS]::new();$cfg.ColType='L2';$cfg.ColParams='{"MinPeriod":276,"MaxPeriod":5796,"PeriodInc":276,"StdDev1":1,"StdDev2":2}'
$ctx=[FIG.Studies.StudyCollectionContext]::new($cfg,[FIGCommon.Models.TickerRS]::new(),[FIGCommon.Models.IntervalRS]::new(),[Microsoft.Extensions.Logging.Abstractions.NullLoggerFactory]::Instance)
$obj=[Activator]::CreateInstance($a.GetType('FIG.Studies.L2Factory')).Create($ctx)
$fi=[Reflection.BindingFlags]'Instance,Public,NonPublic'
$obj.GetType().GetMethod('InitializeStudies',$fi).Invoke($obj,@())
$sts=$obj.GetType().GetField('studyList',$fi).GetValue($obj)
$desc=foreach($s in $sts){
    $type=$s.GetType()
    $fields=@{}
    foreach($f in $type.GetFields($fi)){if($f.FieldType -in [string],[int],[double]){$fields[$f.Name]=$f.GetValue($s)}}
    $cached=$type.GetProperty('CachedKeys',$fi)
    $pub=$type.GetField('publication',$fi)
    $pubkeys=@()
    if($pub -and ($selection=$pub.GetValue($s))){
        for($i=0;$i -lt 100;$i++){try{$k=$selection.Key($i);$pubkeys+=,$(if($selection.IsEnabled($i)){$k}else{$null})}catch{break}}
    }
    $exprs=Get-Content "$Destination/expressions.json" -Raw | ConvertFrom-Json -AsHashtable
    $inputs=@()
    foreach($expr in $exprs[$type.Name]){
        if($expr -match '^CachedKeys\[(\d+)\]$'){$inputs+=$cached.GetValue($s)[[int]$Matches[1]];continue}
        if($expr -notmatch '^(\w+)\.Label\((.+)\)$'){throw $expr}
        $klass=$Matches[1];$argsText=$Matches[2]
        $labelType=$a.GetType("FIG.Studies.$klass")
        if(!$labelType){$labelType=[type]::GetType("FIG.Studies.$klass, FIG.Studies.Common",$true)}
        $arglist=[object[]]@(foreach($arg in ($argsText -split ',')){ $v=$arg.Trim().Replace('this.',''); if($v.StartsWith('"')){$v.Trim('"')}else{$fields[$v]} })
        $inputs += $labelType.GetMethod('Label',[Reflection.BindingFlags]'Static,Public,DeclaredOnly').Invoke($null,$arglist)
    }
    [ordered]@{inputs=$inputs;type=$type.Name;fields=$fields;cached=if($cached){,$cached.GetValue($s)}else{@()};outputs=$pubkeys;reads=@($s.ReadStudyKeys);writes=@($s.WrittenStudyKeys)}
}
$desc | ConvertTo-Json -Depth 6 | Set-Content "$Destination/graph.json"

