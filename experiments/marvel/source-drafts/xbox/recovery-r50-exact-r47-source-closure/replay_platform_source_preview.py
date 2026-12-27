#!/usr/bin/env python3
"""Exact Xbox-only archived native source preview through actual V19.
No product scene/physical input/writer or native compile.
"""
from pathlib import Path
import argparse,subprocess,re,hashlib,shutil
p=argparse.ArgumentParser();p.add_argument('canonical',type=Path);p.add_argument('output',type=Path);p.add_argument('v17',type=Path);p.add_argument('r47',type=Path);a=p.parse_args();src=a.canonical/'experiments/marvel';root=a.output
assert not root.exists();root.mkdir();shutil.copytree(a.canonical/'xbox',root/'xbox')
pre=['level01-native-completed-source-target','native-original-boot-renderer-state','original-pcm-xbox-mixer','original-layered-pcm-xbox-group','original-video-unit-pcm-clock','original-source-dsp-release-ramp','original-native-controller-sample','original-raw-pad-independent-neutral-gate','source-native-save-slot-readonly','original-native-settings-readonly']
post=['original-mission-map-native-line','original-exclusive-audio-source-endpoint','original-pre-renderer-native-input-storage','original-pre-renderer-input-worker-read','original-native-ugc-save-readonly','original-video-forced-sampler-unit-source','original-video-regain-focus-native-reapply']
later=['original-boot-custom-output-source-pass','original-video-custom-output-magnification','original-video-bounded-native-producer']
def sections(name):
 f=src/(name+'.opt-in.patch');assert f.is_file(),f
 lines=f.read_text().splitlines(keepends=True)
 starts=[i for i,l in enumerate(lines) if l.startswith(('--- a/','--- /dev/null'))]
 for i,start in enumerate(starts):
  assert lines[start+1].startswith('+++ '),(name,lines[start:start+2])
  target=lines[start+1].split('\t',1)[0].strip()[6:]
  if not target.startswith('xbox/'):continue
  end=starts[i+1] if i+1<len(starts) else len(lines);body=lines[start:end]
  for j,l in enumerate(body[1:],1):
   if l.startswith(('diff --git ','diff -ruN ')):body=body[:j];break
  yield target,''.join(body)
def trial(s,args):return subprocess.run(['patch','--batch','--fuzz=0','-p1','-d',str(root),*args],input=s,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
def apply(name,skip=None):
 for target,chunk in sections(name):
  if target==skip:continue
  got=trial(chunk,['--forward','--dry-run'])
  if got.returncode==0:
   done=trial(chunk,['--forward']);assert done.returncode==0,done.stdout
   print('APPLIED',name,target,flush=True)
  elif trial(chunk,['-R','--dry-run']).returncode==0:print('EXACT_PRESENT',name,target,flush=True)
  else:raise RuntimeError('exact platform source conflict '+name+' '+target+'\n'+got.stdout)
def check(m):
 rows=[l.split('  ',1) for l in m.read_text().splitlines() if '  xbox/' in l];bad=[]
 for h,p in rows:
  f=root/p
  if not f.is_file() or hashlib.sha256(f.read_bytes()).hexdigest()!=h:bad.append(p)
 print(m.name,'actual platform source SHA',len(rows)-len(bad),'/',len(rows),'mismatch',bad,flush=True)
 return bad
for k in pre:apply(k)
# Exact historical source header rebase from authenticated V17 reconstruction:
# retain previous already-selected completed source target declarations,
# insert six exact added native viewport declarations at the actual anchor.
name='stage01-original-native-viewport'
h=root/'xbox/render/render.h';text=h.read_text()
chunk=next(c for p,c in sections(name) if p=='xbox/render/render.h')
added=''.join(l[1:] for l in chunk.splitlines(keepends=True) if l.startswith('+') and not l.startswith('+++'))
anchor='size_t tmnxRenderAllocated(void);\n'
assert added.count('\n')==6 and text.count(anchor)==1 and added not in text
h.write_text(text.replace(anchor,anchor+added))
print('APPLIED exact documented six source declarations',name)
apply(name,skip='xbox/render/render.h')
for k in post:apply(k)
check(a.v17)
for k in later:apply(k)
check(a.r47)
