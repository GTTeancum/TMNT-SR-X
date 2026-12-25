#!/usr/bin/env python3
"""Original archive-specific default AssetPacks absence proof.
Only the user-authorized local archive and extracted tree are read.
No asset/payload output, no executable launch, no disc-subset inference.
MAPA metadata and temporary private receipt must remain outside Git.
"""
import argparse, ctypes as ct, ctypes.util, hashlib, json, stat, struct
from pathlib import Path, PurePosixPath
ARCHIVE_SHA="fae37d5dd701a75e320ee934674c8790c9e3da63b9461052558b1f18b07850d8"
ARCHIVE_BYTES=458875159
ROOT="Marvel Cosmic Invasion"
EXPECTED_FILES,EXPECTED_DIRS,EXPECTED_BYTES=3023,753,509833045
KEY="Content/AssetPacks"
def sha_file(path):
    h=hashlib.sha256();n=0
    with path.open("rb") as f:
        while b:=f.read(1024*1024):h.update(b);n+=len(b)
    return n,h.digest()
def clean(name,is_dir):
    if is_dir and name.endswith("/"):name=name[:-1]
    if "\\" in name or not name or name.startswith("/") or any(x in ("",".","..") for x in name.split("/")):
        raise ValueError("noncanonical original archive entry")
    p=PurePosixPath(name)
    if not p.parts or p.parts[0]!=ROOT:raise ValueError("unexpected archive root")
    return "." if len(p.parts)==1 else PurePosixPath(*p.parts[1:]).as_posix()
def original_inventory(path):
    lib=ct.CDLL(ctypes.util.find_library("archive") or "libarchive.so.13")
    def fn(n,restype,*argtypes):
        f=getattr(lib,n);f.restype=restype;f.argtypes=argtypes;return f
    ptr=ct.c_void_p
    new=fn("archive_read_new",ptr)
    filt=fn("archive_read_support_filter_all",ct.c_int,ptr)
    fmt=fn("archive_read_support_format_7zip",ct.c_int,ptr)
    op=fn("archive_read_open_filename",ct.c_int,ptr,ct.c_char_p,ct.c_size_t)
    nxt=fn("archive_read_next_header",ct.c_int,ptr,ct.POINTER(ptr))
    pathname=fn("archive_entry_pathname",ct.c_char_p,ptr)
    filetype=fn("archive_entry_filetype",ct.c_uint,ptr)
    extent=fn("archive_entry_size",ct.c_int64,ptr)
    hardlink=fn("archive_entry_hardlink",ct.c_char_p,ptr)
    symlink=fn("archive_entry_symlink",ct.c_char_p,ptr)
    read=fn("archive_read_data",ct.c_ssize_t,ptr,ptr,ct.c_size_t)
    free=fn("archive_read_free",ct.c_int,ptr)
    archive=new()
    if not archive:raise RuntimeError("libarchive unavailable")
    rows={};buf=ct.create_string_buffer(1024*1024);entry=ptr()
    try:
        if filt(archive)!=0 or fmt(archive)!=0 or op(archive,str(path).encode(),1024*1024)!=0:
            raise RuntimeError("authorized original archive open failed")
        while True:
            r=nxt(archive,ct.byref(entry))
            if r==1:break
            if r!=0:raise ValueError("original archive header error")
            typ=filetype(entry)
            if typ not in (stat.S_IFREG,stat.S_IFDIR) or hardlink(entry) or symlink(entry):
                raise ValueError("nonordinary original archive member")
            k=clean(pathname(entry).decode("utf-8"),typ==stat.S_IFDIR)
            if k in rows:raise ValueError("duplicate canonical archive path")
            if typ==stat.S_IFDIR:
                if extent(entry)!=0:raise ValueError("nonempty original directory")
                rows[k]=(b"D",0,bytes(32))
            else:
                h=hashlib.sha256();n=0
                while True:
                    r=read(archive,buf,len(buf))
                    if r<0:raise ValueError("original archive payload read error")
                    if not r:break
                    h.update(buf.raw[:r]);n+=r
                if n!=extent(entry):raise ValueError("original archive payload extent changed")
                rows[k]=(b"F",n,h.digest())
    finally:
        if free(archive)!=0:raise RuntimeError("original archive close error")
    return rows
def extracted_inventory(root):
    if root.is_symlink() or not root.is_dir() or root.name!=ROOT:raise ValueError("wrong original extracted tree")
    rows={".":(b"D",0,bytes(32))}
    for p in root.rglob("*"):
        if p.is_symlink():raise ValueError("nonordinary extracted member")
        k=p.relative_to(root).as_posix()
        if p.is_dir():rows[k]=(b"D",0,bytes(32))
        elif p.is_file():n,h=sha_file(p);rows[k]=(b"F",n,h)
        else:raise ValueError("nonordinary extracted item")
    return rows
def produce(archive,root,out,receipt):
    if archive.is_symlink() or out.exists() or receipt.exists():raise ValueError("wrong original/private output")
    size,h=sha_file(archive)
    if size!=ARCHIVE_BYTES or h.hex()!=ARCHIVE_SHA:raise ValueError("wrong actual original archive digest")
    rows=original_inventory(archive);actual=extracted_inventory(root)
    if rows!=actual:raise ValueError("archive/extracted full source inventory differs")
    files=sum(v[0]==b"F" for v in rows.values());dirs=sum(v[0]==b"D" for v in rows.values());total=sum(v[1] for v in rows.values())
    if (files,dirs,total)!=(EXPECTED_FILES,EXPECTED_DIRS,EXPECTED_BYTES):raise ValueError("wrong actual source inventory extent")
    if any(k.casefold()==KEY.casefold() or k.casefold().startswith(KEY.casefold()+"/") for k in rows):
        raise ValueError("actual original AssetPacks folder not absent")
    inv=hashlib.sha256()
    for path,(kind,n,dig) in sorted(rows.items(),key=lambda x:x[0].encode("utf-8")):
        b=path.encode("utf-8");inv.update(kind+struct.pack("<I",len(b))+b+struct.pack("<Q",n)+dig)
    if sha_file(archive)!=(size,h):raise ValueError("actual source archive changed")
    b=KEY.encode("ascii");blob=b"MAPA"+struct.pack("<I",1)+h+inv.digest()+struct.pack("<IIQQI",files,dirs,total,size,len(b))+b+struct.pack("<I",1)
    assert len(blob)==122
    out.write_bytes(blob)
    r={"archive_sha256":h.hex(),"archive_bytes":size,"inventory_sha256":inv.hexdigest(),"regular_files":files,"directories":dirs,"regular_bytes":total,"source_path":KEY,"source_absent":True,"manifest_sha256":hashlib.sha256(blob).hexdigest(),"manifest_bytes":len(blob)}
    receipt.write_text(json.dumps(r,indent=2)+"\n");print(json.dumps(r),flush=True)
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for n in ("archive","extracted_root","private_manifest","private_receipt"):p.add_argument(n,type=Path)
    x=p.parse_args();produce(x.archive,x.extracted_root,x.private_manifest,x.private_receipt)
