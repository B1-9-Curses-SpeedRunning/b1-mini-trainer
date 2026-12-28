param([string] $mode = "snippets",[int]$runs = 1)
$ErrorActionPreference="Stop"
Add-Type -AssemblyName System.Drawing
Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Diagnostics;
using System.Threading;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;
public class Shot {
 [StructLayout(LayoutKind.Sequential)] public struct R { public int x,y,w,h; }
 [DllImport("user32.dll")] public static extern bool GetClientRect(IntPtr win,out R r);
 [DllImport("user32.dll")] public static extern uint GetDpiForWindow(IntPtr win);
 [DllImport("user32.dll")] public static extern bool PrintWindow(IntPtr win,IntPtr dc,uint flags);
 [DllImport("user32.dll",CharSet=CharSet.Unicode)] public static extern IntPtr SendMessageTimeout(IntPtr win,uint m,IntPtr wp,IntPtr lp,uint flags,uint ms,out IntPtr result);
 [DllImport("user32.dll")] public static extern bool PostMessage(IntPtr win,uint m,IntPtr wp,IntPtr lp);
 [DllImport("user32.dll")] public static extern IntPtr GetDC(IntPtr win);
 [DllImport("user32.dll")] public static extern int ReleaseDC(IntPtr win,IntPtr dc);
 [DllImport("gdi32.dll")] public static extern bool BitBlt(IntPtr dest,int x,int y,int w,int h,IntPtr src,int x0,int y0,uint rop);
 public static void send(IntPtr win,uint msg,int w,int l) {
   IntPtr result;
   if(SendMessageTimeout(win,msg,(IntPtr)w,(IntPtr)l,2,1500,out result)==IntPtr.Zero)throw new Exception("send failed");
 }
 [StructLayout(LayoutKind.Sequential)] public struct P {public int x,y;}
 [DllImport("user32.dll")]static extern IntPtr ChildWindowFromPointEx(IntPtr parent,P p,uint flags);
 [DllImport("user32.dll")]static extern int MapWindowPoints(IntPtr a,IntPtr b,ref P p,uint count);
 [DllImport("user32.dll")]static extern uint GetWindowThreadProcessId(IntPtr a,out int pid);
 [DllImport("user32.dll")]static extern bool IsWindowVisible(IntPtr a);
 delegate bool EnumWin(IntPtr w,IntPtr data);
 [DllImport("user32.dll")]static extern bool EnumThreadWindows(uint tid,EnumWin f,IntPtr data);
 public static IntPtr popup(IntPtr win){
    int p;uint tid=GetWindowThreadProcessId(win,out p); IntPtr popup=IntPtr.Zero;
    EnumThreadWindows(tid,delegate(IntPtr h,IntPtr d){ R r; if(h!=win && IsWindowVisible(h) && GetClientRect(h,out r) && r.w>=154 && r.w<=164){popup=h;return false;}return true;},IntPtr.Zero);
    if(popup==IntPtr.Zero)throw new Exception("no popup"); return popup;
 }
 public static IntPtr tap(IntPtr h,int x,int y){
    P pos=new P{x=x,y=y};int pid,other;GetWindowThreadProcessId(h,out pid);
    for(int index=0;index<12;index++){
        var child=ChildWindowFromPointEx(h,pos,1);
        if(child==h || child==IntPtr.Zero)break;
        GetWindowThreadProcessId(child,out other); if(other!=pid)throw new Exception("foreign window");
        MapWindowPoints(h,child,ref pos,1);h=child;
    }

    int l=pos.x+(pos.y<<16);
    if(!PostMessage(h,512,IntPtr.Zero,(IntPtr)l)||!PostMessage(h,513,(IntPtr)1,(IntPtr)l)||!PostMessage(h,514,IntPtr.Zero,(IntPtr)l))throw new Exception("post");
    Thread.Sleep(125);return h;
 }
 public static void click(IntPtr win,int x,int y){
   int l=x+(y<<16); send(win,512,0,l);send(win,513,1,l);send(win,514,0,l);
 }
 public static string capture(IntPtr win,string file){
   R r; if(!GetClientRect(win,out r) || r.w<=0 || r.h<=0)throw new Exception("bad client rect");
   using(var bmp=new Bitmap(r.w,r.h,PixelFormat.Format24bppRgb)){
    using(var g=Graphics.FromImage(bmp)){
     var dest=g.GetHdc();var src=GetDC(win);
     bool ok=BitBlt(dest,0,0,r.w,r.h,src,0,0,0x00CC0020);
     ReleaseDC(win,src);g.ReleaseHdc(dest);if(!ok)throw new Exception("BitBlt failed");
    }
    bmp.Save(file,ImageFormat.Png);
   }
   return r.w+"x"+r.h;
 }
 [DllImport("gdi32.dll")] static extern uint GetPixel(IntPtr dc,int x,int y);
 public static void waitPaint(IntPtr win){
    var t=Stopwatch.StartNew();
    while(t.ElapsedMilliseconds<4000){
       var dc=GetDC(win);
       uint px=GetPixel(dc,874,108);
       uint line=GetPixel(dc,300,545);
       ReleaseDC(win,dc);
       if(px==0xcf5265 && line==0xf0e5e5)return;
       Thread.Sleep(2);
    }
    throw new Exception("paint timeout");
 }
 public static IntPtr waitWindow(Process p){
    var until=Stopwatch.StartNew(); IntPtr win=IntPtr.Zero;
    while(until.ElapsedMilliseconds<7000){
      p.Refresh(); if(p.HasExited)throw new Exception("early exit "+p.ExitCode);
      win=p.MainWindowHandle;
      if(win!=IntPtr.Zero){send(win,0,0,0);return win;}
      Thread.Sleep(2);
    }
    throw new Exception("window timeout");
 }
}
'@
$here=(Get-Location).Path
function Measure-Window([string]$exe,[string]$name,[int]$i){
  $si=[Diagnostics.ProcessStartInfo]::new($exe)
  $si.UseShellExecute=$false
  $si.CreateNoWindow=$true
  $si.WorkingDirectory=$here
  $si.EnvironmentVariables.Remove("FONTCONFIG_PATH")
  $si.EnvironmentVariables.Remove("FONTCONFIG_FILE")
  $si.EnvironmentVariables["PATH"]="$env:SystemRoot\System32;$env:SystemRoot"
  if($mode -eq "snippets"){$si.EnvironmentVariables["PATH"]="$here\shared\build\bin\Release;"+$si.EnvironmentVariables["PATH"]; $si.WorkingDirectory=Split-Path $exe}
  $si.RedirectStandardError=$true
  $si.RedirectStandardOutput=$true
  $si.StandardOutputEncoding=[Text.Encoding]::UTF8
  $t=[Diagnostics.Stopwatch]::StartNew()
  $p=[Diagnostics.Process]::Start($si)
  try{
    $err=$p.StandardError.ReadToEndAsync()
    $out=$p.StandardOutput.ReadToEndAsync()
    $hw=[Shot]::waitWindow($p)
    $ms=$t.Elapsed.TotalMilliseconds
    if($mode -eq "measure"){[Shot]::waitPaint($hw)}
    $paint=$t.Elapsed.TotalMilliseconds
    Start-Sleep -Milliseconds 1000
    $p.Refresh()
    $ws=$p.WorkingSet64
    $private=$p.PrivateMemorySize64
    $dpi=[Shot]::GetDpiForWindow($hw)
    if ($i -eq 0) {
      $area=[Shot]::capture($hw,"$here\$name.png")
    }
    if($mode -eq 'walk'){
       foreach($j in 1,2,3,0) {
          [void][Shot]::tap($hw,68,(169+$j*52))
          [void][Shot]::capture($hw,"$here\$name-page$j.png")
       }
       [void][Shot]::tap($hw,775,261)
       $popup=[Shot]::popup($hw)
       [void][Shot]::capture($popup,"$here\$name-popup.png")
       [Shot]::click($popup,20,42)
       Start-Sleep -Milliseconds 100
       $inputWin=[Shot]::tap($hw,723,260)
       [Shot]::send($inputWin,258,55,0)
       [void][Shot]::tap($hw,902,261)
       [void][Shot]::tap($hw,902,198)
       [void][Shot]::capture($hw,"$here\$name-after.png")
       [void][Shot]::tap($hw,68,221)
       [void][Shot]::tap($hw,902,198)
       [void][Shot]::capture($hw,"$here\$name-group.png")
       [void][Shot]::tap($hw,68,273)
       $inputWin=[Shot]::tap($hw,465,201)
       [Shot]::send($inputWin,258,0x7532,0)
       [void][Shot]::tap($hw,887,120)
       [void][Shot]::capture($hw,"$here\$name-name.png")
    }
    if($mode -eq 'walk'){ [void][Shot]::tap($hw,922,26) } else { [void][Shot]::PostMessage($hw,16,[IntPtr]::Zero,[IntPtr]::Zero) }
    if(!$p.WaitForExit(3000)){throw "close timeout"}
    [pscustomobject]@{Name=$name; Run=$i; ReadyMs=[math]::Round($ms,1); PaintMs=[math]::Round($paint,1); WS=$ws; Private=$private; Dpi=$dpi; Exit=$p.ExitCode}
    if ($p.ExitCode -ne 0){throw "exit $($p.ExitCode)"}
  }finally{
    if(!$p.HasExited){$p.Kill();$p.WaitForExit()}
    if($err.Result -or $out.Result){[IO.File]::WriteAllText("$here\$mode-$name-$i.log",$err.Result+$out.Result)}
    $p.Dispose()
  }
}
$all=foreach($i in 0..($runs-1)){
 if ($mode -eq 'snippets') {
   foreach($n in 'DropDownTest','TextFieldTest','CheckBoxTest'){Measure-Window "$here\shared\build\snippet\$n\Release\$n.exe" $n $i}
 }else{
   foreach($n in 'shared','static'){Measure-Window "$here\pkg-$n\probe.exe" $n $i}
 }
}
$all | Export-Csv "$here\$mode.csv" -NoTypeInformation -Encoding utf8
$all | Format-Table
