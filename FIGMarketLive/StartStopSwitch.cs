using System.Drawing.Drawing2D;

namespace FIGMarketLive;

internal sealed class StartStopSwitch : CheckBox
{
    public StartStopSwitch()
    {
        AutoCheck=false;Text="Start";AccessibleName="Start or stop price sync and studies";
        Size=new(106,34);Margin=new(3);Cursor=Cursors.Hand;
        SetStyle(ControlStyles.UserPaint|ControlStyles.OptimizedDoubleBuffer|ControlStyles.ResizeRedraw,true);
    }
    protected override void OnPaint(PaintEventArgs e)
    {
        e.Graphics.Clear(BackColor);e.Graphics.SmoothingMode=SmoothingMode.AntiAlias;
        using var track=new SolidBrush(!Enabled?SystemColors.ControlDark:Checked?Color.ForestGreen:Color.Gray);
        using var shape=new GraphicsPath();shape.AddArc(3,6,22,22,90,180);shape.AddArc(25,6,22,22,270,180);shape.CloseFigure();
        e.Graphics.FillPath(track,shape);e.Graphics.FillEllipse(Brushes.White,Checked?27:5,8,18,18);
        TextRenderer.DrawText(e.Graphics,Text,Font,new Rectangle(53,0,50,34),Enabled?ForeColor:SystemColors.GrayText,TextFormatFlags.Left|TextFormatFlags.VerticalCenter);
        if(Focused&&ShowFocusCues)ControlPaint.DrawFocusRectangle(e.Graphics,ClientRectangle);
    }
}
