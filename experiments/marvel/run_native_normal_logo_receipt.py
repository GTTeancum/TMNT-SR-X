#!/usr/bin/env python3
"""Private Xemu native diagnostic receipt; authorized firmware inputs only.
No source/asset data, firmware, binary, or guest screenshot is shipped here."""
import argparse, hashlib, json, os, pathlib, re, select, shutil, struct, subprocess, time
from pathlib import Path

def sha(path):
    h=hashlib.sha256()
    with Path(path).open('rb') as f:
        while b:=f.read(1024*1024): h.update(b)
    return h.hexdigest()
def verify(path,expected):
    p=Path(path).resolve()
    if sha(p)!=expected.lower(): raise ValueError('input SHA mismatch: '+p.name)
    return p

class Qmp:
    def __init__(self,process,log):
        self.p=process;self.log=log;self.id=0;self.buf=b''
    def recv(self,deadline):
        while b'\n' not in self.buf:
            wait=deadline-time.monotonic()
            if wait<=0 or not select.select([self.p.stdout],[],[],wait)[0]:raise TimeoutError('QMP reply timeout')
            raw=os.read(self.p.stdout.fileno(),65536)
            if not raw:raise RuntimeError('Xemu QMP closed')
            self.buf+=raw
        line,self.buf=self.buf.split(b'\n',1)
        self.log.write(line+b'\n');self.log.flush()
        return json.loads(line)
    def ask(self,execute,args=None,seconds=10):
        self.id+=1;n=self.id
        self.p.stdin.write((json.dumps(dict(execute=execute,arguments=args or {},id=n))+'\n').encode());self.p.stdin.flush()
        deadline=time.monotonic()+seconds
        while True:
            r=self.recv(deadline)
            if r.get('id')!=n:continue
            if 'error' in r:raise RuntimeError(str(r['error']))
            return r.get('return')
    def hmp(self,command):
        return self.ask('human-monitor-command',{'command-line':command},30)
    def words(self,physical,n,virtual=False):
        values=[]
        for offset in range(0,n,1024):
            count=min(n-offset,1024)
            text=self.hmp(f'{"x" if virtual else "xp"} /{count}wx 0x{physical+offset*4:x}')
            values.extend(int(x,16) for x in re.findall(r'0x([0-9a-fA-F]{8})',text))
        if len(values)!=n:raise ValueError('incomplete physical native receipt')
        return values

def map_address(path,symbol):
    matches=[]
    for line in Path(path).read_text(errors='replace').splitlines():
        m=re.match(r'^\s*[0-9a-fA-F]+:[0-9a-fA-F]+\s+(\S+)\s+([0-9a-fA-F]+)\s+',line)
        if m and m[1]==symbol:matches.append(int(m[2],16))
    if len(matches)!=1:raise ValueError('map symbol not uniquely located: '+symbol)
    return matches[0]

def capture(q,p,run):
    # The native renderer sets its actual current pointer and physical scanout
    # fields after XVideoSetMode(640,480,32). Only use these independently
    # mapped variables when the native diagnostic records real renderer init.
    ptr=q.words(map_address(p.map_file,'_scanoutFB'),1,virtual=True)[0]
    phys=q.words(map_address(p.map_file,'_scanoutPhys'),1,virtual=True)[0]
    w,h=640,480;n=w*h*4
    translated=q.hmp(f'gva2gpa 0x{ptr:x}')
    physical_match=re.search(r'gpa:\s*0x([0-9a-fA-F]+)',translated)
    if not physical_match or int(physical_match[1],16)!=phys or phys%4096 or not (0<phys<=64*1024*1024-n):
        raise ValueError(f'actual native scanout pointer/range not valid ptr={ptr:x} phys={phys:x} translation={translated}')
    data=run/'guest-framebuffer.bgra'
    # QEMU physical memory API returns actual bytes; fallback reads bounded
    # physical HMP words if pmemsave is unavailable.
    try:q.hmp(f'pmemsave 0x{phys:x} 0x{n:x} "{data}"')
    except Exception:pass
    if not data.exists() or data.stat().st_size!=n:
        with data.open('wb') as f:
            for item in range(0,w*h,4096):
                words=q.words(phys+item*4,min(4096,w*h-item))
                f.write(struct.pack('<'+'I'*len(words),*words))
    if data.stat().st_size!=n:raise ValueError('actual native framebuffer invalid extent')
    from PIL import Image
    png=run/'guest-framebuffer.png'
    Image.frombytes('RGB',(w,h),data.read_bytes(),'raw','BGRX').save(png)
    (run/'framebuffer-receipt.json').write_text(json.dumps(dict(method='actual QEMU physical memory from native scanout pointer/physical variable',guest_pointer=hex(ptr),physical_scanout=hex(phys),width=w,height=h,pitch=w*4,format='A8R8G8B8 little endian',raw_sha256=sha(data),png_sha256=sha(png)),indent=2))

