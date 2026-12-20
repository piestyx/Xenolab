"""Exercise the real flight deck without a display or the player's recordings."""
import os
from pathlib import Path
import subprocess
import tempfile

GAME = Path("xenolab").resolve()
FLIGHTS = Path("docs/flights")


def frame(directory, keys, seed=42):
    # Allow the gauges to settle, so a restored flight matches live play.
    pixels = subprocess.check_output([GAME, "--frame", str(seed), keys, "12"],
                                     cwd=directory, timeout=5)
    assert len(pixels) == 640 * 360 * 4
    return pixels


def slot(directory, number):
    return directory / f"xeno-{number:016x}.xlog"


def place(directory, number, flight, stamp):
    path = slot(directory, number)
    path.write_bytes((FLIGHTS / flight).read_bytes())
    os.utime(path, (stamp, stamp))


def record(directory, number, stamp, seed, keys=""):
    path = slot(directory, number)
    subprocess.run([GAME, "--drive", str(seed), keys, "0", path.name], check=True,
                   cwd=directory, timeout=5)
    os.utime(path, (stamp, stamp))


def filtering(directory):
    empty = frame(directory, "xl")
    assert empty == frame(directory, "xl_") != frame(directory, "x")
    assert frame(directory, "x_") == frame(directory, "xf")
    assert not list(directory.iterdir())

    sample = (FLIGHTS / "second-chance.xlog").read_bytes()
    for name in ("manual.xlog", "xeno-ABCDEF0123456789.xlog", "xeno-000000000000000a.xlog~"):
        (directory / name).write_bytes(sample)
    slot(directory, 1).symlink_to("manual.xlog")
    slot(directory, 2).mkdir()
    os.mkfifo(slot(directory, 3))
    slot(directory, 4).write_bytes(sample[:-1])
    slot(directory, 5).write_bytes(sample[:-1] + bytes([sample[-1] ^ 1]))
    slot(directory, 6).write_bytes(b"XLAB01M1" + sample[8:])  # wrong crew
    assert frame(directory, "xl") == empty


def instruction(directory):
    def screen(keys="", seed=42):
        return frame(directory, keys, seed)

    # No crew, drops or recording should leak from the preview or manual.
    assert screen("x?b~") == screen("x") == screen("xr4~")
    assert screen("xn18_") == screen("", 18)
    assert screen("xf") == screen("xf_") != screen()
    assert screen("xfi") == screen()
    assert screen("xfs~") == screen("xf")
    assert screen("xfs_ p") == screen("xfs_ ") != screen("xfs_ k")
    for direction in ("", "h"):
        # Even an incorrect prediction leaves enough credit for the refill.
        keys = "s" + direction + "_ kpd~"
        assert screen("xf" + keys + "i") == screen(keys)
        win = keys + "_5__1_" + " " * 9
        assert screen("xf" + win + "f") == screen("", 18)
    for number in range(1, 7):
        keys = "xr" + str(number)
        assert screen(keys) != screen(keys + "h")
        assert screen(keys) == screen(keys + "hh")
        handover = screen("", "m" + str(number))
        assert screen(keys + "_") == handover == screen(keys + "_zz~")
        assert screen(keys + "_ rr") == handover
    assert screen("xr4__r") == screen("", "m4")  # breach, then retry
    assert not list(directory.iterdir())


def selection(directory):
    # Newest first. For equal timestamps, sort by name, even in reverse creation order.
    place(directory, 12, "second-chance.xlog", 200)
    place(directory, 11, "42.xlog", 200)
    record(directory, 10, 100, "m1")
    before = {p: p.read_bytes() for p in directory.iterdir()}

    assert frame(directory, "xlr") == frame(directory, "xl")
    assert frame(directory, "xl~") == frame(directory, "x")
    assert frame(directory, "xl_") == frame(directory, "s_pd~_5__1_" + " " * 9)
    live = frame(directory, "_ths_pd~", 18)
    assert frame(directory, "xlj_") == frame(directory, "xc") == frame(directory, "x_") == live
    assert frame(directory, "xcb_gjj_") == frame(directory, "_ths_pd_gjj_", 18)
    assert frame(directory, "xlk_") == frame(directory, "", "m1")
    assert {p: p.read_bytes() for p in directory.iterdir()} == before


def badges(directory):
    unmarked = frame(directory, "xr")
    record(directory, 1, 100, "m1")
    assert frame(directory, "xr") == unmarked
    record(directory, 2, 200, "m1", "c__")
    assert frame(directory, "xr") != unmarked
    assert frame(directory, "xl_") == frame(directory, "c__", "m1")
    assert frame(directory, "x_") == frame(directory, "xf")
    assert frame(directory, "xlj_") == frame(directory, "", "m1")


def branches(directory):
    # Both runs start identically. One mends the seal, the other buys a dose.
    record(directory, 1, 100, 18, "_ths_pm")
    place(directory, 2, "second-chance.xlog", 200)
    dose = frame(directory, "_ths_pd~", 18)
    mend = frame(directory, "_ths_pm~", 18)
    assert frame(directory, "xc") == dose != mend

    # A win settles only the matching prefix. Its source stays playable.
    place(directory, 3, "graft.xlog", 300)
    place(directory, 4, "18.xlog", 400)
    assert frame(directory, "xc") == mend
    assert frame(directory, "xljj_") == dose
    # A new attempt after the win is eligible, even with identical decisions.
    place(directory, 5, "second-chance.xlog", 500)
    assert frame(directory, "xc") == dose


def mission(directory):
    # Same seed and decisions as the expedition, but a different retry point.
    record(directory, 1, 100, "m2")
    place(directory, 2, "graft.xlog", 200)
    assert frame(directory, "x_") == frame(directory, "", "m2")


def loss(directory):
    record(directory, 0, 20, 18)  # even a zero-event prefix is superseded
    record(directory, 1, 100, 18, "8_")
    place(directory, 2, "breach.xlog", 200)
    assert frame(directory, "x_") == frame(directory, "xf")
    assert frame(directory, "xlj_") == frame(directory, "8_6", 18)


def limit(directory):
    # Wrap backwards to the eighth page. Adding a 65th, older entry changes nothing.
    for n in range(63):
        place(directory, n, "42.xlog", 100 + n)
    place(directory, 63, "breach.xlog", 50)
    shelf = frame(directory, "xl")
    record(directory, 64, 10, "m1")
    assert frame(directory, "xl") == shelf
    assert frame(directory, "xlk_") == frame(directory, "8" + "_" * 10, 18)
    assert frame(directory, "x_") == frame(directory, "xf")
    calls = frame(directory, "xr")
    record(directory, 65, 5, "m1", "c__")
    assert frame(directory, "xr") != calls  # a win older than all 64 visible files
    assert frame(directory, "xl") == shelf


if __name__ == "__main__":
    for check in instruction, filtering, selection, badges, branches, mission, loss, limit:
        with tempfile.TemporaryDirectory(dir="build") as tmp:
            check(Path(tmp))
    print("PASS  guided wins, skip, six previews and retries, flight filtering, Continue and badges")
