using Microsoft.Extensions.Logging.Abstractions;

namespace FIGMarketLive;

internal sealed class StudyRegenerationForm : Form
{
    internal const string FullExplanation="Full: start from the first source bar. When the first batch commits, delete this StudyCol's existing StudyHistory and checkpoints and replace them with newly calculated results. Prices and other StudyCols are retained. Leave Full unchecked to resume a compatible interrupted run; completed runs recalculate from the beginning.";
    private static readonly HashSet<(string Connection,int Id)> active=[];
    internal static bool HasRunningOperations=>active.Count>0;
    private readonly BrandingAssets branding=new();
    private readonly CheckBox full=new(){Text="Full",AutoSize=true,Margin=new(12,8,3,3)};
    private readonly Button start=new(){Text="Regenerate",AutoSize=true};
    private readonly Button cancel=new(){Text="Cancel",AutoSize=true,Enabled=false};
    private readonly TextBox messages=new(){Multiline=true,ReadOnly=true,ScrollBars=ScrollBars.Vertical,Dock=DockStyle.Fill};
    private readonly ToolStripStatusLabel status=new(){Text="Ready",Spring=true,TextAlign=ContentAlignment.MiddleLeft};
    private readonly ToolStripProgressBar progress=new(){Minimum=0,Maximum=100,Width=180};
    private readonly MarketLiveSettings settings;
    private readonly StudyConfigurationRow study;
    private readonly Func<string,Task>? beforeChange;
    private CancellationTokenSource? operation;
    private bool closeRequested;
    public StudyRegenerationForm(MarketLiveSettings settings,StudyConfigurationRow study,Func<string,Task>? beforeChange)
    {
        this.settings=settings;this.study=study;this.beforeChange=beforeChange;
        Text=$"Regenerate StudyCol {study.Id} — {study.Symbol} / {study.ColType}";
        Width=880;Height=560;MinimumSize=new(680,400);StartPosition=FormStartPosition.CenterScreen;Icon=branding.ApplicationIcon;
        var actions=new FlowLayoutPanel{Dock=DockStyle.Top,AutoSize=true};branding.Apply(start,"regenerate.png");actions.Controls.AddRange([start,full,cancel]);
        var explanation=new Label{Text=FullExplanation,AutoSize=true,Dock=DockStyle.Top,Padding=new(8),MaximumSize=new(820,0)};
        var identity=new Label{Text=$"StudyCol {study.Id}: {study.Symbol} / {study.IntervalName} / {study.ColType}. Uses the saved collection configuration. Only this StudyCol is regenerated, including when disabled for live studies.",AutoSize=true,Dock=DockStyle.Top,Padding=new(8),MaximumSize=new(820,0)};
        var bar=new StatusStrip();bar.Items.Add(status);bar.Items.Add(progress);
        Controls.Add(messages);Controls.Add(explanation);Controls.Add(identity);Controls.Add(actions);Controls.Add(bar);
        start.Click+=async(_,_)=>{try{await RunAsync();}catch(Exception ex){Append("Failed",ex.Message);}};cancel.Click+=(_,_)=>operation?.Cancel();
        FormClosing+=(_,e)=>{if(operation is not null){closeRequested=true;operation.Cancel();e.Cancel=true;}};
    }
    private void Append(string state,string message)
    {status.Text=state;messages.AppendText($"{DateTime.Now:T}  {state}: {message}{Environment.NewLine}");}
    private async Task RunAsync()
    {
        if(operation is not null)return;
        var key=(new Microsoft.Data.SqlClient.SqlConnectionStringBuilder(settings.ConnectionString).ConnectionString,study.Id);
        if(active.Contains(key)){Append("Busy","This StudyCol is already regenerating in another window.");return;}
        bool fullRun=full.Checked;
        if(MessageBox.Show(this,$"Regenerate StudyCol {study.Id}? Price sync and live studies will stop if running. You must start the live monitor manually after regeneration finishes.\n\n{(fullRun?FullExplanation:"Existing results are updated in committed batches. Compatible interrupted progress is resumed; completed runs start fresh.")}","Regenerate Studies",MessageBoxButtons.YesNo,MessageBoxIcon.Warning,MessageBoxDefaultButton.Button2)!=DialogResult.Yes)return;
        active.Add(key);operation=new();start.Enabled=full.Enabled=false;cancel.Enabled=true;status.Image=null;progress.Value=0;
        bool failed=false;
        // Dispatch synchronously on the UI thread so completion cannot overtake queued progress.
        var updates=new CallbackProgress(p=>
        {
            if(IsDisposed)return;
            void Update()
            {
                if(p.Status=="Failed")failed=true;
                if(p.Total>0)progress.Value=Math.Clamp((int)(100L*p.Completed/p.Total),0,p.Status=="Completed"?100:99);
                Append(p.Status,p.Total>0?$"{p.Completed:N0} / {p.Total:N0} bars. {p.Message}":p.Message);
            }
            if(InvokeRequired)Invoke(Update);else Update();
        });
        try
        {
            Append("Starting",$"StudyCol {study.Id}; Full: {fullRun}.");
            if(beforeChange is not null)await beforeChange($"regenerating StudyCol {study.Id}");
            var token=operation.Token;token.ThrowIfCancellationRequested();
            await Task.Run(()=>new StudyRegenerationService(settings,NullLoggerFactory.Instance).RunAsync([study.ColType],updates,token,fullRun,study.Id),token);
            if(!failed){progress.Value=100;status.Text="Completed";status.Image=branding.Image("Success.png");}
        }
        catch(OperationCanceledException){Append("Cancelled","Committed batches remain. Uncheck Full to resume compatible progress.");}
        catch(Exception ex){Append("Failed",ex.Message);}
        finally
        {
            active.Remove(key);operation.Dispose();operation=null;start.Enabled=full.Enabled=true;cancel.Enabled=false;
            if(closeRequested)Close();
        }
    }
    private sealed class CallbackProgress(Action<RegenerationProgress> callback):IProgress<RegenerationProgress>
    {public void Report(RegenerationProgress value)=>callback(value);}
    protected override void Dispose(bool disposing)
    {base.Dispose(disposing);if(disposing)branding.Dispose();}
}
