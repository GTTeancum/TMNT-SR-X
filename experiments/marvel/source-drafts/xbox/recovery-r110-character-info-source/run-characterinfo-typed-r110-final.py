#!/usr/bin/env python3
"""Sole genuine source-prefix Xemu execution, no input or framebuffer capture."""
import argparse, hashlib, json, os, re, select, shutil, struct, subprocess, time
from pathlib import Path
def sha(path):
 h=hashlib.sha256()
 with Path(path).open('rb') as f:
  while b:=f.read(1024*1024):h.update(b)
 return h.hexdigest()
def verify(path,expected):
 p=Path(path).resolve()
 if sha(p)!=expected.lower():raise ValueError('input SHA mismatch: '+p.name)
 return p
class Qmp:
 def __init__(self,p,log):self.p=p;self.log=log;self.id=0;self.buf=b''
 def recv(self,deadline):
  while b'\n' not in self.buf:
   wait=deadline-time.monotonic()
   if wait<=0 or not select.select([self.p.stdout],[],[],wait)[0]:raise TimeoutError('QMP timeout')
   raw=os.read(self.p.stdout.fileno(),65536)
   if not raw:raise RuntimeError('QMP closed')
   self.buf+=raw
  line,self.buf=self.buf.split(b'\n',1);self.log.write(line+b'\n');self.log.flush();return json.loads(line)
 def ask(self,execute,args=None,seconds=10):
  self.id+=1;n=self.id;self.p.stdin.write((json.dumps(dict(execute=execute,arguments=args or {},id=n))+'\n').encode());self.p.stdin.flush()
  end=time.monotonic()+seconds
  while True:
   r=self.recv(end)
   if r.get('id')!=n:continue
   if 'error' in r:raise RuntimeError(str(r['error']))
   return r.get('return')
 def hmp(self,c):return self.ask('human-monitor-command',{'command-line':c},30)
 def words(self,address,n):
  text=self.hmp(f'x /{n}wx 0x{address:x}')
  v=[int(x,16) for x in re.findall(r'0x([0-9a-fA-F]{8})',text)]
  if len(v)!=n:raise ValueError('incomplete virtual source receipt')
  return v
def address(path):
 result=[]
 for line in Path(path).read_text(errors='replace').splitlines():
  m=re.match(r'^\s*[0-9a-fA-F]+:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]+)\s+',line)
  if m and m[1]=='_marvel_smoke_record':result.append(int(m[2],16))
 if len(result)!=1:raise ValueError('nonunique native actual record symbol')
 return result[0]
def character_filename(c):
 allowed={'BetaRayBill.zpbn': 1568, 'BlackPanther.zpbn': 1659, 'CaptainAmerica.zpbn': 1575, 'CosmicGhostRider.zpbn': 1669, 'Ironman.zpbn': 1660, 'Nova.zpbn': 1612, 'Phoenix.zpbn': 1640, 'PhylaVell.zpbn': 1597, 'Rocket.zpbn': 1641, 'SheHulk.zpbn': 1647, 'SilverSurfer.zpbn': 1603, 'Spiderman.zpbn': 1629, 'Storm.zpbn': 1597, 'Venom.zpbn': 1784, 'Wolverine.zpbn': 1627}
 if not 0<c[31]<=len(c[34:64])*4:return 0
 raw=struct.pack('<'+'I'*len(c[34:64]),*c[34:64])
 if any(raw[c[31]:]):return 0
 try:name=raw[:c[31]].decode('ascii')
 except UnicodeError:return 0
 return allowed.get(name,0)
def character_decoded_extent(c):
 raw=struct.pack("<"+"I"*len(c[34:64]),*c[34:64])
 try:name=raw[:c[31]].decode("ascii")
 except UnicodeError:return 0
 return {'BetaRayBill.zpbn': 9996, 'BlackPanther.zpbn': 10615, 'CaptainAmerica.zpbn': 10491, 'CosmicGhostRider.zpbn': 11136, 'Ironman.zpbn': 10333, 'Nova.zpbn': 10067, 'Phoenix.zpbn': 10049, 'PhylaVell.zpbn': 10128, 'Rocket.zpbn': 10413, 'SheHulk.zpbn': 10320, 'SilverSurfer.zpbn': 10143, 'Spiderman.zpbn': 10498, 'Storm.zpbn': 9902, 'Venom.zpbn': 10641, 'Wolverine.zpbn': 10497}.get(name,0)
