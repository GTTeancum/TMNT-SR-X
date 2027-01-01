"""The bosses' colours in the arcade games and on the NES, for Shredder's Revenge's sprites: which of a sprite's colours become which. What's
not listed (the outlines, the eyes) stays. By kind, as BOSSES in build_campaign.py: the same sprite may have others in each
game.

Only the campaigns' stages have them: a copy of the boss's converted set with other palettes, its sheets the same files."""
import struct

import numpy as np

HEAD = struct.Struct("<IHHHHHHIIIIII")   # (a set's, tools/pack_anims.py: its sheets, palette rows and groups the third to fifth)


def _pairs(text):
    return {int(a, 16): int(b, 16) for a, b in (pair.split(">") for pair in text.split())}


COLOURS = {
    # Shredder: a lilac tunic, a violet cape, white armour; dark legs
    0x0F: _pairs("7c8080>eebdee 4a535c>de83ee 4b504b>626262 272827>4a4a4a 30214e>8a30a0 9650bb>de83ee 513975>bd52d5 "
                 "3d3457>626262 6d7296>a4a4a4 a2a7c1>d5d5d5 dadada>f6f6f6"),
    0x10: _pairs("dfb494>e6ac7b ae726a>d58b62 804555>946200 bd4f39>d50000 75252b>940000 bb8511>f6cd00 7f6224>ac8b00 "
                 "ae52ac>d500a4 4b1a4a>940094 2c3338>1c1c1c 4e5756>4a4a4a f5ecfe>eeeeee abadc2>b4b4b4"),
    0x11: _pairs("b1bcc2>bdd5d5 797694>838394 efebac>eeb400 bd9b6c>c08a20 b17a5f>cd9473 76532d>8b5a00 453027>620000 "
                 "bd4f39>e67b73 75252b>bd525a 7f6224>8b5a00 bb8511>eeb400 d19d1f>f6cd40"),
    # General Traag: green stone, a blue helmet and boots
    0x1D: _pairs("e89d48>009473 b14a2e>005a5a 59290c>003838 ffe5c4>00bda4 cba684>007362 5db25d>008bee 2e7523>0062c5 "
                 "b6f486>00cdff 60676c>0062c5 41363a>004183"),
    # Granitor: blue, a purple helmet (his orange boots can't be: they share a colour with it)
    0x1E: _pairs("b2cddc>00bdff 6e74a4>007ab0 3d3863>003f78 302752>000052 e67c88>c050b0 9a3c6b>940073 f1aca2>ffa050 f3eef2>e6ffff"),
    # Baxter: red hair, purple skin, blue trousers, a purple waistcoat
    0x115: _pairs("f5ad47>ff1800 ab6e1f>941000 5f341e>5a0800 cc7fd0>e652ee 8d439b>7331bd 4e2661>310873 34363e>310873 4e5756>7331bd "
                  "4472aa>208bff 38406e>005abd 68b7b4>00cd10 2e6760>006a10 f5f2f2>d5d5d5 aaa29d>7b7b7b"),
    # Metalhead: an orange shell, blue steel
    0x116: _pairs("ba992b>ff9c00 fbe969>ffc040 9c6006>bd3900 e6e9f5>cdecf0 afb2dd>9ccdd5 7f7099>7b7bb4 43435c>393973 "
                  "6fae4b>08bd08 347229>108b00 004b31>004108"),
    # Leatherhead: a pink hat, bright green, blue trousers, an orange waistcoat
    0x177: _pairs("51dc7d>00d500 3f9058>009400 094d26>004a00 a45043>ff008b 58232e>8c0050 de8a45>ff60b0 4258a1>0000f6 283a7a>000094 "
                  "002249>000018 edc242>ffbd00 b07b00>e66200 8a4a00>9c2900 bddce9>d562f6 908da0>9c299c"),
    # Krang over the city: orange, not pink
    0x113: _pairs("ffcea6>ffbd62 e68967>ff8b39 93523c>943900 d93b29>ff4110 d94129>ff4110 9c141b>9c0000 cddce7>eeeeee "
                  "e3ab42>e67b00 ffeb69>ffcd00"),
    # Shredder in his Technodrome: a purple tunic, ice blue armour, maroon legs
    0x11D: _pairs("7c8080>9c29ff 4a535c>6a18c8 4b504b>94395a 272827>6a1031 30214e>18007b 513975>3a109a 9650bb>9c29ff "
                  "3d3457>0039d5 6d7296>00a4f6 a2a7c1>b4deff dadada>ffffff ffd199>ffa452 e68e6e>ee6200 9b444b>a41000"),
    # Tokka: violet, an orange belly, blue bands
    0x11B: _pairs("bfbd3f>b49cee 5b8157>625aa4 1c4740>31315a f9ce34>f69400 c17634>b86000 614321>834100 8085a6>107bcd 3d4c6f>3152b4 "
                  "c4d0d6>c5d5ff 8f7a71>625aa4 ead98c>ffffff"),
    # Rahzar: red fur, blue armour
    0x11C: _pairs("c17634>ee6a41 8d4518>bd5239 40210c>520031 f9ce34>ffffff 8085a6>0062e6 3d4c6f>6231bd 4e8bbd>0062e6 0f529a>6231bd "
                  "bfbd3f>6abd41 5b8157>00734a 1c4740>004a30"),
    0x141: _pairs("e7d26a>f6de00 d49442>d58300 8c5a0e>945200 f7be74>ffee60"),
    # The NES's, each of three colours there; the shades between are ours
    # Rocksteady: grey, a dark green shirt and boots, white trousers
    0x281: _pairs("b1bcc2>ababab 797694>707070 efebac>3e6a0c bd9b6c>244400 b17a5f>ffffff 76532d>b4b4b4 453027>626262 bd4f39>3e6a0c "
                  "75252b>244400 40141f>122400 d19d1f>f4f4f4 bb8511>ababab 7f6224>626262"),
    # Groundchuck: pink, cream armour and horns, dark green in between
    0x282: _pairs("d34e42>ff5dcf 8b2d43>b83a94 440b24>5c1a4a b1bfba>e9e681 6e7076>a89c4c e5eaea>fffdd0 4e5756>5c5a24 323b40>244400 "
                  "5a8de8>4c7a14 4d4f96>244400 212346>122400 2a7200>3e6a0c 23401e>244400"),
}


