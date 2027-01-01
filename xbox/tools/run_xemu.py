#!/usr/bin/env python3
"""Boot a private test disc in xemu for a set time, windowed, and keep its log and screenshots.

  python xbox/tools/run_xemu.py --xemu D:/Emulators/Xemu/xemu.exe --config toolchain/xemu/xemu.toml \
      --iso xbox/build/solo/test.iso --out xbox/build/run --seconds 40 --shots 10,20,38

Always pass a config of its own (its own hard disk image and EEPROM too): xemu writes to all three.
Only the xemu this script started is ever closed, and only its own window is captured. Needs Pillow.
"""
import argparse
import ctypes
from ctypes import wintypes
import json
import os
from pathlib import Path
import re
import socket
import subprocess
import time


class Qmp:
    def __init__(self, port, deadline):
        while True:
            try:
                self.sock = socket.create_connection(("127.0.0.1", port), 2)
                break
            except OSError:
                if time.monotonic() > deadline:
                    raise SystemExit("xemu's control port never opened")
                time.sleep(0.3)
        self.sock.settimeout(10)
        self.file = self.sock.makefile("rw", encoding="utf-8", newline="\n")
        self.file.readline()
        self.call("qmp_capabilities")

    def call(self, name, **arguments):
        self.file.write(json.dumps({"execute": name, "arguments": arguments}) + "\n")
        self.file.flush()
        while True:
            reply = json.loads(self.file.readline())
            if "return" in reply or "error" in reply:
                return reply


