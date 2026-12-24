"""Actual original global AudioManager parameter metadata (ordinary FMOD banks).
Private manifest embeds exact source parameter identity/geometry; not DSP.
"""
import argparse,hashlib,json,struct,uuid
from pathlib import Path
from marvel_original_audio_scalar_mix import source_nodes
from marvel_fmod_source_event_catalog import read_string_bank
from marvel_fmod_source_sample_graph import Read
NAMES=('Pause','BossEnraged')
BANKS=('Master','MUS','SFX')
def produce(original_audio,maud):
    root=Path(original_audio)
    strings=(root/'Master.strings.bank').read_bytes()
    names=read_string_bank(strings)
    banks={name:(root/(name+'.bank')).read_bytes() for name in BANKS}
    tables={name:source_nodes(data,b'PRMS',b'PARM') for name,data in banks.items()}
    output=bytearray(struct.pack('<4sHHI32s',b'MPAR',1,0,len(NAMES),hashlib.sha256(maud).digest()))
    rows=[]
    for name in NAMES:
        g=names['parameter:/'+name].bytes_le
        raw=None;mask=0
        for k,bank in enumerate(BANKS):
            if g not in tables[bank]:continue
            h,fields=tables[bank][g];b=banks[bank]
            if [x.tag for x in fields]!=[b'PRMB',b'LIST'] or b[fields[1].start:fields[1].end]!=b'PRPS':
                raise ValueError('unqualified actual global parameter properties')
            r=b[h.start:h.end]
            if raw is not None and raw!=r:raise ValueError('inconsistent actual cross-bank parameter')
            raw=r;mask|=1<<k
        if raw is None:raise ValueError('missing actual global parameter')
        p=Read(raw);actual=p.take(16);flags,kind=p.u32(),p.u32();label=p.take(p.x16()).decode('utf8','strict')
        fields=struct.unpack('<5f',p.take(20));tail=p.take(6);p.end()
        expected=(1,0,(0.,1.,0.,0.,3.),5) if name=='Pause' else (9,0,(0.,1.,0.,0.,0.),3)
        if actual!=g or label!=name or (flags,kind,fields,mask)!=expected or tail!=bytes(6):
            raise ValueError('unexpected actual source parameter structure')
        h=hashlib.sha256(raw).digest();nb=name.encode('ascii')
        output+=struct.pack('<16s32sIII5fI',g,h,flags,kind,mask,*fields,len(nb))+nb
        rows.append(dict(name=name,guid=str(uuid.UUID(bytes_le=g)),flags=flags,type=kind,bank_mask=mask,minimum=fields[0],maximum=fields[1],default=fields[2],velocity=fields[3],seek=fields[4],source_raw_sha256=h.hex()))
    return bytes(output),dict(parameters=rows,source_banks={k:hashlib.sha256(v).hexdigest() for k,v in banks.items()},source_strings=hashlib.sha256(strings).hexdigest(),scope='Source global parameter registry and exact original range/default. No FMOD DSP automation/runtime parity.')
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--original-audio',type=Path,required=True);p.add_argument('--maud',type=Path,required=True);p.add_argument('--out',type=Path,required=True)
    p.add_argument('--receipt',type=Path,required=True);a=p.parse_args()
    out,receipt=produce(a.original_audio,a.maud.read_bytes());a.out.parent.mkdir(parents=True,exist_ok=True);a.out.write_bytes(out)
    a.receipt.write_text(json.dumps(receipt,indent=2)+'\n');print(f'{len(out)} bytes SHA256 {hashlib.sha256(out).hexdigest()}')