COLOURS[0x114] = COLOURS[0x113]   # (he again)


def as_drawn(palette):
    """RGBA colours as the converter leaves them (tools/pack_anims.py): five bits a channel; a translucent one's own"""
    five, alpha = palette[..., :3] >> 3, palette[..., 3:4].astype(np.float64)
    partial = (alpha > 0) & (alpha < 255)
    straight = np.clip(np.round(palette[..., :3] * 255.0 / np.maximum(alpha, 1)), 0, 255).astype(np.uint8)
    out = np.where(palette[..., 3:4] > 0, 255, 0).astype(np.uint8).repeat(4, -1)
    out[..., :3] = np.where(partial, straight, five << 3 | five >> 2)
    out[..., 3] = np.where(partial[..., 0], palette[..., 3], out[..., 3])
    return out


def _drawn(colour):
    return tuple(as_drawn(np.array([colour >> 16, colour >> 8 & 255, colour & 255, 255], np.uint8))[:3].tolist())


def pack(data, art, kind):
    """The boss's set (art: its animations' path) in his arcade colours; its path"""
    if kind not in COLOURS:
        return art
    source = data / "anim" / (art.replace("\\", "/") + ".anm")
    blob = bytearray(source.read_bytes())
    head = HEAD.unpack_from(blob)
    at, size = HEAD.size + 4 * head[2], max(head[3], 1) * head[4] * 1024
    table = np.frombuffer(blob, np.uint8, size, at).reshape(-1, 4).copy()
    was = table.copy()
    for old, new in COLOURS[kind].items():
        these = (was[:, :3] == _drawn(old)).all(1) & (was[:, 3] > 0)
        if not these.any():
            raise SystemExit(f"{source} has no color {old:06x}")
        table[these, :3] = _drawn(new)
    blob[at:at + size] = table.tobytes()
    name = f"Arcade\\Bosses\\{source.stem}_{0x113 if kind == 0x114 else kind:02x}"
    out = data / "anim" / (name.replace("\\", "/") + ".anm")
    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(blob)
    return name
