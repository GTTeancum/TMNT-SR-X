#!/usr/bin/env python3
"""Build a text-only restart anchor from an independently hash-verified assembled source tree."""
import argparse, hashlib, json, pathlib, os
P=pathlib.Path
ALLOWED={'.c','.h','.inl','.inc','.pica'}
def sha(b):return hashlib.sha256(b).hexdigest()
def git(b):return hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()
def safe(p):
 q=P(p)
 if q.is_absolute() or '..' in q.parts or not q.parts or q.suffix not in ALLOWED or q.parts[0] not in ('egr-stage','xbox'):raise ValueError(p)
 return q
def main():
 a=argparse.ArgumentParser();a.add_argument('--stage',required=True);a.add_argument('--base-anchor',required=True);a.add_argument('--base-stage',required=True);a.add_argument('--expected',required=True);a.add_argument('--pinned-source-paths',required=True,help='JSON mapping exact preexisting Git blob SHA to pinned repo path');a.add_argument('--ref',required=True);a.add_argument('--out',required=True);args=a.parse_args()
 root=P(args.stage);out=P(args.out);out.mkdir(parents=True,exist_ok=True)
 known=json.loads(P(args.pinned_source_paths).read_text())
 parent=P(args.base_anchor);base_stage=P(args.base_stage);parent_bytes=(parent/'ANCHOR.json').read_bytes();pm=json.loads(parent_bytes)
 if pm['expected_sha256']!='d78a0761e628730b481ca6eaf287dab53e44c6db51be2b6d1770313e03d862c5' or pm['record_count']!=2235:raise ValueError('parent anchor')
 base_index={}
 parent_count=0
 for part in pm['index_parts']:
  b=(parent/part['name']).read_bytes()
  if sha(b)!=part['sha256'] or len(b)!=part['size']:raise ValueError('parent index')
  for line in b.decode().splitlines():
   x=json.loads(line);f=base_stage/safe(x['path']);v=f.read_bytes()
   if sha(v)!=x['sha256'] or git(v)!=x['git_blob'] or len(v)!=x['size']:raise ValueError('parent source '+x['path'])
   base_index.setdefault(x['git_blob'],x['path']);parent_count+=1
 if parent_count!=pm['record_count']:raise ValueError('parent count')

 expected=P(args.expected).read_bytes();lines=expected.decode().splitlines()
 records=[];chunks=[];buf=bytearray();limit=180000
 def close():
  nonlocal buf
  if not buf:return
  fn=f'delta-source-{len(chunks):03d}.txt'; b=bytes(buf); b.decode('utf-8');(out/fn).write_bytes(b);chunks.append({'name':fn,'sha256':sha(b),'size':len(b)});buf=bytearray()
 def slices(b,path):
  nonlocal buf
  parts=[];start=0
  while start<len(b):
   head=f'\n\n===== SOURCE {path} BYTE {start} =====\n'.encode()
   if len(buf)+len(head)+4>limit:close()
   n=min(len(b)-start,limit-len(buf)-len(head))
   while start+n<len(b) and b[start+n]&0xc0==0x80:n-=1
   if n<=0:close();continue
   buf.extend(head);offset=len(buf);buf.extend(b[start:start+n])
   parts.append({'chunk':f'delta-source-{len(chunks):03d}.txt','offset':offset,'size':n});start+=n
   if len(buf)>=limit-4:close()
  return parts
 seen=set(); matched=0;delta=0;base_rows=0
 for l in lines:
  expect,path=l.split('  ',1); q=safe(path)
  if path in seen:raise ValueError('duplicate '+path)
  seen.add(path);f=root/q
  if f.is_symlink() or not f.is_file():raise ValueError(path)
  b=f.read_bytes();b.decode('utf-8')
  if sha(b)!=expect:raise ValueError('source hash differs '+path)
  g=git(b);mode='100755' if f.stat().st_mode&0o111 else '100644'
  r={'path':path,'sha256':expect,'git_blob':g,'size':len(b),'mode':mode}
  if g in base_index:
   r.update({'kind':'base_source','base_path':base_index[g]});base_rows+=1
  elif g in known:
   r.update({'kind':'pinned_blob','repo_path':known[g]});matched+=1
  else:
   r.update({'kind':'source_delta','parts':slices(b,path)});delta+=1
  records.append(r)
 close(); parts=[]
 for i in range(0,len(records),350):
  b=('\n'.join(json.dumps(x,separators=(',',':')) for x in records[i:i+350])+'\n').encode()
  fn=f'index-{len(parts):02d}.jsonl';(out/fn).write_bytes(b);parts.append({'name':fn,'sha256':sha(b),'size':len(b)})
 meta={'version':2,'parent_anchor_sha256':sha(parent_bytes),'parent_expected_sha256':pm['expected_sha256'],'base_rows':base_rows,'pinned_ref':args.ref,'expected_sha256':sha(expected),'record_count':len(records),'pinned_rows':matched,'delta_rows':delta,'index_parts':parts,'source_chunks':chunks}
 (out/'ANCHOR.json').write_text(json.dumps(meta,indent=2)+'\n')
 print(json.dumps({k:v for k,v in meta.items() if k not in ('index_parts','source_chunks')}|{'chunks':len(chunks),'index_parts':len(parts)}))
if __name__=='__main__':main()
