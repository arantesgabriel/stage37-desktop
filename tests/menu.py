from capture import *
info=subprocess.STARTUPINFO();info.dwFlags|=subprocess.STARTF_USESHOWWINDOW;info.wShowWindow=0
app=subprocess.Popen([str(folder/'Stage37 Desktop.exe')],startupinfo=info)
h=hwnd(app.pid)
try:
 time.sleep(.6)
 time.sleep(.6)
 xy=450+(281<<16)
 u.PostMessageW(h,512,0,xy);time.sleep(.15);u.PostMessageW(h,516,2,xy)
 time.sleep(.6)
 found=[]
 @c.WINFUNCTYPE(w.BOOL,w.HWND,w.LPARAM)
 def visit(other,l):
  pid=w.DWORD()
  u.GetWindowThreadProcessId(other,c.byref(pid))
  if pid.value==app.pid and other!=h and u.IsWindowVisible(other):
   r=w.RECT();u.GetClientRect(other,c.byref(r))
   if r.right>100 and r.bottom>70:found.append(other)
  return 1
 u.EnumWindows(visit,0)
 print('menus',len(found))
 if found:snap(found[0],'menu11')
finally:
 u.PostMessageW(h,517,0,450+(281<<16));time.sleep(.2)
 u.PostMessageW(h,256,27,0);time.sleep(.3)
 u.PostMessageW(h,16,0,0);app.wait(timeout=10)
