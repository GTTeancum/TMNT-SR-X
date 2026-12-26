#!/usr/bin/env python3
"""Replay explicit documented patches by file only; exact forward or reverse check, log unresolved without mutation."""
import argparse,pathlib,re,subprocess
p=argparse.ArgumentParser();p.add_argument('root');p.add_argument('patch_dir');p.add_argument('names',nargs='+');a=p.parse_args();root=pathlib.Path(a.root);base=pathlib.Path(a.patch_dir); conflicts=[]
for name in a.names:
 path=base/(name if name.endswith('.patch') else name+'.opt-in.patch')
 if not path.is_file():print('MISSING',path);conflicts.append((name,'missing'));continue
 raw=path.read_text(); chunks=re.split(r'(?=^--- a/)',raw,flags=re.M);chunks=[x for x in chunks if x.startswith('--- a/')]
 for chunk in chunks:
  target=chunk.splitlines()[0][6:]; chunk=re.split(r'^diff (?:--git|-ur) ',chunk,flags=re.M)[0]; where=root.parent if root.name=='egr-stage' and target.startswith('xbox/') else root
  def trial(args):return subprocess.run(['patch','--batch','--fuzz=0','-p1','-d',str(where),*args],input=chunk,text=True,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
  f=trial(['--forward','--dry-run']);
  if f.returncode==0:
   y=trial(['--forward']); assert y.returncode==0,y.stdout;print('APPLIED',name,target)
  elif trial(['-R','--dry-run']).returncode==0:print('PRESENT',name,target)
  else:print('REVIEW',name,target);print(f.stdout.strip());conflicts.append((name,target))
print('UNRESOLVED',len(conflicts));[print('REVIEW_REQUIRED',*x) for x in conflicts]
