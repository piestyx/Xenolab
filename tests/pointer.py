"""Optional local X11 flights using only mouse clicks in logical pixels."""
from pathlib import Path
from datetime import datetime, timezone
import struct
import subprocess
import sys
import tempfile


def play(folder, steps, *options):
    clicks = [f"click={x},{y}" for x, y in steps]
    subprocess.run([sys.executable, "tests/display.py", *options,
                    "--cwd", folder, "--scale", "1", *clicks], check=True, timeout=45)
    return {p: p.read_bytes() for p in folder.glob("xeno-*.xlog")}


def flight(seed, script, steps):
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        folder = Path(tmp)
        runs = play(folder, steps, "--seed", "42").values()
        expected = folder / "expected.xlog"
        subprocess.run(["./xenolab", "--run", str(seed), script, expected],
                       stdout=subprocess.DEVNULL, check=True, timeout=10)
        assert expected.read_bytes() in runs, [
            (struct.unpack_from("<Q", buf, 8)[0],
             [op for op, _, _ in struct.iter_unpack("<IIQ", buf[32:])]) for buf in runs
        ]


if __name__ == "__main__":
    # Positions of the five large keys along the bottom of the case.
    a, b, c, d, e = ((65 + 126*i, 340) for i in range(5))
    # Start a new seed on the keypad. Cut too soon, recover the missing
    # fungus from an archived assay and win. Compare the entire event log.
    flight(18, "6@0s6+0p1dg1a2551000000", [
        e, b, c, d, (286, 272), e,                  # guide, radio, return
        (26, 274), (376, 290), (571, 290), a,      # new seed 18
        a, d, (352, 150), (136, 301), (246, 301), d,  # cut, trace, tick 0, test 6
        (344, 143), (344, 159), (600, 151), (600, 151), a,
        (277, 285), (275, 40), (365, 40), (25, 308), (45, 308),
        b, c, (490, 298), e, a, c,                 # publish, refill, radio, graft
        (563, 186), (495, 186), a,                 # well A, fungus
        (365, 266), a, a, (365, 212), a, (365, 200),
        *([a]*6), (565, 252), e,
    ])
    # Reopen the older of two results and transfer from B.
    flight(42, "s6-0p1s1+2g1b2", [
        b, (600, 151), a, b, (327, 50),            # slide 1, publish, return
        (360, 210), b, (360, 142), a, d,           # high UV, toxin, notebook
        (220, 93), a, c, (560, 185), a,            # row 1, B fungus, inject
    ])
    # No seed argument and no recordings. Check that the instructor
    # blocks a premature live cut and publication before comparing toxin.
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        guided = play(Path(tmp), [
            (437, 117), a, b, a,                       # First Flight, test on glass
            (277, 285), b, (25, 308), b, c, (327, 50), # step 6, toxin, publish, refill
            a, (365, 266), a, a, (365, 212), a,        # cut, two doses, high UV
            (365, 200), *([a]*9),                      # wait for the third lamp
        ])
        assert list(guided.values()) == [Path("docs/flights/42.xlog").read_bytes()]
    print("PASS  mouse-only grafts and guided First Flight match the expected recordings")

    # Take over Borrowed Light and leave after turning off UV. Restart the
    # application, inspect the recording and use Continue to finish it.
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        folder = Path(tmp)
        original = play(folder, [
            (450, 187), (445, 125), d, d, c,           # rescue 3, hint, take over
            (160, 273), (160, 273), (160, 273),        # crew tape and clue
            (365, 226), a,                             # low UV
        ])
        assert len(original) == 1
        resumed = play(folder, [
            (449, 221), (442, 89), c, (65, 14),        # records, open, back to deck
            (450, 84), (365, 266), a, a,               # continue, two doses
            (365, 200), a, a,                          # wait twice
        ])
        assert len(resumed) == 2 and original.items() <= resumed.items()
        for keys, runs in (("2_", original), ("2_5__  ", resumed)):
            expected = folder / f"expected-{len(runs)}.xlog"
            subprocess.run(["./xenolab", "--drive", "m3", keys, "0", expected],
                           check=True, timeout=10)
            assert expected.read_bytes() in runs.values()
    print("PASS  mouse-only rescue and Continue preserve the original and save a winning branch")

    # A rejected purchase must not fork. A repair in the notebook must do
    # so, even though the first accepted operation was outside the lab.
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        folder = Path(tmp)
        original = play(folder, [(450, 187), (445, 150), c])
        resumed = play(folder, [
            (450, 84), c, b, (50, 14),      # no new assay to publish
            (450, 84), c, d,                 # continue again, repair the seal
        ])
        assert len(resumed) == 2 and original.items() <= resumed.items()
        expected = folder / "repair.xlog"
        subprocess.run(["./xenolab", "--drive", "m4", "bm", "0", expected], check=True)
        assert expected.read_bytes() in resumed.values()
    print("PASS  Continue forks on the first accepted notebook operation")

    # Rescue, inspect both links from the debrief, read the first journal
    # signal, then start a new expedition on the original crash seed.
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        folder = Path(tmp)
        logs = play(folder, [
            (448, 185), c, (541, 250), a, a,       # False Dawn, scan twice
            (563, 303), a, e, b, e, (108, 130), e, # debrief, event, slide, graph
            e, (42, 15), (449, 292), d, b, e, c,   # report, deck, journal, signal, practice
            (362, 211), a,                         # high UV on seed 214
        ])
        assert len(logs) == 2
        for seed, keys in (("m1", "c__"), ("214", "1_")):
            expected = folder / f"{seed}.xlog"
            subprocess.run(["./xenolab", "--drive", seed, keys, "0", expected], check=True)
            assert expected.read_bytes() in logs.values()

    with tempfile.TemporaryDirectory(dir="build") as tmp:
        today = lambda: int(datetime.now(timezone.utc).strftime("%Y%m%d"))
        start = today()
        logs = play(Path(tmp), [(450, 249), (35, 301), b, d, c])
        assert len(logs) == 1
        assert struct.unpack_from("<Q", next(iter(logs.values())), 8)[0] in (start, today())
    print("PASS  mouse-only debrief, field journal, practice flight and UTC calendar")