def actual_boot_screen(q,run,leaf):
    """Capture only a real documented emulator display if this build advertises it."""
    dst=run/(leaf+'.ppm')
    result=run/(leaf+'-result.txt')
    try:
        commands=q.ask('query-commands')
        if not isinstance(commands,list):raise ValueError('invalid advertised QMP commands')
        (run/'qmp-commands.json').write_text(json.dumps(commands,indent=2))
        if any(x.get('name')=='screendump' for x in commands):
            q.ask('screendump',{'filename':str(dst)},seconds=30)
            if not dst.is_file() or dst.stat().st_size==0:raise ValueError('QMP did not create actual display')
            result.write_text('actual advertised QMP screendump; not an in-game proof\n')
        else:
            helptext=q.hmp('help')
            if not re.search(r'(?m)^screendump(?:\s|$)',helptext):
                result.write_text('No advertised QMP/HMP screendump in this emulator build.\n')
                return
            reply=q.hmp(f'screendump {dst}')
            if not dst.is_file() or dst.stat().st_size==0:raise ValueError(str(reply))
            result.write_text('actual advertised HMP screendump; not an in-game proof\n')
    except Exception as e:result.write_text(str(e)+'\n')

def main():
    a=argparse.ArgumentParser()
    for k in ('bootrom','bios','eeprom','hdd','iso'):
        a.add_argument('--'+k,required=True);a.add_argument('--'+k+'-sha256',required=True)
    a.add_argument('--xemu',required=True);a.add_argument('--map-file',required=True)
    a.add_argument('--record-words',type=int,required=True);a.add_argument('--run-dir',required=True)
    a.add_argument('--boot-screen-after',type=int,default=0,help='attempt one advertised actual display capture if no native entry after this many seconds');a.add_argument('--timeout',type=int,default=300);a.add_argument('--actual-art-record',type=int);a.add_argument('--actual-ui-record',action='store_true');a.add_argument('--actual-logo-record',action='store_true');a.add_argument('--actual-video-record',action='store_true')
    a.add_argument('--actual-normal-main-record',action='store_true',help='validate opt-in natural normal route through actual video EOF and fully faded Main title; retain real intermediate receipt without screenshot detour')
    a.add_argument('--normal-stall-stack-sampling',action='store_true',help='read actual guest stack using the sole existing QMP connection after repeated identical source records; no guest state change')
    p=a.parse_args()
    if p.normal_stall_stack_sampling and not p.actual_normal_main_record:a.error('stack sampling requires actual normal continuation')
    if p.actual_normal_main_record and p.record_words not in (560,576):a.error('natural Main route requires exact 560/576-word native root record')
    inputs={k:verify(getattr(p,k),getattr(p,k+'_sha256')) for k in ('bootrom','bios','eeprom','hdd','iso')}
    if inputs['bootrom'].stat().st_size!=512 or inputs['eeprom'].stat().st_size!=256 or inputs['bios'].stat().st_size not in (262144,524288,1048576):raise ValueError('invalid authorized firmware input geometry')
    if not 2<=p.record_words<=2048:raise ValueError('invalid diagnostic record extent')
    addr=map_address(p.map_file,'_marvel_smoke_record')
    run=Path(p.run_dir).resolve();run.mkdir(mode=0o700,parents=True,exist_ok=False)
    disk=run/'disk.qcow2';eeprom=run/'eeprom.bin'
    shutil.copyfile(inputs['hdd'],disk);shutil.copyfile(inputs['eeprom'],eeprom)
    config=run/'xemu.toml'
    config.write_text('[general]\nshow_welcome = false\n[general.updates]\ncheck = false\n[sys]\nmem_limit = "64"\n[sys.files]\n'+''.join(k+' = '+json.dumps(str(v))+'\n' for k,v in [('bootrom_path',inputs['bootrom']),('flashrom_path',inputs['bios']),('hdd_path',disk),('dvd_path',inputs['iso']),('eeprom_path',eeprom)]))
    env=dict(os.environ,SDL_VIDEODRIVER='offscreen',LIBGL_ALWAYS_SOFTWARE='1',SDL_AUDIODRIVER='dummy')
    for k,leaf in [('XDG_CONFIG_HOME','config'),('XDG_DATA_HOME','data'),('XDG_CACHE_HOME','cache')]:
        d=run/leaf;d.mkdir();env[k]=str(d)
    xemu=Path(p.xemu).resolve()
    with (run/'xemu.log').open('wb') as stderr,(run/'qmp-stdio.log').open('wb') as log:
        process=subprocess.Popen([str(xemu),'-config_path',str(config),'-qmp','stdio'],env=env,stdin=subprocess.PIPE,stdout=subprocess.PIPE,stderr=stderr)
        q=Qmp(process,log)
        try:
            first=q.recv(time.monotonic()+30)
            if 'QMP' not in first:raise RuntimeError('QMP handshake missing')
            q.ask('qmp_capabilities')
            (run/'query-block.json').write_text(json.dumps(q.ask('query-block'),indent=2))
            started=time.monotonic();end=started+p.timeout;last=None;boot_screen_attempted=False;stagnant=0
            while time.monotonic()<end:
                try:r=q.words(addr,p.record_words,virtual=True)
                except (ValueError,RuntimeError):r=[0]*p.record_words
                stagnant=stagnant+1 if r==last and r[0]==0x4d415256 and r[1]==0x424f4f54 and r[3]>=25 else 0
                last=r
                if p.normal_stall_stack_sampling and stagnant>=20 and stagnant%20==0:
                    # Same sole QMP stream. Stack addresses are actual sampled
                    # guest registers; the CPU is not stopped or modified.
                    # Reads are sequential, not an atomic thread snapshot.
                    regs=q.hmp('info registers')
                    sample={'repeat_count':stagnant+1,'source_elapsed':r[379],'registers':regs,'sequential_stack_reads':{}}
                    for reg in ('ESP','EBP'):
                        match=re.search(r'\b'+reg+r'=([0-9a-fA-F]{8})',regs)
                        if match:
                            ptr=int(match.group(1),16)
                            if 0x1000<=ptr<=0xffffffe0:
                                try:sample['sequential_stack_reads'][reg]={'virtual':ptr,'words':q.hmp(f'x /24wx 0x{ptr:x}')}
                                except (RuntimeError,ValueError,TimeoutError) as e:sample['sequential_stack_reads'][reg]={'virtual':ptr,'error':str(e)}
                    with (run/'normal-stall-observed-stacks.jsonl').open('a') as f:f.write(json.dumps(sample)+'\n')
                if p.actual_normal_main_record and r[0]==0x4d415256 and r[2]==0x4e424c31:
                    # Observe immutable, completed intermediate fields from the
                    # same running guest. These are not terminal claims or
                    # captures; the guest alone controls source progression.
                    stage={}
                    if r[472]==1 and r[473] and r[475]==480*270 and r[477]:
                        stage['logo']={'frame':r[473],'checksum':r[474],'pixels':r[475],'source_index':r[476],'draws':r[477]}
                    if r[481]==1 and r[478] and (r[479] or r[480]) and r[482] and r[484]==480*270:
                        stage['video']={'expected_frames':r[478],'expected_pcm_frames':r[479]|(r[480]<<32),'frame':r[482],'checksum':r[483],'pixels':r[484]}
                    if 'video' in stage and r[485]==1: stage['video']['native_natural_eof_observed']=True
                    if stage:
                        (run/'normal-source-live-progress.json').write_text(json.dumps(dict(observed_nonterminal=r[1]==0x424f4f54,phase=r[3],**stage),indent=2))
                if p.boot_screen_after>0 and not boot_screen_attempted and r[0]!=0x4d415256 and time.monotonic()-started>=p.boot_screen_after:
                    boot_screen_attempted=True;actual_boot_screen(q,run,'before-native-entry')
                if r[0]==0x4d415256 and r[1] in (0x4c4f4144,0x4641494c):
                    (run/'record.json').write_text(json.dumps(dict(address=addr,words=r,actual_virtual_to_physical=q.hmp(f'gva2gpa 0x{addr:x}')),indent=2))
                    if p.actual_art_record is not None:
                        i=p.actual_art_record
                        if i+17<len(r) and r[i]==0x41525431 and r[i+17]==1:
                            try:capture(q,p,run)
                            except Exception as e: (run/'framebuffer-error.txt').write_text(str(e))
                    if p.actual_ui_record and len(r)==72 and r[1]==0x4c4f4144 and r[2]==8 and r[3] in (0x4d415031,0x48455231) and r[45]==1 and r[46]==480 and r[47]==270 and r[48]>0:
                        try:capture(q,p,run)
                        except Exception as e:(run/'framebuffer-error.txt').write_text(str(e))
                    if p.actual_logo_record and len(r)==32 and r[1]==0x4c4f4144 and r[2]==5 and r[3]==0x4c4f4731 and r[19]==480 and r[20]==270 and r[21]>0:
                        try:capture(q,p,run)
                        except Exception as e:(run/'framebuffer-error.txt').write_text(str(e))
                    if p.actual_video_record and len(r)==32 and r[1]==0x4c4f4144 and r[2]==6 and r[3]==0x56494431 and r[19]==480 and r[20]==270 and r[21]>0:
                        try:capture(q,p,run)
                        except Exception as e:(run/'framebuffer-error.txt').write_text(str(e))
                    if p.actual_normal_main_record and r[1]==0x4c4f4144:
                        pcm=r[479]|(r[480]<<32)
                        if not (r[2]==0x4e424c31 and r[3]==29 and r[299] and r[300]==2 and
                                not r[302] and not r[303] and r[308]==0 and r[368]==r[299] and
                                r[472]==r[481]==r[485]==r[486]==1 and r[473] and r[482] and r[487] and
                                r[475]==r[484]==r[489]==480*270 and r[478] and pcm and
                                r[490]==r[478] and r[491] and r[492] and r[493] and
                                r[494]==r[495]==r[500]==r[501]==r[502]==r[503]==r[504]==r[505]==1 and
                                (r[496]|(r[497]<<32))==pcm and (r[498]|(r[499]<<32))==pcm and
                                not any(r[506:511]) and r[487]==r[367] and r[488]==r[365] and r[489]==r[366]):
                            raise ValueError('LOAD missing exact natural normal Main receipt; no normal-title claim')
                        (run/'normal-main-source-receipt.json').write_text(json.dumps(dict(logo_completed_frame=r[473],video_completed_frame=r[482],video_native_frames=r[490],video_native_pcm_frames=pcm,video_natural_eof=True,main_title_completed_frame=r[487],main_title_checksum=r[488],main_pixels=r[489]),indent=2))
                        try:capture(q,p,run)
                        except Exception as e:(run/'framebuffer-error.txt').write_text(str(e))
                    if len(r) in (380,400,512,544,560,576) and r[1]==0x4c4f4144 and r[2]==0x4e424c31 and r[3]==26 and r[299]!=0 and r[300]==0 and r[302]==0 and r[303]==0 and r[305]>0 and r[306]>0 and r[308]==0 and r[366]>0 and r[367]>0 and r[368]==r[299]:
                        try:capture(q,p,run)
                        except Exception as e:(run/'framebuffer-error.txt').write_text(str(e))
                    print('LOAD' if r[1]==0x4c4f4144 else 'FAIL',str(run/'record.json'));return
                if r[1]!=0x4c4f4144:
                    (run/'last-monitor.txt').write_text(q.hmp('info registers')+'\n'+q.hmp('info status')+'\n'+q.hmp(f'x /4wx 0x{addr:x}')+'\n'+q.hmp(f'gva2gpa 0x{addr:x}'))
                time.sleep(2)
            if not p.actual_normal_main_record:actual_boot_screen(q,run,'actual-qemu-display')
            (run/'timeout-record.json').write_text(json.dumps(dict(address=addr,words=last),indent=2))
            raise TimeoutError('native diagnostic timed out; no completion claimed')
        finally:
            try:q.ask('quit',seconds=5)
            except Exception:pass
            try:process.wait(timeout=5)
            except subprocess.TimeoutExpired:process.terminate();process.wait()
if __name__=='__main__':main()
