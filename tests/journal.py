"""Independent calendar and field evidence checks from the visible game."""
from datetime import date, timedelta
from pathlib import Path
import os
import struct
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
import game
from debrief import check_text
from catalog import frame, place, record, slot


def calendar():
    data = subprocess.check_output(["./build/test_calendar"], timeout=5)
    assert len(data) == 146097*16
    for i, (seed, best, star, focus) in enumerate(struct.iter_unpack("<IIII", data)):
        day = date(1970, 1, 1) + timedelta(days=i//7*7 + 6 - i%7)
        assert seed == day.year*10000 + day.month*100 + day.day
        assert not best and not star and focus == (1, 3, 6)[seed//3 % 3]
    print("PASS  146097 daily seeds and research targets across a full Gregorian cycle")


def screen(folder, keys):
    return memoryview(frame(folder, "xj"+keys)).cast("I")


def fieldwork(folder):
    # No premature identification from a live file or a damaged one.
    blank = screen(folder, "")
    check_text(blank, 235, 62, "UNIDENTIFIED", 2)
    check_text(screen(folder, "v"), 372, 97, "CARRIER LOST")
    place(folder, 1, "second-chance.xlog", 10)
    slot(folder, 2).write_bytes(Path("docs/flights/42.xlog").read_bytes()[:-1] + b"!")
    assert screen(folder, "") == blank

    # A loss identifies an ecology. More records of it do not count twice.
    place(folder, 3, "breach.xlog", 20)
    place(folder, 4, "breach.xlog", 30)
    check_text(screen(folder, ""), 167, 51, 1)
    check_text(screen(folder, "v"), 371, 90, "01   /   THE WINDOW")
    check_text(screen(folder, "v_"), 372, 97, "CARRIER LOST")
    place(folder, 5, "42.xlog", 40)
    place(folder, 6, "18.xlog", 50)
    for key, seed, gap in [("3", 42, 11), ("4", 18, -25)]:
        view = screen(folder, key)
        check_text(view, 327, 203, f"{gap:+d}")
        check_text(view, 459, 203, seed)
        free = memoryview(frame(folder, "", seed)).cast("I")
        assert screen(folder, key+"_") != free
        assert screen(folder, key+"_i") == free
        assert screen(folder, key+"_s_pi~") == memoryview(frame(folder, "s_p~", seed)).cast("I")
    for n, seed in enumerate((0, 1, 4), 7):
        record(folder, n, n*10, seed, "9"+"_"*30)
        if n == 7:
            check_text(screen(folder, "v"), 371, 90, "02   /   ROOT CONTACT")
    check_text(screen(folder, ""), 167, 51, 5)
    check_text(screen(folder, "v"), 371, 90, "03   /   THE CONTROL")
    assert screen(folder, "4v~") == screen(folder, "4")
    # Put all the discoveries beyond Flight Records. The same five
    # ecologies and full set of transmissions must still be present.
    complete = screen(folder, "")
    for n in range(64):
        place(folder, 10+n, "second-chance.xlog", 200+n)
    assert complete == screen(folder, "")
    print("PASS  sealed field notes, opposite cuts, practice, all signals and older records")


def observations(folder):
    # Look up real contrasts for a mix of experiments and sample ticks.
    # The chosen triplet must come from one assay, even on ties.
    options = {}
    for n, seed in enumerate((42, 47, 52, 57, 62, 67)):
        script = "0"*(n%3) + "s6+0s1-2s3+0" + "9"*30
        path = slot(folder, n)
        result = game.invoke("--run", seed, script, path, expected=2)
        rows = game.rows(result.stdout)
        assert rows[-1]["outcome"]
        for a, b in zip(rows, rows[1:]):
            if b["trials"] == a["trials"]:
                continue
            gaps = tuple(b["b_"+c]-b["a_"+c] for c in ("plant", "bacteria", "toxin"))
            action = b["op"]//8 - 1
            options.setdefault(action, []).append((sum(map(abs, gaps)), -seed, gaps))
    def check():
        view = screen(folder, "3")
        for action, cases in options.items():
            _, negseed, gaps = max(cases)
            y = 123 + (action-1)*16
            for i, diff in enumerate(gaps):
                check_text(view, 327+42*i, y, f"{diff:+d}")
            check_text(view, 459, y, -negseed)
        return view
    first = check()
    for i, path in enumerate(sorted(folder.glob("*.xlog"))):
        os.utime(path, (50-i, 50-i))
    assert first == check()
    print("PASS  journal compares single observed pairs independently of catalogue order")


if __name__ == "__main__":
    calendar()
    for test in (fieldwork, observations):
        with tempfile.TemporaryDirectory(dir="build") as tmp:
            test(Path(tmp))
