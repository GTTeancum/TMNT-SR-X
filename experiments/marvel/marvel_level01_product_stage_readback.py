"""Independent actual TSTG source occurrence readback, not room admission."""
import struct
from marvel_level01_static_texture_source_receipts import PREFIX

def verify_original_stage_append_rows(data,source,append_receipt,terrain_section,route):
    if not isinstance(data,bytes) or len(data)<64:return False
    h=struct.unpack_from("<IHHHHIIIIIIHH4BIIHHHHHH",data)
    magic,ver,sheets,layers,sets,images,pieces,sprites,anims,objects,strings=h[:11]
    palettes=h[-2]
    if magic!=0x47545354 or ver!=5 or len(append_receipt)!=sprites+anims+objects or        len(append_receipt)!=len(source.rows):return False
    start=64+sheets*4+(palettes*1024+((sheets+3)&~3) if palettes else 0)
    names=data[-strings:] if strings else b""
    def text(off):
        if not 0<=off<len(names):raise ValueError("invalid string")
        end=names.index(0,off);return names[off:end].decode("utf8","strict")
    try:
        priority_names=tuple(text(struct.unpack_from("<I",data,start+i*8)[0]) for i in range(layers))
        start+=layers*8
        set_names=tuple(text(struct.unpack_from("<I",data,start+i*4)[0]) for i in range(sets))
        start+=sets*4+images*12+pieces*16
        pos=start;seen=set();idx={"sprite":0,"anim":0,"object":0}
        for a in append_receipt:
            if a.role not in idx or a.index!=idx[a.role] or a.byte_offset!=pos or                not 0<=a.source_ordinal<len(source.rows) or a.source_ordinal in seen:return False
            idx[a.role]+=1;seen.add(a.source_ordinal);row=source.rows[a.source_ordinal]
            if row.guid!=a.guid:return False
            if a.role=="sprite":
                r=struct.unpack_from("<I7fBBH4B",data,pos);pos+=40
                if row.kind!=PREFIX+"TextureGameObjectReadWriter" or tuple(r[1:4])!=row.position or                    priority_names[r[8]]!=row.priority:return False
            elif a.role=="anim":
                r=struct.unpack_from("<HHI5f4B4B",data,pos);pos+=36
                if row.kind not in (PREFIX+"BasicAnimatedGameObjectReadWriter",PREFIX+"BasicShadowAnimatedGameObjectReadWriter") or                    tuple(r[3:6])!=row.position or not set_names[r[0]].startswith("anim/Animations/"):return False
            else:
                r=struct.unpack_from("<II3fBBH",data,pos);pos+=24
                if text(r[0])!=row.kind.removeprefix(PREFIX).removesuffix("ReadWriter") or text(r[1])!=row.name or                    tuple(r[2:5])!=row.position or r[6]!=(0 if row.starts_active else 8):return False
            expected=priority_names.index(row.priority) if row.priority in priority_names else priority_names.index("Default")
            if r[8 if a.role!="object" else 5]!=expected:return False
        if idx!={"sprite":sprites,"anim":anims,"object":objects}:return False
        rawroute=b"".join(struct.pack("<ff",*p) for p in route)
        return (len(seen)==len(source.rows) and data[pos:pos+len(terrain_section)]==terrain_section and
                data[pos+len(terrain_section):len(data)-strings]==rawroute)
    except (ValueError,IndexError,struct.error,UnicodeError):return False
