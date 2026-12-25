import socket,json,time,pathlib,sys
from PIL import Image
root=pathlib.Path(__file__).parent
sock=socket.create_connection(('127.0.0.1',46238),timeout=15); f=sock.makefile('rwb'); json.loads(f.readline())
def qmp(cmd,args=None):
 req={'execute':cmd};
 if args is not None:req['arguments']=args
 f.write(json.dumps(req).encode()+b'\n');f.flush()
 while True:
  data=json.loads(f.readline())
  if 'return' in data:return data['return']
  if 'error' in data:raise RuntimeError(data)
qmp('qmp_capabilities')
def snap(name='probe.png'):
 p=root/name; qmp('screendump',{'filename':str(p),'format':'png'}); im=Image.open(p).convert('RGB');w,h=im.size;cx=w//2;cy=h//2
 # Menu is identifiable by the original dark blue background, unlike our text-mode stub.
 r,g,b=im.getpixel((cx+200,h*38//100));menu=(b>70 and b>g*1.35 and g>r*2)
 timer=menu and any(min(im.getpixel((x,y)))>175 for x in range(cx-55,cx+55) for y in range(h*67//100+5,h*67//100+37))
 # The selected outline has a bright blue edge on the outer side of its icon.
 def edge(xs):
  return max((im.getpixel((x,cy))[1]+im.getpixel((x,cy))[2] for x in xs),default=0)
 left=edge(range(cx-154,cx-137));right=edge(range(cx+137,cx+154))
 sel='Windows' if left>right+35 else ('macOS' if right>left+35 else '?')
 return menu,timer,sel

def send(key):qmp('send-key',{'keys':[{'type':'qcode','data':key}],'hold-time':80})
def waitmenu(timeout=60,desired=None,require_timer=True):
 end=time.monotonic()+timeout
 while time.monotonic()<end:
  menu,timer,sel=snap()
  if menu and (not require_timer or timer) and sel!='?' and (desired is None or sel==desired):return sel
  time.sleep(.35)
 raise RuntimeError('No matching menu before timeout')

try:
 first=waitmenu();print('Initial menu:',first,flush=True);snap('final-01-menu-running.png')
 desired='macOS' if first=='Windows' else 'Windows';send('right' if desired=='macOS' else 'left');time.sleep(.8)
 status=snap('final-02-arrow-cancels.png');print('After arrow:',status,flush=True);assert status==(True,False,desired),status
 time.sleep(17);status=snap('final-03-waited-after-cancel.png');print('After 17 seconds:',status,flush=True);assert status==(True,False,desired),status
 send('ret'); print('Selected',desired,flush=True);time.sleep(1.5);snap('final-04-stub-transition.png')
 remembered=waitmenu(60,desired);snap('final-05-remembered-after-restart.png');print('PASS remembered after reboot:',remembered,flush=True)
 other='Windows' if desired=='macOS' else 'macOS';send('left' if other=='Windows' else 'right');time.sleep(.7);status=snap('final-06-other-selection.png');assert status==(True,False,other),status
 send('ret');time.sleep(1.5);snap('final-07-other-stub.png');remembered=waitmenu(60,other);snap('final-08-other-remembered.png');print('PASS remembered second OS:',remembered,flush=True)
 print('PASS: real UEFI picker, running timer, key cancellation, no automatic launch after cancellation, automatic last OS selection across both warm reboots',flush=True)
except Exception as exc:
 print('FAIL',str(exc),flush=True);snap('failure.png');raise
finally:
 f.close();sock.close()