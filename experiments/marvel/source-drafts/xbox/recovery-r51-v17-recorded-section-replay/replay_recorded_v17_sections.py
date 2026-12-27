#!/usr/bin/env python3
"""Replay actual documented R30–R44 V17 file occurrences, not blind all hunks.
Only exact forward or exact reverse. REVIEW is retained unresolved, never pass.
"""
from pathlib import Path
import re,subprocess,argparse
p=argparse.ArgumentParser();p.add_argument('root',type=Path);a=p.parse_args();r=a.root;s=r/'egr-stage';src=r/'experiments/marvel'
log=src/'V17-SOURCE-PATCH-ORDER.txt';section='';counts={'APPLIED':0,'PRESENT':0,'REVIEW':0};bad=[]
def trial(root,body,args):return subprocess.run(['patch','--batch','--fuzz=0','-p1','-d',str(root),*args],input=body,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
def exact_section(path,target):
 lines=path.read_text().splitlines(keepends=True);starts=[i for i,l in enumerate(lines) if l.startswith(('--- a/','--- base/','--- /dev/null'))];found=[]
 for i,k in enumerate(starts):
  if k+1>=len(lines) or not lines[k+1].startswith('+++ '):continue
  raw=lines[k+1].split('\t',1)[0].strip()[4:];name=raw.removeprefix('b/').removeprefix('new/')
  if name!=target:continue
  end=starts[i+1] if i+1<len(starts) else len(lines);c=lines[k:end]
  for j,l in enumerate(c[1:],1):
   if l.startswith(('diff --git ','diff -ruN ')):c=c[:j];break
  found.append(''.join(c))
 return found[0] if len(found)==1 else None
for line in log.read_text().splitlines():
 if line.startswith('### '):section=line[4:];continue
 if section.startswith('r29-'):continue
 m=re.match(r'^(APPLIED|PRESENT) ([\w.-]+) ((?:source|include|xbox|experiments)/[^\s]+)',line)
 if not m:continue
 old,name,target=m.groups();f=src/(name if name.endswith('.patch') else name+'.opt-in.patch')
 body=exact_section(f,target) if f.is_file() else None;root=r if target.startswith('xbox/') else s
 if not body:counts['REVIEW']+=1;bad.append((section,name,target,'exact documented section missing/ambiguous'));continue
 got=trial(root,body,['--forward','--dry-run'])
 if got.returncode==0:
  q=trial(root,body,['--forward']);assert q.returncode==0,q.stdout;counts['APPLIED']+=1;print('APPLIED',section,name,target)
 elif trial(root,body,['-R','--dry-run']).returncode==0:counts['PRESENT']+=1;print('EXACT_PRESENT',section,name,target)
 else:counts['REVIEW']+=1;bad.append((section,name,target,got.stdout.strip()));print('REVIEW_REQUIRED',section,name,target)
print('ACTUAL EXACT SECTION COUNTS',counts)
for b in bad:print('REVIEW_DETAIL',*b)
print('Unresolved exact source sections remain blockers; no coherent staged manifest or compile yet.')