def strict(r):
 if len(r)!=1216 or r[:3]!=[0x4d415256,0x50415353,0x43495031] or r[3]!=15:return False
 w=r[608:668]; v=r[752:800]; z=r[816:880]; t=r[896:960]; c=r[976:1056]; ids=r[1088:1152]; ci=r[1152:1216]
 return (
  # Unchanged prior strict actual Saving capture, taken before real Popup getter return.
  w[0]==100 and w[1]>0 and w[2]>0 and w[1]!=w[2] and w[3:11]==[1,9,1,1,1,0,28,1] and
  all(w[i]>0 for i in (11,12,13,14,23,24,34,35,36,51,52)) and w[11]!=w[12] and w[35]!=w[36] and
  w[15:23]==[10,276,277,268,268,276,9,3] and w[25:34]==[28,0,32768,1377,713,25789,1,1,1] and
  w[37:44]==[1,1,2979,399,5,260,26] and w[44:51]==[0]*7 and w[53:58]==[1,1,1,1,1] and
  r[668:673]==[1,1,4,10,6] and r[673]==0 and r[676:680]==[1,1,0,1] and
  r[680]==r[684]==r[685]==r[687]==r[688]==r[690]==r[691]==r[692]==r[695]==1 and r[686]==400 and r[693]==0 and r[689]==r[694]>0 and
  r[696:699]==[1,14,1] and r[699]>0 and r[700]>r[699] and r[701:704]==[0x02000c19,0x02000081,3] and r[704]==r[689] and
  r[705:710]==[0,0,0,0,0] and r[710]==1 and r[712:715]==[10,1,0] and r[751]>0 and
  # Actual new partial Popup/Warning before first unsupported Info setter.
  v[0]==100 and v[1]==w[2] and v[2]==w[1] and v[3]>0 and v[4:7]==[2,3,2] and 2<v[7]<55 and
  v[8:30]==[55,2,6,1,3,6,4,277,279,269,269,277,10,3452,111,2389,24,24,32,32,4096,4117] and
  all(v[i]>0 for i in (30,31,32,33,34,35)) and v[30]!=v[31] and v[30]!=w[12] and v[34]==v[35]==w[1] and
  v[36:44]==[3,3,2,1,1,1,1,1] and v[44]==w[12] and v[45:48]==[1,1,1] and
  r[800:803]==[1,1,1] and r[803]==v[3] and r[804:816]==[1,1,1,0,1,0,0,0,0,0,0,0] and
  # Actual Info source root/EndRead/RootAdd, then TitleText exact original getter before ctor completion.
  z[0]==100 and z[1:4]==v[1:4] and z[4:11]==[3,3,3,16,55,3,1] and
  z[11:30]==[1,3,6,4,278,280,270,270,278,10,3452,146,2389,24,24,32,32,4096,4117] and
  all(z[i]>0 for i in (30,31,32,33,34,35,50,51)) and z[30]!=z[31] and z[30]!=v[30] and z[30]!=w[12] and
  z[32]!=v[32] and z[33]!=v[33] and z[34]==z[35]==w[1] and
  z[36:44]==[4,4,3,2,2,2,1,1] and z[44]==v[30] and z[45]==w[12] and z[46:50]==[1,1,1,1] and z[52]==1 and
  z[53:64]==[0]*11 and r[880:889]==[1,1,0,6,0,0,4,0,0] and r[889:896]==[0]*7 and
  # Real actual #20027 and #19906 return then unsupported #10290 first source occurrence.
  t[0]==100 and t[1]>0 and t[2]==t[3]>0 and all(t[i]>0 for i in (4,5,6)) and len(set(t[4:7]))==3 and
  t[7:19]==[3,3,16,2,1,1,1,1,1,1,1,1] and t[19:21]==z[50:52] and t[21:25]==[278,280,270,1] and t[25]==z[3] and
  all(t[i]>0 for i in range(26,56)) and len(set(t[26:56]))==30 and t[1] not in t[26:56] and
  t[56:60]==[1,1,1,1] and t[60:64]==[0]*4 and r[960:963]==[1,1,1] and r[963]==t[1] and r[964:971]==[1,c[1],1,0,1,0,c[4]] and r[971:976]==[0]*5 and
  # Actual PlayerManager source base Init/Msg2 then1, SaveSystem same
  # previous identity and reflected seat0 ctor/Stats, reserved character
  # ctor and genuine actual #1106 first file, no typed read/cache item.
  c[0]==100 and c[1]==c[2]>0 and c[3]>0 and c[4]==c[5]>0 and c[6]==0 and c[7]>0 and
  len(set(c[i] for i in (1,3,4,7)))==4 and c[8:15]==[0x0200003f,1,1,4,1,1,1] and
  c[15:29]==[2,19,1,1,7,0,0,0,278,280,270,10,1,z[3]] and c[29]==15 and c[30]>0 and 0<c[31]<192 and
  c[32:34]==[1,1] and character_filename(c)==c[30] and c[64:67]==[1,4,1] and c[67]>0 and c[67]!=c[4] and c[68:70]==[1,1] and c[70:80]==[0]*10 and
  r[1056:1070]==[1,1,c[1],c[4],0,1,0,0,c[3],0,0,0,1,0] and r[1070:1088]==[0]*18 and
  # Source ctor identities: actual manager map/list, five SaveGame roots,
  # mandatory base achievement dictionary, stat list and 19 Stat objects,
  # distinct CharacterManager list, DirectoryInfo/FileInfo[] +15 entries,
  # actual earlier AchievementManager identity. No duplicate ID.
  ids[0]==100 and all(ids[i]>0 for i in range(1,48)) and len(set(ids[1:48]))==47 and
  not set(ids[1:48]).intersection((c[1],c[3],c[4],c[7])) and ids[29]==c[67] and
  ids[48:51]==[1,1,15] and ids[51]==ids[32] and ids[52:54]==[0,1] and ids[54:57]==[c[1],1,1] and ci[0]==100 and ci[1]>0 and ci[2]>0 and ci[1]!=ci[2] and ci[3]==c[30] and ci[4]==character_decoded_extent(c)>0 and ci[5]==280 and ci[6]>0 and ci[7:11]==[3,155,1,201] and ci[11:18]==[4,1,279,281,270,270,11] and ci[18]==c[67] and ci[19:21]==[0,1] and ci[21]==ids[51] and ci[22:28]==[0,0,0,1,1,1] and ci[28]==103 and ci[29]==161 and ci[30:35]==[14,5,9,1,1] and ci[35]>0 and ci[36:39]==[400,399,9] and all(ci[i]>0 for i in range(39,44)) and len(set(ci[39:44]))==5 and ci[44:49]==[4,3,1,1,14] and ci[49:57]==[1,1,1,1,1,1,1,5] and ci[57:60]==[2,2940,1] and ci[60:64]==[0]*4 and len(set([ci[1],ci[2],ci[35]]+ci[39:44]))==8 and not set([ci[1],ci[2],ci[35]]+ci[39:44]).intersection(ids[1:48]) and ids[57:64]==[0]*7)
