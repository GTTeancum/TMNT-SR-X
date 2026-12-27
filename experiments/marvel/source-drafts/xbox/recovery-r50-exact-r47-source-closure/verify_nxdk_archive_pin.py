#!/usr/bin/env python3
"""Actual official public source pin + exact installed archive source readback.
Do not synthesize .git metadata or bypass private repository access.
"""
import hashlib,pathlib,sys,subprocess,tarfile,os,re
t=pathlib.Path(sys.argv[1]).resolve();n=t/'nxdk';meta=t/'nxdk-public-pin-metadata'
pin='848bc0e9b4cfbc07905b95acd63d7a08f82f89dc'
archives=[
 ('lib/libcxx','3111bbf75a5f89d382c7f3366a166b662d43048a','7e99ca4541feaa4952094667450b07bb5e028025dee53fd98f524e0a17037063'),
 ('lib/libjpeg/libjpeg-turbo','166e34213e4f4e2363ce058a7bcc69fd03e38b76','c665a4e2b316456a8d7c6545a8a4b6548cdff7bfecf085e6d1275d7db6163c3f'),
 ('lib/libpng/libpng','a40189cf881e9f0db80511c382292a5604c3c3d1','ed747514984fddf095142aa85e983111f13d64b877b1065ed0d990f7adb31eb7'),
 ('lib/net/lwip','77dcd25a72509eb83f72b033d219b1d40cd8eb95','85a09ebe68c260d4876e800220588e5a0b624266c994cc25da978210c2813f14'),
 ('lib/pdclib','9d257524e20e3e1ac90163b37f07702053e36321','a00af1fdd3b28213206437743725445373424cbed6c28c6fe2bad9eab6a8c0e8'),
 ('lib/sdl/SDL2','2554902f7bbf469449216ee25f88016421271cd8','68ad1451c25c5a356e735c300aba55a4891f0b6251e2fd9b2de6cd073acf16b0'),
 ('lib/sdl/SDL2_image','ab2a9c602623193d61827ccd395302d92d90fc38','246fd1907bb20b8faaa8b4960e5db1aa83629aa3b95ef95e4c7b5fbf258deae7'),
 ('lib/sdl/SDL_ttf','200901a8f55bcf7aa031157f53a575c942d2b7aa','9a8aa5cc2fdedef77da607dc3cb4cf6f764a766195a9d84c897b8b482b1b5a4e'),
 ('lib/usb/libusbohci','6a0c5fefbcd9db53f4a27ee10df99f93d5bce745','2f1703c9367a032bc1c6ef7ab1792cf3eaac83e699b45906e9aab31fd6a5b791'),
 ('lib/zlib/zlib','51b7f2abdade71cd9bb0e7a373ef2610ec6f9daf','d9e270d46252734aa49770fbc544125391617956266f220bd63216c834f3a522'),
 ('tools/extract-xiso','b72e5b60d598ec6df80534cda19cdcd4361aa18c','68789095f8a6011f0cd07ab5794909be867dc5f8448f062c503316e262f046a0')]
def digest(p):
 with p.open('rb') as f:return hashlib.file_digest(f,'sha256').hexdigest()
def git(*cmd):return subprocess.check_output(['git','-C',str(meta),*cmd])
assert git('rev-parse','FETCH_HEAD').decode().strip()==pin
assert digest(t/'nxdk-pinned.tar.gz')=='6aec5af4ca388f1ce9f28281966de2f98e6799e507aac83eae380e7d41c0930e'
links={};root_count=0
for row in git('ls-tree','-rz','FETCH_HEAD').split(b'\0'):
 if not row:continue
 header,path=row.split(b'\t',1);mode,kind,h=header.decode().split(' ');rel=path.decode();f=n/rel
 if kind=='commit':links[rel]=h;continue
 assert kind=='blob'
 if mode=='120000':assert f.is_symlink(),rel;b=os.readlink(f).encode()
 else:assert f.is_file() and not f.is_symlink(),rel;b=f.read_bytes()
 assert hashlib.sha1(b'blob '+str(len(b)).encode()+b'\0'+b).hexdigest()==h,rel
 if mode=='100755':assert os.access(f,os.X_OK),rel
 root_count+=1
assert links=={p:s for p,s,_ in archives}
print('Actual official Git commit',pin,'root tracked source files exact',root_count,'gitlinks',len(links))
count=0
for i,(rel,subpin,h) in enumerate(archives):
 f=t/f'submodule-{i}.tar.gz';assert digest(f)==h,rel;num=0
 with tarfile.open(f,'r:gz') as tar:
  for m in tar:
   pp=pathlib.PurePosixPath(m.name);assert not pp.is_absolute() and '..' not in pp.parts
   assert pp.parts and pp.parts[0].endswith('-'+subpin),(rel,m.name)
   if len(pp.parts)==1:continue
   q=n/rel/pathlib.Path(*pp.parts[1:])
   if m.isfile():
    assert q.is_file() and not q.is_symlink(),str(q)
    with tar.extractfile(m) as z: assert hashlib.file_digest(z,'sha256').hexdigest()==digest(q),str(q)
    if m.mode&0o111:assert os.access(q,os.X_OK),str(q)
    num+=1
   elif m.issym():assert q.is_symlink() and os.readlink(q)==m.linkname,str(q);num+=1
   elif m.isdir():assert q.is_dir(),str(q)
   else:raise ValueError('unexpected archive file type '+m.name)
 count+=num;print(rel,subpin,num,'exact archive source files')
print('All 11 source archives exact; installed submodule source files',count,'actual source pin verified')
