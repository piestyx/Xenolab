"""Optional X11 integration smoke test and screenshot writer.

Run from the checkout, e.g.
  python3 tests/display.py --seed 42 shot=build/start.png enter pause=1 shot=build/test.png

Xlib is used by this test process only. Send events directly to our own child.
The test never changes the pointer or sends keystrokes to the focused window.
"""
import argparse
import ctypes as C
import os
from pathlib import Path
import struct
import subprocess
import time
import zlib


X = C.CDLL("libX11.so.6")
I, U, L, P, S = C.c_int, C.c_uint, C.c_ulong, C.c_void_p, C.c_char_p


def bind(name, result, *params):
    proc = getattr(X, name)
    proc.argtypes = params
    proc.restype = result
    return proc


open_display = bind("XOpenDisplay", P, S)
root_window = bind("XDefaultRootWindow", L, P)
query_tree = bind("XQueryTree", I, P, L, P, P, P, P)
get_property = bind("XGetWindowProperty", I, P, L, L, L, L, I, L, P, P, P, P, P)
get_image = bind("XGetImage", P, P, L, I, I, U, U, L, I)
destroy_image = bind("XDestroyImage", I, P)
free = bind("XFree", I, P)
keycode = bind("XKeysymToKeycode", U, P, L)
atom = bind("XInternAtom", L, P, S, I)
send = bind("XSendEvent", I, P, L, I, L, P)
flush = bind("XFlush", I, P)
close_display = bind("XCloseDisplay", I, P)


def children(window):
    parent, root, data, n = L(), L(), P(), U()
    if not query_tree(dpy, window, C.byref(root), C.byref(parent), C.byref(data), C.byref(n)):
        return []
    if not data.value:
        return []
    result = list((L * n.value).from_address(data.value))
    free(data)
    return result


def window_pid(window):
    kind, fmt, n, rest, value = L(), I(), L(), L(), P()
    get_property(dpy, window, pid_atom, 0, 1, 0, 6, C.byref(kind), C.byref(fmt),
                 C.byref(n), C.byref(rest), C.byref(value))
    if value.value:
        pid = L.from_address(value.value).value if n.value == 1 and fmt.value == 32 else None
        free(value)
        return pid


def find_child(game, existing):
    for _ in range(100):
        if game.poll() is not None:
            raise RuntimeError(f"game exited before mapping (code {game.returncode})")
        new = set(children(root)) - existing
        for window in new:
            if window_pid(window) == game.pid:
                return window
        for frame in new:  # some WMs reparent client windows
            for window in children(frame):
                if window_pid(window) == game.pid:
                    return window
        time.sleep(0.03)
    raise RuntimeError("Xenolab window not found")


def check_icon(window):
    kind, fmt, n, rest, value = L(), I(), L(), L(), P()
    icon = atom(dpy, b"_NET_WM_ICON", 0)
    get_property(dpy, window, icon, 0, 1026, 0, 6, C.byref(kind), C.byref(fmt),
                 C.byref(n), C.byref(rest), C.byref(value))
    if not value.value:
        raise RuntimeError("missing Xenolab window icon")
    try:
        pixels = (L * n.value).from_address(value.value)
        if (fmt.value != 32 or n.value != 1026 or rest.value or pixels[:2] != [32, 32]
                or pixels[2] != 0 or (pixels[2 + 5*32 + 15] & 0xffffffff) != 0xffffdf9a):
            raise RuntimeError("unexpected window icon")
    finally:
        free(value)


# Read only the XImage fields used here. The game targets 32 bpp BGRX.
class Image(C.Structure):
    _fields_ = [(name, I) for name in ("w", "h", "x", "fmt")] + [("data", P)] + [
        (name, I) for name in ("order", "unit", "bitorder", "pad", "depth", "stride", "bits")
    ]


def png_chunk(tag, payload):
    return (struct.pack(">I", len(payload)) + tag + payload
            + struct.pack(">I", zlib.crc32(tag + payload)))


