using System.Text.RegularExpressions;

namespace FIGMarketLive;

/// <summary>Presentation only: suppress known routine messages, never arbitrary errors.</summary>
public static class CompactStatusLog
{
    private static readonly Regex Routine=new(
        @"^(?:Calculating [^\r\n]+: [\d,.\s]+ bars|StudyCol \d+: (?:Reading source prices…|Price validation: full source validation for live updates\.|Restored checkpoint after [\d,.\s]+ committed bars\.|Checking stored row count and saving completion status\.\.\.|All price bars regenerated and committed\.))$",
        RegexOptions.Compiled|RegexOptions.CultureInvariant);
    private static readonly Regex SingleBar=new(
        @"^(StudyCol \d+): Committed [\d,.\s]+/[\d,.\s]+ bars \(batch 1\)\.(.*)$",
        RegexOptions.Compiled|RegexOptions.CultureInvariant);

    public static string? Format(string message)
    {
        if(Routine.IsMatch(message))return null;
        var single=SingleBar.Match(message);
        return single.Success?$"{single.Groups[1].Value}: Committed 1 updated bar.{single.Groups[2].Value}":message;
    }
}
