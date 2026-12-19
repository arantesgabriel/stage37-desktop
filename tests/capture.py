import ctypes as c, os, sys, time, threading, subprocess
from ctypes import wintypes as w
from pathlib import Path
from PIL import Image
u=c.windll.user32
g=c.windll.gdi32
u.SetProcessDPIAware()
for fn in [u.GetWindowDC,g.CreateCompatibleDC,g.CreateCompatibleBitmap,g.SelectObject]:
 fn.restype=c.c_void_p
def hwnd(pid):
 for attempt in range(50):
  found=[]
  @c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
  def visit(h,l):
   p=w.DWORD()
   u.GetWindowThreadProcessId(h,c.byref(p))
   rect=w.RECT();u.GetWindowRect(h,c.byref(rect))
   if p.value==pid and rect.right-rect.left>=880 and rect.bottom-rect.top>=580:
    found.append(h)
   return 1
  u.EnumWindows(visit,0)
  if found:return found[0]
  time.sleep(.2)
 raise ValueError('editor window not found')
def snap(h,name,region=None):
 time.sleep(.9)
 r=w.RECT();u.GetClientRect(h,c.byref(r));width,height=r.right,r.bottom
 dc=w.HDC(u.GetWindowDC(h));mem=w.HDC(g.CreateCompatibleDC(dc))
 bmp=w.HBITMAP(g.CreateCompatibleBitmap(dc,width,height))
 old=w.HGDIOBJ(g.SelectObject(mem,bmp))
 ok=u.PrintWindow(h,mem,3)
 if region:
  x,y,width,height=region
  assert g.BitBlt(mem,0,0,width,height,mem,x,y,0x00CC0020)
 g.SelectObject(mem,old)
 info=(c.c_int32*10)(40,width,-height,0x200001)
 data=c.create_string_buffer(width*height*4)
 assert ok and g.GetDIBits(mem,bmp,0,height,data,c.byref(info),0)
 im=Image.frombytes('RGB',(width,height),data.raw,'raw','BGRX')
 im.save('docs/'+name+'.png')
 g.DeleteObject(bmp);g.DeleteDC(mem);u.ReleaseDC(h,dc)
 print(name,width,height,im.getextrema())
def capture(pid,prefix):
 h=hwnd(pid);snap(h,prefix)
 if prefix=='vst3':
  snap(h,'header',(0,0,1120,70))
  snap(h,'layer-active',(270,85,409,280))
 r=w.RECT();u.GetWindowRect(h,c.byref(r))
 u.SetWindowPos(h,0,0,0,900,600,0x16);snap(h,prefix+'-min')
 u.SetWindowPos(h,0,0,0,r.right-r.left,r.bottom-r.top,0x16)
 return h
folder=Path(sys.argv[1]).resolve()
if __name__=='__main__':
 if 'standalone' in sys.argv:
  info=subprocess.STARTUPINFO();info.dwFlags|=subprocess.STARTF_USESHOWWINDOW;info.wShowWindow=0
  app=subprocess.Popen([str(folder/'Stage37 Desktop.exe')],startupinfo=info)
  try:
   capture(app.pid,'standalone')
  finally:
   u.PostMessageW(hwnd(app.pid),16,0,0);app.wait(timeout=12)
 else:
  import pedalboard
  plugin=pedalboard.load_plugin(str(folder/'Stage37 Desktop.vst3/Contents/x86_64-win/Stage37 Desktop.vst3'))
  close=threading.Event()
  def work():
   try:capture(os.getpid(),'vst3')
   finally:close.set()
  t=threading.Thread(target=work);t.start()
  plugin.show_editor(close);t.join()
