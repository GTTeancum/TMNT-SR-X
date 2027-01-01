#!/usr/bin/env python3
"""Build the original Xbox executable natively on Windows (no WSL, MSYS2, bash or make).

Needs, by default under <repo>/toolchain:
  llvm/   Clang/LLVM 19.1.7 for Windows (bin/ and lib/clang/19/include)
  nxdk/   XboxDev/nxdk at the pinned revision, with submodules
plus Visual Studio's C++ libraries (for the PC-side cxbe tool and tests) and Git for Windows.

  python xbox/tools/build_windows.py check            host tests, no Xbox SDK needed
  python xbox/tools/build_windows.py build            solo build
  python xbox/tools/build_windows.py build --local-coop

The nxdk checkout is never modified: its libraries are built in toolchain/nxdk-build.
Mirrors tools/build.sh and nxdk's own Makefiles; keep them in step.
"""
import argparse
from concurrent.futures import ThreadPoolExecutor
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

XBOX = Path(__file__).resolve().parents[1]
ROOT = XBOX.parent
PIN = "848bc0e9b4cfbc07905b95acd63d7a08f82f89dc"
SKIP = {"libctru_apt.c", "crash.c", "drawcall.c", "pal.c"}
LOW_PRIORITY = getattr(subprocess, "BELOW_NORMAL_PRIORITY_CLASS", 0)


def fail(message):
    raise SystemExit(f"error: {message}")


def run(cmd, env=None, cwd=None):
    r = subprocess.run([str(c) for c in cmd], env=env, cwd=cwd, stdout=subprocess.PIPE,
                       stderr=subprocess.STDOUT, creationflags=LOW_PRIORITY)
    return r.returncode, r.stdout.decode("utf-8", "replace")


def must(cmd, env=None, cwd=None):
    code, out = run(cmd, env, cwd)
    if code:
        fail(f"{Path(str(cmd[0])).name} failed ({code})\n{out[-6000:]}")
    return out


def newest(paths):
    def key(p):
        return [int(n) for n in re.findall(r"\d+", p.name)]
    return sorted(paths, key=key, reverse=True)


def msvc_env():
    """Visual Studio's x64 headers and libraries and a complete Windows SDK, found without vcvarsall."""
    pf86 = Path(os.environ.get("ProgramFiles(x86)", r"C:\Program Files (x86)"))
    vswhere = pf86 / "Microsoft Visual Studio/Installer/vswhere.exe"
    installs = []
    if vswhere.is_file():
        installs = must([vswhere, "-all", "-prerelease", "-products", "*", "-property", "installationPath"]).split("\n")
    tools = next((t for i in installs if i.strip()
                  for t in newest(Path(i.strip()).glob("VC/Tools/MSVC/*"))
                  if (t / "bin/Hostx64/x64/cl.exe").is_file() and (t / "lib/x64/libcmt.lib").is_file()), None)
    if not tools:
        fail("Visual Studio's x64 C++ compiler was not found")
    kits = pf86 / "Windows Kits/10"
    sdk = next((d.name for d in newest((kits / "Include").glob("10.*"))
                if (d / "ucrt/stdio.h").is_file() and (kits / "Lib" / d.name / "ucrt/x64/libucrt.lib").is_file()
                and (kits / "Lib" / d.name / "um/x64/kernel32.lib").is_file()), None)
    if not sdk:
        fail("No complete Windows SDK was found")
    env = dict(os.environ)
    inc, lib = kits / "Include" / sdk, kits / "Lib" / sdk
    env["INCLUDE"] = ";".join(map(str, [tools / "include", inc / "ucrt", inc / "um", inc / "shared"]))
    env["LIB"] = ";".join(map(str, [tools / "lib/x64", lib / "ucrt/x64", lib / "um/x64"]))
    env["PATH"] = f"{tools / 'bin/Hostx64/x64'};{env['PATH']}"
    return env


