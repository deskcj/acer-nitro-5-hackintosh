import socket,json,time,pathlib
from PIL import Image
root=pathlib.Path(__file__).parent
sock=socket.create_connection(('127.0.0.1',46238),timeout=15);f=sock.makefile('rwb');json.loads(f.readline());events=[]
def qmp(cmd,args=None):
 req={'execute':cmd};
 if args is not None:req['arguments']=args
 f.write(json.dumps(req).encode()+b'\n');f.flush()
 while True:
  data=json.loads(f.readline())
  if 'event' in data:events.append(data['event'])
  if 'return' in data:return data['return']
  if 'error' in data:raise RuntimeError(data)
qmp('qmp_capabilities')
def snap(name):
 p=root/name;qmp('screendump',{'filename':str(p),'format':'png'});im=Image.open(p).convert('RGB');w,h=im.size;r,g,b=im.getpixel((w//2+200,h*38//100));menu=b>70 and b>g*1.35 and g>r*2;timer=menu and any(min(im.getpixel((x,y)))>175 for x in range(w//2-55,w//2+55) for y in range(h*67//100+5,h*67//100+37));return menu,timer

def menu(timeout=60):
 end=time.monotonic()+timeout
 while time.monotonic()<end:
  if snap('button-probe.png')==(True,True):return
  time.sleep(.3)
 raise RuntimeError('No active menu')
def key(k):qmp('send-key',{'keys':[{'type':'qcode','data':k}],'hold-time':80});time.sleep(.25)
menu();time.sleep(1.0);snap('final-preview.png');key('tab');key('tab');time.sleep(.3);assert snap('final-button-focused.png')==(True,False);events.clear();key('ret')
end=time.monotonic()+30
while time.monotonic()<end and 'RESET' not in events:qmp('query-status');time.sleep(.2)
assert 'RESET' in events,events;print('PASS Restart button triggered virtual RESET',flush=True)
menu();key('tab');time.sleep(.4);assert snap('final-button-focused.png')==(True,False);events.clear();key('ret')
end=time.monotonic()+20
while time.monotonic()<end and 'SHUTDOWN' not in events:qmp('query-status');time.sleep(.2)
assert 'SHUTDOWN' in events,events;print('PASS Shutdown button triggered virtual SHUTDOWN',flush=True)
qmp('quit');print('Virtual machine stopped',flush=True)