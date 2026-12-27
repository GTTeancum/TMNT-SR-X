#!/usr/bin/env python3
"""Exact archived engine-only staged source preview, never an actual native build.
Apply only actual source/include hunks in documented order. A failed exact
forward/reverse receipt stops; no generic fallback. Experiment owners and
platform root remain separate prerequisites to coherent native compile.
"""
from pathlib import Path
import argparse,subprocess,re,hashlib
p=argparse.ArgumentParser();p.add_argument('canonical',type=Path);p.add_argument('staged',type=Path);a=p.parse_args()
src=a.canonical/'experiments/marvel';stage=a.staged
assert (stage/'.tmnt-xbox-stage').read_text().strip()=='TMNT-RS-X staged engine local co-op'
base=['stage01-native-product-path.unified','stage01-original-product-session-launch','stage01-native-product-version-settings','fx-original-detached-carrier','stage01-product-metadata-native-read','stage01-native-cinematic-metadata','stage01-eager-cutscene-native-kinds','stage01-story-retained-global-source','stage01-intro-active-room','typed-catalog-retained-row-tail','animator-v4-authored-messages-loop','stage01-native-anim-retained-extent','stage01-original-runtime-disposition-gate','stage01-original-wave-actor-dispatch','stage01-original-scene-frame-dispatch','level01-required-decor-native-owner.unapplied.patch','level01-original-basic-flat-draw','level01-product-original-stage-render','particle-original-eager-lifecycle','stage01-original-basic-preinit-shell']
eager=['stage01-native-static-scene-roles','stage01-eager-cutscene-retention','room-owner-native-scene-roles','live-character-before-reset','live-character-original-pool-clone','isolated-live-class-proof','enemy-eager-local-settings','stage01-native-sound-trigger-contact','room-owner-native-sound-trigger','source-registry-local-class-scope','native-class-batch-local-scope','newspaper-physical-allocation','enemy-reset-original-visit-order','enemy-spawn-fsm-states','newspaper-loose-authored-guid','scoped-native-character-factory-capacity','eager-source-paused-components','native-class-batch-reached-progress','newspaper-reached-spawn-progress','stage01-eager-cutscene-reader','stage01-native-enemy-spawner-kind','stage01-camera-effects-owner','room-owner-original-draw','stage01-native-explicit-start','native-cinematic-no-stock-fallback.rebased']
r29=['camera-native-original-shell','original-camera-controller-authority.rebased','original-cinematic-class-shell.rebased','animator-v4-source-sound-id-qualification','level01-original-animated-priority','level01-native-basic-class-draw-access','level01-actual-source-camera-viewport','level01-original-basic-shadow-floor','stage01-original-gameobject-invalidation','level01-original-basic-source-invalidation','marvel-fallen-hero-native-kind','original-particle-start-emitter-parent','original-pooled-particle-instance-lifecycle','stage01-original-product-shell-loader','stage01-retained-original-product-mount','stage01-original-product-logical-viewport','stage01-original-camera-repeat-reset']
def sections(name,phase):
 f=src/(name if name.endswith('.patch') else name+'.opt-in.patch')
 if not f.is_file():raise RuntimeError('missing exact canonical patch '+str(f))
 raw=f.read_text();lines=raw.splitlines(keepends=True);out=[]
 starts=[i for i,l in enumerate(lines) if l.startswith('--- a/')]
 for i,start in enumerate(starts):
  target=lines[start].split('\t',1)[0].strip()[6:]
  if not target.startswith(('source/','include/')):continue
  # Original archived base selects enum-only prefix for eager cutscene; the
  # source/cutscene.c part is reached later by stage01-eager-cutscene-reader.
  if phase=='base' and name=='stage01-eager-cutscene-native-kinds' and target=='source/cutscene.c':continue
  end=starts[i+1] if i+1<len(starts) else len(lines)
  body=lines[start:end]
  # Strip the start of next Git diff metadata, not a hunk or source body.
  for j,l in enumerate(body[1:],1):
   if l.startswith(('diff --git ','diff -ruN ')):
    body=body[:j];break
  out.append((target,''.join(body)))
 return out
def trial(s,args):return subprocess.run(['patch','--batch','--fuzz=0','-p1','-d',str(stage),*args],input=s,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
done=0;present=0
for phase,chain in [('base',base),('eager',eager),('r29',r29),('r31-r32',['original-context-loading-atomic'])]:
 for name in chain:
  for target,chunk in sections(name,phase):
   got=trial(chunk,['--forward','--dry-run'])
   if got.returncode==0:
    a=trial(chunk,['--forward']);assert a.returncode==0,a.stdout
    done+=1;print('APPLIED',phase,name,target,flush=True)
   elif trial(chunk,['-R','--dry-run']).returncode==0:
    present+=1;print('EXACT_PRESENT',phase,name,target,flush=True)
   else:raise RuntimeError('exact source conflict '+phase+' '+name+' '+target+'\n'+got.stdout)
print('engine source preview exact sections applied',done,'already exact',present,'not full ABI or compile')