class Builder:
    def __init__(self, toolchain, jobs):
        self.llvm = toolchain / "llvm/bin"
        self.nxdk = toolchain / "nxdk"
        self.out = toolchain / "nxdk-build"
        self.jobs = jobs
        for tool in ("clang.exe", "lld-link.exe", "llvm-lib.exe", "llvm-ar.exe"):
            if not (self.llvm / tool).is_file():
                fail(f"Missing {self.llvm / tool}")

    # -- incremental steps ------------------------------------------------
    @staticmethod
    def stamp(cmd):
        return hashlib.sha256(json.dumps([str(c) for c in cmd]).encode()).hexdigest()

    def fresh(self, target, cmd, inputs):
        mark = target.with_name(target.name + ".cmd")
        if not (target.is_file() and mark.is_file() and mark.read_text() == self.stamp(cmd)):
            return False
        when = target.stat().st_mtime_ns
        return all(p.is_file() and p.stat().st_mtime_ns <= when for p in inputs)

    @staticmethod
    def depends(depfile):
        if not depfile.is_file():
            return None
        text = depfile.read_text(encoding="utf-8", errors="replace").replace("\\\n", " ").replace("\\\r\n", " ")
        text = text.split(": ", 1)[1] if ": " in text else ""
        return [Path(p.replace("\\ ", " ")) for p in re.findall(r"(?:\\ |\S)+", text)]

    def compile_all(self, items, label):
        """items: (source, object, flags). Compiles stale objects in parallel; returns the objects."""
        todo = []
        for src, obj, flags in items:
            dep = obj.with_suffix(".d")
            cmd = [self.llvm / "clang.exe", *flags, "-MD", "-MF", dep, "-c", src, "-o", obj]
            if src.suffix == ".s":
                cmd = [self.llvm / "clang.exe", *flags, "-c", src, "-o", obj]
                deps = [src]
            else:
                deps = self.depends(dep)
            if deps is None or not self.fresh(obj, cmd, deps):
                todo.append((src, obj, cmd))

        def one(job):
            src, obj, cmd = job
            obj.parent.mkdir(parents=True, exist_ok=True)
            code, out = run(cmd)
            if not code:
                obj.with_name(obj.name + ".cmd").write_text(self.stamp(cmd))
            return src, code, out

        bad = []
        with ThreadPoolExecutor(self.jobs) as pool:
            for src, code, out in pool.map(one, todo):
                if code:
                    bad.append(f"--- {src}\n{out[-3000:]}")
        if bad:
            fail(f"{label}: {len(bad)} of {len(todo)} files failed\n" + "\n".join(bad[:6]))
        print(f"  {label}: {len(todo)} compiled, {len(items) - len(todo)} up to date", flush=True)
        return [obj for _, obj, _ in items]

    def respond(self, target, tool, args, inputs):
        rsp = target.with_name(target.name + ".rsp")
        body = "\n".join(f'"{Path(p).as_posix()}"' for p in inputs)
        cmd = [self.llvm / tool, *args, f"-out:{target}", f"@{rsp}"]
        key = [*cmd, body]
        if self.fresh(target, key, [Path(p) for p in inputs]):
            return
        rsp.parent.mkdir(parents=True, exist_ok=True)
        rsp.write_text(body, encoding="utf-8")
        target.unlink(missing_ok=True)
        must(cmd)
        target.with_name(target.name + ".cmd").write_text(self.stamp(key))

    # -- nxdk --------------------------------------------------------------
    def base(self, cxx=False):
        lib = self.nxdk / "lib"
        flags = ["-target", "i386-pc-win32", "-march=pentium3", "-ffreestanding", "-nostdlib", "-fno-builtin"]
        if cxx:
            flags += [f"-I{lib / 'libcxx/include'}"]
        flags += [f"-I{lib}", f"-I{lib / 'xboxrt/libc_extensions'}", "-isystem", lib / "pdclib/include",
                  f"-I{lib / 'pdclib/platform/xbox/include'}", f"-I{lib / 'winapi'}",
                  f"-I{lib / 'xboxrt/vcruntime'}", "-Wno-builtin-macro-redefined", "-DNXDK", "-D__STDC__=1",
                  "-U__STDC_NO_THREADS__"]
        return flags + (["-fno-exceptions"] if cxx else [])

    def usb_flags(self):
        usb = self.nxdk / "lib/usb"
        return [f"-I{usb / 'libusbohci/inc'}", f"-I{usb / 'libusbohci_xbox'}",
                '-DUSBH_USE_EXTERNAL_CONFIG="usbh_config_xbox.h"']

    def library_sources(self):
        lib = self.nxdk / "lib"

        def listed(makefile, variable):
            """Read one source list from an nxdk Makefile, so the SDK stays the authority."""
            text = (lib / makefile).read_text(encoding="utf-8").replace("\\\n", " ")
            names = dict(re.findall(r"^(\w+)\s*:?=\s*(\S+)\s*$", text, re.M))
            names["NXDK_DIR"] = str(self.nxdk)
            # Lists inside optional ifneq blocks are off in the default SDK build and are not asked for here.
            found = []
            for value in re.findall(rf"^{variable}\s*[:+]?=\s*(.*)$", text, re.M):
                for word in value.split():
                    while re.search(r"\$[({](\w+)[)}]", word):
                        word = re.sub(r"\$[({](\w+)[)}]", lambda m: names[m[1]], word)
                    found.append(Path(word))
            if not found or any(not p.is_file() for p in found):
                fail(f"Could not read {variable} from {makefile}")
            return found

        pdc = lib / "pdclib"
        pdclib = sorted(pdc.glob("functions/**/*.c")) + sorted(pdc.glob("platform/xbox/**/*.c")) + \
            sorted(pdc.glob("platform/xbox/**/*.s"))
        sdl_make = (lib / "sdl/SDL2/Makefile.xbox").read_text(encoding="utf-8")
        sdl = sorted({p for pattern in re.findall(r"wildcard \$\(SDL2_DIR\)/(\S+?)\)", sdl_make)
                      if "src/test/" not in pattern for p in (lib / "sdl/SDL2").glob(pattern)})
        return {
            "libpdclib": pdclib,
            "winmm": listed("winapi/winmm/Makefile", "WINMM_SRCS"),
            "libwinapi": listed("winapi/Makefile", "WINAPI_SRCS"),
            "libnxdk_hal": listed("hal/Makefile", "HAL_SRCS"),
            "libnxdk": listed("nxdk/Makefile", "NXDK_SRCS"),
            "libnxdk_automount_d": listed("nxdk/Makefile", "NXDK_AUTOMOUNT_D_SRCS"),
            "libpbkit": listed("pbkit/Makefile", "PBKIT_SRCS"),
            "nxdk_usb": listed("usb/Makefile", "USB_CORE_SRCS") + listed("usb/Makefile", "USB_XBOX_SRCS"),
            "libxboxrt": listed("xboxrt/Makefile", "XBOXRT_SRCS"),
            "libzlib": listed("zlib/Makefile", "ZLIB_SRCS"),
            "libpng": listed("libpng/Makefile", "LIBPNG_SRCS"),
            "libjpeg": listed("libjpeg/Makefile", "LIBJPEG_TURBO_SRCS"),
            "libSDL2": sdl,
        }

    def sdk(self):
        head = must(["git", "-C", self.nxdk, "rev-parse", "HEAD"]).strip()
        if head != PIN:
            fail(f"This port expects nxdk {PIN}, found {head}")
        print("nxdk libraries")
        lib = self.nxdk / "lib"
        jpeg = lib / "libjpeg/libjpeg-turbo"
        extra = [f"-I{lib / 'winapi/winmm'}", *self.usb_flags(), f"-I{lib / 'zlib/zlib'}", "-DZ_SOLO",
                 f"-I{lib / 'libpng/libpng'}", f"-I{lib / 'libpng'}", "-isystem", jpeg, f"-I{lib / 'libjpeg'}",
                 f"-I{lib / 'net/lwip/src/include'}", f"-I{lib / 'net/nforceif/include'}", f"-I{lib / 'net/nvnetdrv'}",
                 f"-I{lib / 'sdl/SDL2/include'}", "-DXBOX"]
        assembler = ["-target", "i386-pc-win32", "-march=pentium3", "-nostdlib", f"-I{lib}", f"-I{lib / 'xboxrt'}"]
        items, members = [], {}
        for name, sources in self.library_sources().items():
            for src in sources:
                obj = self.out / "obj" / src.relative_to(self.nxdk).with_suffix(".obj")
                flags = assembler if src.suffix == ".s" else self.base(src.suffix == ".cpp") + extra
                if src.name == "vcruntime_typeinfo.cpp":
                    flags = flags + ["-fno-rtti"]
                items.append((src, obj, flags))
                members.setdefault(name, []).append(obj)
        self.compile_all(items, f"{len(members)} libraries")
        libs = [self.kernel_import()]
        for name, objects in members.items():
            target = self.out / f"{name}.lib"
            self.respond(target, "llvm-lib.exe", [], objects)
            libs.append(target)
        return libs, self.cxbe()

    def kernel_import(self):
        # llvm-dlltool is llvm-ar under another name.
        tool = self.out / "llvm-dlltool.exe"
        definition = self.nxdk / "lib/xboxkrnl/xboxkrnl.exe.def"
        target = self.out / "libxboxkrnl.lib"
        self.out.mkdir(parents=True, exist_ok=True)
        if not tool.is_file():
            shutil.copyfile(self.llvm / "llvm-ar.exe", tool)
        cmd = [tool, "-m", "i386", "-l", target, "-k", "-d", definition]
        if not self.fresh(target, cmd, [definition]):
            must(cmd)
            target.with_name(target.name + ".cmd").write_text(self.stamp(cmd))
        return target

    def cxbe(self):
        src = self.nxdk / "tools/cxbe"
        sources = [src / f"{n}.cpp" for n in ("Main", "Common", "Error", "Exe", "Logo", "Xbe")]
        target = self.out / "cxbe/cxbe.exe"
        target.parent.mkdir(parents=True, exist_ok=True)
        env = msvc_env()
        cmd = [self.llvm / "clang++.exe", "-fuse-ld=lld", "-O2", "-w", "-Dstrcasecmp=_stricmp", "-D_CRT_SECURE_NO_WARNINGS", *sources, "-o", target]
        if not self.fresh(target, cmd, sources + list(src.glob("*.h"))):
            must(cmd, env)
            target.with_name(target.name + ".cmd").write_text(self.stamp(cmd))
        return target

    def extract_xiso(self):
        source = self.nxdk / "tools/extract-xiso/extract-xiso.c"
        target = self.out / "extract-xiso/extract-xiso.exe"
        target.parent.mkdir(parents=True, exist_ok=True)
        env = msvc_env()  # upstream supports Microsoft's compiler here, not Clang
        cmd = [shutil.which("cl", path=env["PATH"]), "/nologo", "/O2", "/w", "/DWIN32", "/D_CRT_SECURE_NO_WARNINGS",
               f"/Fo{target.parent}\\", f"/Fe{target}", source]
        if not self.fresh(target, cmd, [source]):
            must(cmd, env)
            target.with_name(target.name + ".cmd").write_text(self.stamp(cmd))
        return target

    def iso(self, build, data):
        """A private test disc: the built XBE plus the player's own packed data. Never distribute it."""
        disc, target = build / "disc", build / "test.iso"
        if not (disc / "default.xbe").is_file():
            fail("Run the build action first")
        if not (data / "menu/MainMenu.mnu").is_file():
            fail(f"{data} is not packed game data")
        root = build / "iso-root"
        root.mkdir(exist_ok=True)
        shutil.copyfile(disc / "default.xbe", root / "default.xbe")
        (root / "start.txt").write_bytes(b"START=0  1 1 0 0\n")  # (a playtest build's stage, campaign, players, hero and colors)
        link = root / "TMN3DS"
        if os.path.lexists(link) and not (link.exists() and link.samefile(data)):
            os.rmdir(link)  # a junction; the data it points to stays
        if not link.exists():
            must(["cmd", "/c", "mklink", "/J", link, data])
        temp = build / "test.iso.tmp"
        temp.unlink(missing_ok=True)
        must([self.extract_xiso(), "-q", "-c", root, temp])
        os.replace(temp, target)
        print(f"Built {target} ({target.stat().st_size:,} bytes). Contains game data: keep it private.")

    # -- the port ----------------------------------------------------------
    def port(self, build, coop, audio, playtest=False):
        libs, cxbe = self.sdk()
        print("Xbox port" + (" (local co-op)" if coop else ""))
        stage, obj, disc = build / "stage", build / "obj", build / "disc"
        env = dict(os.environ, PYTHONUTF8="1")

        def script(name, *args):
            return must([sys.executable, XBOX / "tools" / name, *args], env).strip()

        print("  " + script("prepare.py", "--root", ROOT, "--stage", stage, *(["--local-coop"] if coop else [])))
        obj.mkdir(parents=True, exist_ok=True)
        disc.mkdir(parents=True, exist_ok=True)
        lib = self.nxdk / "lib"
        sdl = lib / "sdl/SDL2"
        # Generate elsewhere, then copy only real changes, so unchanged adapters are not rebuilt.
        gen = build / "sdk-src"
        gen.mkdir(exist_ok=True)
        script("stage-sdk-video.py", lib / "hal/video.c", gen / "hal_single_scanout.c")
        script("stage-sdk-audio.py", lib / "hal/audio.c", sdl / "src/audio/xbox/SDL_xboxaudio.c", gen)
        if audio == "analog":
            script("patch-analog.py", gen)
        for f in gen.glob("*.c"):
            if not (obj / f.name).is_file() or (obj / f.name).read_bytes() != f.read_bytes():
                shutil.copyfile(f, obj / f.name)

        flags = self.base() + ["-std=gnu11", "-ffunction-sections", "-fdata-sections", "-fno-fast-math",
                               "-Wno-unused-command-line-argument", "-DTMNX_XBOX"]
        if coop:
            flags += ["-DTMNX_LOCAL_COOP"]
        if playtest:
            flags += ["-DARCADE_TEST"]
        includes = [f"-I{XBOX / 'compat'}", f"-I{XBOX / 'include'}", f"-I{stage / 'include'}", f"-I{stage / 'source'}", f"-I{XBOX / 'arcade'}"]
        shared = flags + ["-O1", "-D__3DS__", *includes, "-include", XBOX / "compat/posix.h", "-include",
                          XBOX / "compat/fs-wrap.h", "-Werror=implicit-function-declaration"]
        engine = [p for p in sorted((stage / "source").glob("*.c")) if p.name not in SKIP]
        if len(engine) != 60:
            fail(f"Expected 60 shared C units, found {len(engine)}")
        platform = flags + ["-O2", "-DXBOX", *includes, f"-I{sdl / 'include'}", f"-I{XBOX / 'render'}", f"-I{XBOX / 'sound'}"]
        items = [(p, obj / f"{p.stem}.obj",
                  shared + (["-include", "testinput.h"] if playtest and p.stem in ("logos", "video") else [])) for p in engine]
        items += [(XBOX / f"src/{k}.c", obj / f"{k}.obj", platform) for k in ("xbox_fs", "decimal")]
        items += [(XBOX / f"arcade/{k}.c", obj / f"{k}.obj", shared) for k in ("arcade", "bossrush", "actors", "hazards", "bosses", "time", "manhattan", "manhattan_levels", "manhattan_bosses", "film", *(["playtest"] if playtest else []))]
        items += [
            (XBOX / "src/memory.c", obj / "memory.obj", flags + ["-O2", "-fno-builtin"]),
            (XBOX / "src/runtime.c", obj / "runtime.obj",
             platform + (self.usb_flags() if coop else []) + ["-O1", "-DTMNX_ADAPTIVE_SCANOUT"]),
            (XBOX / "render/render.c", obj / "render.obj",
             platform + ["-D__3DS__", "-O1", "-DTMNX_TD_TARGET", "-DTMNX_A8_DEPTH_EXPERIMENT", "-DTMNX_RASTER_LANES",
                         "-DTMNX_SHADER_TABLE", "-DTMNX_DEPTH_LANES"]),
            (XBOX / "render/textures.c", obj / "textures.obj",
             platform + ["-D__3DS__", "-DTMNX_TD_TARGET", "-DTMNX_SCX_DEFLATE", "-DZ_SOLO", f"-I{lib / 'zlib/zlib'}"]),
            (XBOX / "sound/ndsp_xbox.c", obj / "ndsp_xbox.obj", platform),
            (obj / "hal_single_scanout.c", obj / "hal_single_scanout.obj", flags + ["-O2"]),
            (obj / "hal_audio_release.c", obj / "hal_audio_release.obj", flags + ["-O2"]),
            (obj / "sdl_xbox_audio_release.c", obj / "sdl_xbox_audio_release.obj",
             flags + ["-O2", "-DXBOX", f"-I{XBOX / 'sound'}", f"-I{sdl / 'include'}", "-iquote", sdl / "src/audio/xbox"]),
        ]
        objects = self.compile_all(items, "game and platform")
        exe = build / "main.exe"
        self.respond(exe, "lld-link.exe",
                     ["-machine:X86", "-subsystem:windows", "-fixed", "-base:0x00010000", "-merge:.edata=.edataxb",
                      "-include:_automount_d_drive", "-stack:524288", f"-map:{build / 'main.map'}"], [*objects, *libs])
        xbe = disc / "default.xbe"
        must([cxbe, f"-OUT:{xbe}", "-TITLE:TMNT-RS-X", exe])
        if xbe.read_bytes()[:4] != b"XBEH":
            fail("cxbe did not produce an Xbox executable")
        print(f"Built {xbe} ({xbe.stat().st_size:,} bytes, code only; no game data).")

    def check(self, build):
        """tools/host-check.sh, plus source and data-packer checks. Synthetic data only."""
        env = dict(msvc_env(), PYTHONUTF8="1")
        out = build / "host-check"
        out.mkdir(parents=True, exist_ok=True)

        def native(name, source, *flags):
            exe = out / f"{name}.exe"
            must([self.llvm / "clang.exe", "-fuse-ld=lld", "-std=gnu11", "-O2", "-Wall", "-Wextra", "-Werror",
                  "-D_CRT_SECURE_NO_WARNINGS", *flags, XBOX / source, "-o", exe], env)
            return must([exe], env)

        jobs = {
            "display": lambda: native("presenter", "render/presenter-test.c"),
            "audio mixer": lambda: native("audio", "sound/test_ndsp.c", f"-I{XBOX / 'include'}"),
            "audio ring": lambda: native("ring", "sound/aci-tests/ring-test.c"),
            "solo sources": lambda: must([sys.executable, XBOX / "tools/prepare.py", "--root", ROOT], env),
            "co-op sources": lambda: must([sys.executable, XBOX / "tools/prepare.py", "--root", ROOT, "--local-coop"], env),
            "data packer": lambda: must([sys.executable, XBOX / "tools/test-pack-xbox-data.py"], env),
        }
        failed = 0
        with ThreadPoolExecutor(self.jobs) as pool:
            for name, future in {n: pool.submit(f) for n, f in jobs.items()}.items():
                try:
                    lines = future.result().strip().splitlines()
                    print(f"PASS {name}: {lines[-1] if lines else ''}")
                except SystemExit as error:
                    failed += 1
                    print(f"FAIL {name}\n{error}")
        if failed:
            fail(f"{failed} of {len(jobs)} checks failed")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("action", choices=("check", "sdk", "build", "iso"))
    p.add_argument("--toolchain", type=Path, default=ROOT / "toolchain")
    p.add_argument("--build", type=Path, help="output directory (default: xbox/build/solo or xbox/build/coop)")
    p.add_argument("--local-coop", action="store_true")
    p.add_argument("--playtest", action="store_true", help="a test build that plays the arcade campaign by itself")
    p.add_argument("--audio", choices=("analog", "irq"), default="analog")
    p.add_argument("--data", type=Path, help="iso: the directory pack-xbox-data.py made")
    p.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 4) - 2))
    a = p.parse_args()
    builder = Builder(a.toolchain.resolve(), a.jobs)
    build = (a.build or XBOX / "build" / ("playtest" if a.playtest else "coop" if a.local_coop else "solo")).resolve()
    if a.action == "check":
        builder.check(build)
    elif a.action == "sdk":
        builder.sdk()
    elif a.action == "iso":
        if not a.data:
            fail("iso needs --data")
        builder.iso(build, a.data.resolve())
    else:
        builder.port(build, a.local_coop, a.audio, a.playtest)


if __name__ == "__main__":
    main()
