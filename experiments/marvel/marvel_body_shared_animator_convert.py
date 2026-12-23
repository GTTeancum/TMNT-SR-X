"""Opt-in full original v3 shared Stage01 body Animator input conversion.

Four exact no-message, zero-loop source sets only. Reuses Wave's existing
strict source projection and stock writer. Private output and receipts must
stay outside the repository; a host readback does not prove live resource
owners, native sheet backing, actor creation or draw.
"""
import argparse
import json
import sys
import zlib
from pathlib import Path

HERE = Path(__file__).resolve().parent
KEYS = (
    "Animations/HUD/Special/Special",
    "Animations/HUD/Players/Players",
    "Animations/FX/Swap/Swap",
    "Animations/Players/Spiderman/WebPull/WebPull",
)

def convert(content_root, romfs, receipt_path, *, writer_tools, typed_helpers=None):
    sys.path.insert(0, str(Path(writer_tools).resolve()))
    if typed_helpers is not None:
        sys.path.insert(0, str(Path(typed_helpers).resolve()))
    import pack_anims
    import xnb
    from marvel_stage01_decor_animator_inputs import complete_stage01_decor_animator_inputs
    from marvel_body_shared_v3_receipts import verify_native_shared_body_tables
    root, out, receipt_path = Path(content_root).resolve(), Path(romfs).resolve(), Path(receipt_path).resolve()
    # Unique private output avoids stock writer's deliberate stale sheet
    # removal in another output tree. Never repack existing artifacts.
    out.mkdir(parents=True, exist_ok=False)
    if receipt_path.exists():
        raise ValueError("receipt destination already exists")

    def extent_for_texture(p):
        z = zlib.decompressobj(-15)
        data = z.decompress(Path(p).read_bytes(), 128 * 1024 * 1024)
        if not z.eof or z.unused_data or z.unconsumed_tail or not data:
            raise ValueError("invalid exact original source texture")
        img = xnb.load_texture(str(p))
        h, w = img.shape[:2]
        return (w, h)

    receipts = {}
    for key in KEYS:
        doc = complete_stage01_decor_animator_inputs(root, key, extent_for_texture)
        native = "anim/" + key + ".anm"
        (out / native).parent.mkdir(parents=True, exist_ok=True)
        pack_anims.pack_set(doc, str(root), str(out), native, {})
        source_palette = doc["originalPaletteKey"]
        palette = extent_for_texture(root / "Animations" / (source_palette.replace("\\", "/") + ".zxnb")) if source_palette else None
        receipts[key] = verify_native_shared_body_tables(
            out, native, doc, palette, shared_source_key=key)
    receipt_path.write_text(json.dumps(receipts, indent=2) + "\n")
    return receipts

if __name__ == "__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("content_root", type=Path)
    p.add_argument("private_romfs", type=Path)
    p.add_argument("private_receipt", type=Path)
    p.add_argument("--writer-tools", type=Path, default=HERE.parents[1] / "tools")
    p.add_argument("--typed-helpers", type=Path)
    a=p.parse_args()
    print("Complete shared sets with source/table receipts:", len(convert(
        a.content_root, a.private_romfs, a.private_receipt,
        writer_tools=a.writer_tools, typed_helpers=a.typed_helpers)))
