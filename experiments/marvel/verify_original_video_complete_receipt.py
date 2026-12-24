"""Independent complete source/native receipt audit for corrected original video.
Pair with verify_original_video_native_readback and native_color_sample C
programs; exact hashes and source timing alone do not prove GPU residency.
"""
import argparse,hashlib,json,struct,wave
from pathlib import Path
from marvel_original_video_matching_pack import audit
def sha(p):
    with Path(p).open("rb") as f:return hashlib.file_digest(f,"sha256").hexdigest()
def verify(content,root,receipt,prior):
    d=json.loads(receipt.read_text())
    expected={"source_key":"Videos/MCI_IntroAnimation.ogv","native_video_key":"video/MCI_IntroAnimation.etc","native_audio_key":"video/MCI_IntroAnimation.wav","source_pts_key":"video/MCI_IntroAnimation.source-pts","frame_hash_key":"video/MCI_IntroAnimation.frame-sha256"}
    if any(d.get(k)!=v for k,v in expected.items()):
        raise ValueError("wrong exact canonical original/native resource key")
    if (d["source_bytes"],d["source_sha256"])!=(153718178,"077382a6650bde9127c744575baf94aa2c0742a180629948a4c8a9a9fb721567"):
        raise ValueError("actual original source identity differs")
    if (d["source_color_matrix"],d["source_yuv_range"],d["native_rgb_range"])!=("BT.709","limited","full"):
        raise ValueError("not the actual original shader family")
    if (d["source_duration_ticks"],d["source_images"],d["explicit_repeat_ticks"],d["source_pages"],d["source_headers"])!=(5979,5755,224,3917,3):
        raise ValueError("actual source delivered decoder outcome count")
    if d["source_decoder_version"]!="Xiph.Org libtheora 1.1 20090822 (Thusnelda)" or d["source_decoder_errors"] or d["source_ogg_holes"] or not d["source_page_eos"] or not d["source_physical_eof"]:
        raise ValueError("actual matching decoder EOF/error evidence")
    for stem in ("native_video","native_audio","source_pts","frame_hash"):
        p=root/d[stem+"_key"]
        if not p.is_file() or p.is_symlink() or p.stat().st_size!=d[stem+"_bytes"] or sha(p)!=d[stem+"_sha256"]:
            raise ValueError("changed actual native artifact")
    src=content/d["source_key"]
    if src.stat().st_size!=d["source_bytes"] or sha(src)!=d["source_sha256"]:
        raise ValueError("changed source original")
    report=root/"actual-decoder-repeat-private.log"
    if sha(report)!=d["actual_decoder_report_sha256"] or audit(report)!=audit(prior):
        raise ValueError("actual repeat matching source decoder audit")
    image_pts,holds,summary=audit(report)
    pts=(root/d["source_pts_key"]).read_bytes()
    if pts!=b"".join(struct.pack("<I",tick) for tick in image_pts):
        raise ValueError("actual native image timestamps differ from source")
    audio=root/d["native_audio_key"];pcm=hashlib.sha256();count=0
    with wave.open(str(audio),"rb") as a:
        if (a.getnchannels(),a.getsampwidth(),a.getframerate(),a.getnframes())!=(2,2,48000,4787200):
            raise ValueError("actual original audio geometry")
        while b:=a.readframes(65536):
            if len(b)%4:raise ValueError("partial actual PCM frame")
            pcm.update(b);count+=len(b)//4
    if count!=d["audio_frames"] or pcm.hexdigest()!=d["pcm_sha256"]:
        raise ValueError("actual original PCM changed")
    print("ACTUAL corrected complete native artifact/original source/decoder EOF and exact PCM receipt SHA PASS")
if __name__=="__main__":
    p=argparse.ArgumentParser(description=__doc__)
    for name in ("content","root","receipt","prior"):p.add_argument(name,type=Path)
    x=p.parse_args();verify(x.content,x.root,x.receipt,x.prior)