def capture(pid, target):
    """The client area of the process's window, even when other windows cover it. Never takes the focus."""
    from PIL import Image
    user, gdi = ctypes.WinDLL("user32"), ctypes.WinDLL("gdi32")
    user.SetProcessDpiAwarenessContext.argtypes = [ctypes.c_void_p]
    user.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
    for f in (user.GetDC, gdi.CreateCompatibleDC, gdi.CreateCompatibleBitmap, gdi.SelectObject):
        f.restype = ctypes.c_void_p
    user.GetDC.argtypes = [wintypes.HWND]
    user.ReleaseDC.argtypes = [wintypes.HWND, ctypes.c_void_p]
    user.PrintWindow.argtypes = [wintypes.HWND, ctypes.c_void_p, wintypes.UINT]
    gdi.CreateCompatibleDC.argtypes = gdi.DeleteDC.argtypes = gdi.DeleteObject.argtypes = [ctypes.c_void_p]
    gdi.CreateCompatibleBitmap.argtypes = [ctypes.c_void_p, ctypes.c_int, ctypes.c_int]
    gdi.SelectObject.argtypes = [ctypes.c_void_p, ctypes.c_void_p]
    gdi.GetDIBits.argtypes = [ctypes.c_void_p, ctypes.c_void_p, wintypes.UINT, wintypes.UINT, ctypes.c_void_p,
                              ctypes.c_void_p, wintypes.UINT]
    found = []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(window, _):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(window):
            r = wintypes.RECT()
            user.GetClientRect(window, ctypes.byref(r))
            found.append((r.right * r.bottom, window, r.right, r.bottom))
        return True

    user.EnumWindows(each, 0)
    if not found or not max(found)[0]:
        return "no visible window"
    _, window, w, h = max(found)
    screen = user.GetDC(None)
    dc, bitmap = gdi.CreateCompatibleDC(screen), gdi.CreateCompatibleBitmap(screen, w, h)
    old = gdi.SelectObject(dc, bitmap)
    ok = user.PrintWindow(window, dc, 3)  # client area only, with composed (OpenGL) content
    gdi.SelectObject(dc, old)
    header = (ctypes.c_uint32 * 10)(40, w, -h & 0xffffffff, 1 | 32 << 16)
    pixels = ctypes.create_string_buffer(w * h * 4)
    lines = gdi.GetDIBits(dc, bitmap, 0, h, pixels, header, 0)
    gdi.DeleteObject(bitmap)
    gdi.DeleteDC(dc)
    user.ReleaseDC(None, screen)
    if not ok or lines != h:
        return "window capture failed"
    image = Image.frombuffer("RGB", (w, h), pixels.raw, "raw", "BGRX", 0, 1)
    # A window that doesn't scale itself is drawn at its own size in the corner of the scaled area
    own, system = user.GetDpiForWindow(window), user.GetDpiForSystem()
    if own < system:
        image = image.crop((0, 0, w * own // system, h * own // system))
    image.save(target)
    covers = " WARNING: the window fills the screen; use a smaller startup_size" \
        if w >= user.GetSystemMetrics(0) and h >= user.GetSystemMetrics(1) * 0.9 else ""
    return f"{target.name} {w}x{h}, {len(image.getcolors(w * h))} colors{covers}"


def resize(pid, width, height, deadline):
    """Give the process's window a picture this large, in real pixels, in the middle of the screen. Never takes the focus.
    (xemu may open smaller than its config's startup_size)"""
    user = ctypes.WinDLL("user32")
    user.SetProcessDpiAwarenessContext.argtypes = [ctypes.c_void_p]
    user.SetProcessDpiAwarenessContext(ctypes.c_void_p(-4))
    user.SetWindowPos.argtypes = [wintypes.HWND, wintypes.HWND] + [ctypes.c_int] * 4 + [wintypes.UINT]
    outer, inner, work, found = wintypes.RECT(), wintypes.RECT(), wintypes.RECT(), []

    @ctypes.WINFUNCTYPE(wintypes.BOOL, wintypes.HWND, wintypes.LPARAM)
    def each(window, _):
        owner = wintypes.DWORD()
        user.GetWindowThreadProcessId(window, ctypes.byref(owner))
        if owner.value == pid and user.IsWindowVisible(window):
            user.GetClientRect(window, ctypes.byref(inner))
            found.append((inner.right * inner.bottom, window))
        return True

    while not found or not max(found)[0]:
        if time.monotonic() > deadline:
            return "no visible window to resize"
        time.sleep(0.2)
        found.clear()
        user.EnumWindows(each, 0)
    window = max(found)[1]
    user.GetWindowRect(window, ctypes.byref(outer))
    user.GetClientRect(window, ctypes.byref(inner))
    user.SystemParametersInfoW(0x30, 0, ctypes.byref(work), 0)  # (the screen without the taskbar)
    w = width + outer.right - outer.left - inner.right
    h = height + outer.bottom - outer.top - inner.bottom
    if w > work.right - work.left or h > work.bottom - work.top:
        return f"{width}x{height} doesn't fit this screen: left as it is"
    user.SetWindowPos(window, None, (work.left + work.right - w) // 2, (work.top + work.bottom - h) // 2, w, h, 0x14)
    user.GetClientRect(window, ctypes.byref(inner))
    return f"window {inner.right}x{inner.bottom}"


def profile(samples, symbols):
    """Where the processor was, by function: a count of the program's own symbols (main.map)."""
    import bisect
    from collections import Counter
    table = sorted({(int(m[2], 16), m[1]) for m in re.finditer(
        r"^ 0001:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{16})\s", symbols.read_text(encoding="utf-8", errors="replace"), re.M)})
    starts = [at for at, _ in table]
    names = Counter()
    for pc in samples:
        i = bisect.bisect_right(starts, pc) - 1
        names[table[i][1] if 0 <= i and pc < starts[-1] + 0x1000 else "(kernel)"] += 1
    return [f"{100 * n / len(samples):5.1f}%  {name}" for name, n in names.most_common(40)]


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--xemu", type=Path, required=True)
    p.add_argument("--config", type=Path, required=True)
    p.add_argument("--iso", type=Path, required=True)
    p.add_argument("--out", type=Path, required=True)
    p.add_argument("--seconds", type=float, default=40)
    p.add_argument("--shots", default="", help="seconds at which to take a screenshot, comma separated")
    p.add_argument("--window", help="the picture's size on the screen in real pixels, such as 1920x1440")
    p.add_argument("--profile", type=Path, help="the build's main.map: sample the processor, to profile.txt")
    p.add_argument("--profile-from", type=float, default=60, help="seconds after which to sample")
    a = p.parse_args()
    config = a.config.resolve(strict=True)
    if config.parent == a.xemu.resolve().parent:
        raise SystemExit("Use a separate config, not the one beside xemu.exe")
    if not re.search(r"^fullscreen_on_startup\s*=\s*false", config.read_text(encoding="utf-8"), re.M):
        raise SystemExit("The config must set fullscreen_on_startup = false")
    out = a.out.resolve()
    out.mkdir(parents=True, exist_ok=True)
    serial = out / "serial.log"
    serial.unlink(missing_ok=True)
    with socket.socket() as s:
        s.bind(("127.0.0.1", 0))
        port = s.getsockname()[1]
    cmd = [a.xemu, "-config_path", config, "-dvd_path", a.iso.resolve(strict=True),
           "-device", "lpc47m157", "-serial", f"file:{serial}", "-qmp", f"tcp:127.0.0.1:{port},server=on,wait=off"]
    with open(out / "xemu-output.log", "wb") as log:
        xemu = subprocess.Popen([str(c) for c in cmd], stdin=subprocess.DEVNULL, stdout=log, stderr=log, cwd=out,
                                env={**os.environ, "__COMPAT_LAYER": "HighDpiAware"})  # (else Windows enlarges the window)
    start = time.monotonic()
    samples = []
    try:
        qmp = Qmp(port, start + 20)
        if a.window:
            print(resize(xemu.pid, *map(int, a.window.split("x")), start + 20), flush=True)
        for when in sorted(float(s) for s in a.shots.split(",") if s) + [a.seconds]:
            while a.profile and time.monotonic() - start < when - 0.1 and xemu.poll() is None:
                if time.monotonic() - start >= a.profile_from:
                    text = qmp.call("human-monitor-command", **{"command-line": "info registers"}).get("return", "")
                    if m := re.search(r"EIP=([0-9a-f]{8})", text):
                        samples.append(int(m[1], 16))
                time.sleep(0.05)
            time.sleep(max(0, when - (time.monotonic() - start)))
            if xemu.poll() is not None:
                print(f"xemu exited early with code {xemu.returncode}")
                break
            if when != a.seconds:
                print(f"{when:g}s: {capture(xemu.pid, out / f'shot-{when:g}s.png')}", flush=True)
        else:
            print("status:", qmp.call("query-status").get("return"))
    finally:
        if xemu.poll() is None:
            xemu.terminate()
            xemu.wait(10)
    if samples:
        (out / "profile.txt").write_text("\n".join([f"{len(samples)} samples", *profile(samples, a.profile)]), encoding="utf-8")
    text = serial.read_text(encoding="utf-8", errors="replace") if serial.is_file() else ""
    print(f"{len(text.splitlines())} log lines in {serial}")
    print("\n".join(text.splitlines()[-40:]))


if __name__ == "__main__":
    main()