def capture(window, scale, path):
    w, h = 640 * scale, 360 * scale
    handle = get_image(dpy, window, 0, 0, w, h, 0xffffff, 2)
    if not handle:
        raise RuntimeError("XGetImage failed")
    image = Image.from_address(handle)
    try:
        if image.order != 0 or image.bits != 32 or image.stride != w * 4:
            raise RuntimeError("unexpected XImage format")
        pixels = C.string_at(image.data, h * image.stride)
    finally:
        destroy_image(handle)
    if not any(pixels[0::4]):
        raise RuntimeError("empty frame")
    rgb = bytearray(3 * w * h)
    rgb[0::3], rgb[1::3], rgb[2::3] = pixels[2::4], pixels[1::4], pixels[0::4]
    scanlines = b"".join(b"\0" + rgb[i:i + 3*w] for i in range(0, len(rgb), 3*w))
    header = struct.pack(">IIBBBBB", w, h, 8, 2, 0, 0, 0)
    data = (b"\x89PNG\r\n\x1a\n" + png_chunk(b"IHDR", header)
            + png_chunk(b"IDAT", zlib.compress(scanlines)) + png_chunk(b"IEND", b""))
    Path(path).write_bytes(data)
    print(f"{path}   {w} x {h}")


KEYS = dict(enter=0xff0d, esc=0xff1b, tab=0xff09, backspace=0xff08, space=32,
            left=0xff51, up=0xff52, right=0xff53, down=0xff54, f1=0xffbe)


def dispatch(window, command, stamp, scale):
    buf = C.create_string_buffer(192)
    if command == "close":
        struct.pack_into("@iLiPLL iLL", buf, 0, 33, 0, 1, dpy, window,
                         atom(dpy, b"WM_PROTOCOLS", 0), 32,
                         atom(dpy, b"WM_DELETE_WINDOW", 0), stamp)
        if not send(dpy, window, 0, 0, buf):
            raise RuntimeError("WM_DELETE_WINDOW delivery failed")
    else:
        x = y = state = 0
        if command.startswith("click="):
            x, y = (int(s)*scale for s in command[6:].split(","))
            events, code = (4,), 1
        else:
            sym = ord(command) if len(command) == 1 else KEYS[command]
            events, code = (2, 3), keycode(dpy, sym)
            state = int(command == "?")
            if not code:
                raise ValueError(f"no X keycode for {command!r}")
        for event in events:
            struct.pack_into("@iLiPLLLLiiiiIIi", buf, 0, event, 0, 1, dpy, window,
                             root, 0, stamp, x, y, 0, 0, state, code, 1)
            if not send(dpy, window, 0, 0, buf):
                raise RuntimeError("XSendEvent failed")
    flush(dpy)


def run(args):
    existing = set(children(root))
    args.cwd.mkdir(parents=True, exist_ok=True)
    cmd = [args.binary.resolve()]
    if args.recording is not None:
        cmd += ["--open", args.recording.resolve()]
    elif args.seed is not None:
        cmd += [args.seed]
    game = subprocess.Popen(cmd, cwd=args.cwd, env=dict(os.environ, XENOLAB_SCALE=str(args.scale)))
    try:
        window = find_child(game, existing)
        time.sleep(0.3)
        check_icon(window)
        for stamp, command in enumerate(args.steps, 1):
            if game.poll() is not None:
                raise RuntimeError(f"game exited before {command!r}")
            if command.startswith("shot="):
                capture(window, args.scale, command[5:])
            elif command.startswith("pause="):
                time.sleep(float(command[6:]))
            else:
                dispatch(window, command, stamp, args.scale)
                time.sleep(0.10)
        if game.poll() is None:
            dispatch(window, "close", 0, args.scale)
        if game.wait(timeout=3) != 0:
            raise RuntimeError(f"game returned {game.returncode}")
    finally:
        if game.poll() is None:
            game.kill()
            game.wait()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--binary", type=Path, default=Path("./xenolab"))
    start = parser.add_mutually_exclusive_group()
    start.add_argument("--seed")
    start.add_argument("--recording", type=Path)
    parser.add_argument("--scale", type=int, choices=range(1, 5), default=2)
    parser.add_argument("--cwd", type=Path, default=Path("build/display"))
    parser.add_argument("steps", nargs="*", help="keys, click=X,Y, pause=SECONDS, shot=PATH")
    options = parser.parse_args()
    dpy = open_display(None)
    if not dpy:
        raise SystemExit("Cannot connect to X11. Check DISPLAY and XAUTHORITY.")
    root = root_window(dpy)
    pid_atom = atom(dpy, b"_NET_WM_PID", 0)
    try:
        run(options)
    finally:
        close_display(dpy)