def main():
 a=argparse.ArgumentParser()
 for k in ('bootrom','bios','eeprom','hdd','iso','map'):
  a.add_argument('--'+k,required=True);a.add_argument('--'+k+'-sha256',required=True)
 a.add_argument('--xemu',required=True);a.add_argument('--run-dir',required=True);a.add_argument('--timeout',type=int,default=1800);p=a.parse_args()
 inputs={k:verify(getattr(p,k),getattr(p,k+'_sha256')) for k in ('bootrom','bios','eeprom','hdd','iso','map')}
 if inputs['bootrom'].stat().st_size!=512 or inputs['eeprom'].stat().st_size!=256 or inputs['bios'].stat().st_size!=1048576:raise ValueError('authorized firmware size')
 addr=address(inputs['map']);run=Path(p.run_dir).resolve();run.mkdir(mode=0o700,parents=True,exist_ok=False)
 disk=run/'disk.qcow2';ee=run/'eeprom.bin';shutil.copyfile(inputs['hdd'],disk);shutil.copyfile(inputs['eeprom'],ee)
 if sha(disk)!=p.hdd_sha256 or sha(ee)!=p.eeprom_sha256:raise ValueError('mutable working clone differs')
 config=run/'xemu.toml';config.write_text('[general]\nshow_welcome = false\n[general.updates]\ncheck = false\n[sys]\nmem_limit = "64"\n[sys.files]\n'+''.join(k+' = '+json.dumps(str(v))+'\n' for k,v in (
 ('bootrom_path',inputs['bootrom']),('flashrom_path',inputs['bios']),('hdd_path',disk),('dvd_path',inputs['iso']),('eeprom_path',ee))))
 env=dict(os.environ,SDL_VIDEODRIVER='offscreen',LIBGL_ALWAYS_SOFTWARE='1',SDL_AUDIODRIVER='dummy')
 for k,leaf in [('XDG_CONFIG_HOME','config'),('XDG_DATA_HOME','data'),('XDG_CACHE_HOME','cache')]:
  path=run/leaf;path.mkdir();env[k]=str(path)
 outcome='TIMEOUT';last=None;start=time.monotonic()
 with (run/'xemu.log').open('wb') as stderr,(run/'qmp-stdio.log').open('wb') as log:
  process=subprocess.Popen([str(Path(p.xemu).resolve()),'-config_path',str(config),'-qmp','stdio'],env=env,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=stderr)
  q=Qmp(process,log)
  try:
   if 'QMP' not in q.recv(time.monotonic()+30):raise RuntimeError('QMP handshake missing')
   q.ask('qmp_capabilities');blocks=q.ask('query-block');(run/'query-block.json').write_text(json.dumps(blocks,indent=2))
   while time.monotonic()-start<p.timeout:
    try:r=q.words(addr,1216)
    except (ValueError,RuntimeError,TimeoutError):r=None
    if r and r[0]==0x4d415256 and r[2]==0x43495031:
     if r!=last:
      last=r;(run/'live.json').write_text(json.dumps(dict(elapsed_ms=int((time.monotonic()-start)*1000),phase=r[3],status=r[1],prefix=r[608:668],final=r[668:680],record=r),indent=2))
      print('CIP1 actual',hex(r[1]),'phase',r[3],'prefix',r[608],'cache phase',r[671],'live source',r[716:1216],flush=True)
     if r[1] in (0x50415353,0x4641494c):
      again=q.words(addr,1216)
      if again!=r:raise RuntimeError('terminal unstable')
      translation=q.hmp(f'gva2gpa 0x{addr:x}')
      (run/'record.json').write_text(json.dumps(dict(source='actual guest native virtual record',address=addr,actual_virtual_to_physical=translation,words=r),indent=2))
      (run/'record.bin').write_bytes(struct.pack('<'+'I'*len(r),*r))
      outcome='PASS_ACTUAL_CHARACTERINFO_TYPED_PREFIX' if strict(r) else 'FAIL_ACTUAL_SOURCE_GATE'
      print(outcome,'phase',r[3],'receipt_sha256',sha(run/'record.bin'),flush=True);break
    time.sleep(.8)
   if outcome=='TIMEOUT':
    (run/'last-monitor.txt').write_text(q.hmp('info registers')+'\n'+q.hmp('info status')+'\n'+q.hmp(f'gva2gpa 0x{addr:x}'))
  finally:
   try:q.ask('quit',seconds=10)
   except Exception:process.terminate()
   try:process.wait(timeout=15)
   except subprocess.TimeoutExpired:process.kill();process.wait()
 (run/'outcome.json').write_text(json.dumps(dict(outcome=outcome,elapsed_ms=int((time.monotonic()-start)*1000),blank_hdd_preserved=sha(inputs['hdd'])==p.hdd_sha256,authorized_eeprom_preserved=sha(inputs['eeprom'])==p.eeprom_sha256,no_input=True,no_capture=True),indent=2))
 if sha(inputs['hdd'])!=p.hdd_sha256 or sha(inputs['eeprom'])!=p.eeprom_sha256:raise RuntimeError('immutable input changed')
 return 0 if outcome=='PASS_ACTUAL_CHARACTERINFO_TYPED_PREFIX' else 1
if __name__=='__main__':raise SystemExit(main())
