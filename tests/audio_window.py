"""Exercise the real X11 sound path against a private, silent PulseAudio socket."""
import array
import itertools
import os
from pathlib import Path
import select
import socket
import struct
import subprocess
import tempfile
import time

import display


CONTROL = 0xffffffff
CHANNEL = 7                     # catch clients that assume the first stream is zero
SPEC = b'a\x03\x02' + struct.pack('!I', 24000) + b'm\x02\x01\x02'  # S16LE, L/R
FIRST = Path("docs/flights/42.xlog").read_bytes()


def fields(*values):
    return b''.join(struct.pack('!cI', b'L', value) for value in values)


def command(payload):
    return struct.pack('!II12x', len(payload), CONTROL) + payload


def request(size):
    return command(fields(61, CONTROL, CHANNEL, size))


def read_exact(peer, size):
    data = bytearray()
    while len(data) < size:
        part = peer.recv(size - len(data))
        assert part, "sound socket closed prematurely"
        data.extend(part)
    return data


def packet(peer, channel):
    size, stream, offset, flags = struct.unpack('!IIQI', read_exact(peer, 20))
    assert 0 < size <= 16384 and (stream, offset, flags) == (channel, 0, 0)
    return read_exact(peer, size)


def pcm(peer, credit):
    data = bytearray()
    while len(data) < credit:
        data += packet(peer, CHANNEL)
    assert len(data) == credit
    return data


def negotiate(peer):
    peer.settimeout(3)
    assert packet(peer, CONTROL) == fields(8, 0, 15) + b'x' + struct.pack('!I', 256) + bytes(256)
    name = packet(peer, CONTROL)
    assert name.startswith(fields(9, 1)) and b'Xenolab' in name
    assert packet(peer, CONTROL).startswith(fields(3, 2) + SPEC)

    # Split a reply inside its header and then inside its body. Concatenate
    # the other replies, and deliver multiple requests in a single write.
    reply = command(fields(2, 0, 35)) + command(fields(2, 1, 5))
    play = command(fields(2, 2, CHANNEL, 63, 7680, 16384, 7680, 6144, 1536)
                   + SPEC + fields(43) + b'tauto_null\0' + b'0U' + struct.pack('!Q', 48000))
    for block in [reply + play[:7], play[7:33], play[33:]]:
        peer.sendall(block)
        time.sleep(0.07)
    return pcm(peer, 7680)


def listen(peer):
    data = negotiate(peer)
    peer.sendall(command(fields(86, CONTROL, CHANNEL)) + request(2104) + request(2048))
    data += pcm(peer, 4152)
    for _ in range(4):
        peer.sendall(request(7680))
        data += pcm(peer, 7680)
    samples = array.array('h', data)
    for side in samples[::2], samples[1::2]:
        assert min(side) < -16 and max(side) > 16, "silent channel"
        assert min(side) > -32768 and max(side) < 32767, "clipped sample"


def guided(folder, env, server):
    folder.mkdir()
    existing = set(display.children(display.root))
    game = subprocess.Popen([Path("xenolab").resolve()], cwd=folder, env=env)
    try:
        window = display.find_child(game, existing)
        stamp = itertools.count(1)

        def press(*keys):
            for key in keys:
                display.dispatch(window, key, next(stamp), 1)
                time.sleep(0.04)

        if server is not None:
            with server.accept()[0] as peer:
                listen(peer)
                press("click=503,14")  # flight deck sound label
                assert peer.recv(1) == b"", "mouse mute did not close the stream"
            press("click=503,14")
            with server.accept()[0] as peer:
                negotiate(peer)
                press("f", "s", "u")
                assert peer.recv(1) == b"", "mute did not close the stream"
                press("enter")
                assert not select.select([server], [], [], 0)[0], "mute lost during lesson"
            press("u")
            with server.accept()[0] as peer:
                listen(peer)
                # Vanish in the middle of a request while the slide is running.
                peer.sendall(request(2048)[:11])
        else:
            press("f", "s", "enter")

        press("space", "up", "p")
        if server is not None:
            press("u")  # retry from the notebook
            with server.accept()[0] as peer:
                negotiate(peer)
                peer.sendall(request(0) + request(16384))
                pcm(peer, 16384)
                peer.sendall(command(fields(64, CONTROL, CHANNEL)))
                assert peer.recv(1) == b"", "removed stream still active"
            press("u")
            with server.accept()[0] as peer:
                negotiate(peer)
                peer.sendall(request(16388))  # one frame past the output buffer
                assert peer.recv(1) == b"", "oversized request accepted"

        press("d", "esc", "enter", "5", "enter", "enter",
              "1", "enter", *(["space"] * 9), "close")
        assert game.wait(timeout=3) == 0
    finally:
        if game.poll() is None:
            game.kill()
            game.wait()
    assert [p.read_bytes() for p in folder.glob("xeno-*.xlog")] == [FIRST]


def check(folder, server):
    (folder / "pulse").mkdir()
    path = str(folder / "pulse/native")
    server.bind(path)
    server.listen(3)
    server.settimeout(3)
    env = dict(os.environ, XDG_RUNTIME_DIR=str(folder), XENOLAB_SCALE="1",
               PULSE_SERVER="unix:" + path)
    env.pop("XENOLAB_AUDIO", None)
    record = folder / "headless.xlog"
    subprocess.run(["./xenolab", "--drive", "42", "us_u kpud~_5__1_" + " "*9, "0", record],
                   env=env, check=True, timeout=3)
    assert record.read_bytes() == FIRST
    assert not select.select([server], [], [], 0)[0], "headless audio connection"
    guided(folder / "silent", dict(env, XENOLAB_AUDIO="0"), None)
    assert not select.select([server], [], [], 0)[0], "silent launch connected"
    guided(folder / "active", env, server)
    print("PASS  stereo PCM, split replies, mouse/key mute, reconnect, credit limits and First Flight parity")


if __name__ == "__main__":
    display.dpy = display.open_display(None)
    if not display.dpy:
        raise SystemExit("Cannot connect to X11. Check DISPLAY and XAUTHORITY.")
    try:
        display.root = display.root_window(display.dpy)
        display.pid_atom = display.atom(display.dpy, b"_NET_WM_PID", 0)
        with tempfile.TemporaryDirectory(dir="/tmp") as tmp, socket.socket(socket.AF_UNIX) as server:
            check(Path(tmp), server)
    finally:
        display.close_display(display.dpy)
