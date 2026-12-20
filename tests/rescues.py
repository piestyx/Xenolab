"""Compare each rescue with the same ordinary flight, from impact to recovery."""
from pathlib import Path
import subprocess
import tempfile


# In menu order. Each entry gives the seed, the crew's decisions and one rescue.
CASES = [
    (214, "s6+0p1d55", "cc"),                                      # False Dawn
    (18, "6@0s6+0p1d", "g1a2551" + "0"*6),                        # Second Chance
    (79, "s1+0p1s5+1p2dd15kc", "25500"),                          # Borrowed Light
    (42, "s8-0p183s6-0p26g1a283s1+0p35", "mdd1655" + "0"*8 + "99"),  # Hairline Fracture
    (6, "s1-0p1s6+0p2kd715", "s3+0p3d55330000"),                  # The Last Slide
    (80, "s1+0p1s6-0p2kmd7520309c", "@0s5+1p3d155g3b1" + "0"*8),  # Nobody Home
]


# Only the player's part of each flight. Enter is _, Esc is ~ and Space waits.
KEYS = [
    "c__",
    "b_gjj_5__1_" + " "*6,
    "2_5__  ",
    "bmdd~1_6_5__" + " "*8 + "9__",
    "3s_pd~5__3__" + " "*4,
    "t05sj_pd~1_5__b_gl_" + " "*8,
]


def game(*args):
    return subprocess.check_output(["./xenolab", *map(str, args)], timeout=10)


def events(report):
    header, *lines = report.decode("ascii").splitlines()
    fields = header.split()
    return [{k: int(v, 16 if k == "hash" else 10)
             for k, v in zip(fields, line.split())} for line in lines]


def check_recording(case, ordinary, keys, report):
    number = case + 1
    data = ordinary.read_bytes()
    assert data[:8] == b"XLAB01R2"
    expected = f"XLAB01M{number}".encode() + data[8:]
    # A start-only log has no keys to pace. Exercise the full rescue at three rates.
    for gap in ((0, 1, 7) if keys else (0,)):
        driven = ordinary.with_suffix(f".{gap}.xlog")
        game("--drive", f"m{number}", keys, gap, driven)
        assert driven.read_bytes() == expected, (number, gap, keys)
    assert game("--replay", driven) == report + b"Replay verified\n"
    if number == 1 and not keys:
        check_markers(ordinary.parent, expected)


def flight(case, moves="", outcome=0, folder=None):
    seed, prefix, _ = CASES[case]
    if folder:
        path = folder / f"seed-{seed}-{outcome}.xlog"
        report = game("--run", seed, prefix + moves, path)
        check_recording(case, path, KEYS[case] if moves else "", report)
    else:
        report = game("--run", seed, prefix + moves)
    rows = events(report)
    assert rows[-1]["outcome"] == outcome, (seed, moves, rows[-1])
    return rows


def locks(rows):
    """Count strong correct pins once, on the event that created each slide."""
    return sum(b["award"] == 3 and b["trials"] > a["trials"]
               for a, b in zip(rows, rows[1:]))


def check_repeated_actions(case, start, folder):
    winners = []
    for op, action in enumerate("0123456789c"):
        # Select once, then keep applying. Exhausted doses must just be refused.
        path = folder / f"repeat-{case}-{action}.xlog"
        game("--drive", f"m{case+1}", action + "_"*30, 0, path)
        report, verified = game("--replay", path).rsplit(b"\n", 2)[:2]
        assert verified == b"Replay verified"
        rows = events(report)
        assert all(row["op"] == op for row in rows[start["event"]+1:])
        last = rows[-1]
        if action == "5":
            assert last["used"] == start["used"] + start["doses"]
            assert last["doses"] == 0
        else:
            assert last["outcome"] in (1, 2, 3), (case, action, last)
        if last["outcome"] == 1:
            winners.append(action)
    assert winners == (["9", "c"] if case == 0 else []), (case, winners)


def check_markers(folder, valid):
    def rejected(blob):
        path = folder / "invalid.xlog"
        path.write_bytes(blob)
        result = subprocess.run(["./xenolab", "--replay", path], capture_output=True, timeout=5)
        assert result.returncode == 2 and b"unsupported Xenolab log" in result.stderr

    # Unsupported number, version or another incident's perfectly valid marker.
    for marker in (b"XLAB01M0", b"XLAB01M7", b"XLAB02M1", b"XLAB01M2"):
        rejected(marker + valid[8:])
    # Both recordings have the right seed and valid ordinary hashes. The first
    # ends one event early, the second changes just the last inherited action.
    seed, prefix, _ = CASES[0]
    for tail in ("", "c"):
        path = folder / f"partial-{tail}.xlog"
        game("--run", seed, prefix[:-1] + tail, path)
        rejected(valid[:8] + path.read_bytes()[8:])


def check_rescues(folder):
    # Each comparison changes a decision, then lets the tank run until power loss.
    failures = ["0"*26, "551" + "0"*24, "525" + "0"*20, "mdd155" + "0"*14,
                "s3+0p3d553" + "0"*18, "@0s5+1p3d155" + "0"*13]
    starts, wins, losses = [], [], []
    assert len(CASES) == len(KEYS) == len(failures) == 6
    for case, (_, _, solution) in enumerate(CASES):
        prefix = flight(case, folder=folder)
        win = flight(case, solution, outcome=1, folder=folder)
        check_repeated_actions(case, prefix[-1], folder)
        loss = flight(case, failures[case], outcome=2)
        assert win[:len(prefix)] == loss[:len(prefix)] == prefix
        assert win[-1]["hold"] == 3 and loss[-1]["used"] == 30
        starts.append(prefix[-1])
        wins.append(win)
        losses.append(loss)

    # False Dawn. The reading appears to improve after a wait but the lamp goes out.
    dawn = starts[0]
    assert (dawn["toxin"], dawn["chem_err"], dawn["hold"]) == (16, 5, 1)
    wait = losses[0][dawn["event"] + 1]
    assert (wait["toxin"], wait["hold"]) == (11, 0)
    assert wins[0][-1]["tick"] == dawn["tick"]

    # Second Chance. Only the control still has the missing fungus.
    cut = starts[1]
    assert (cut["fungus"], cut["a_fungus"], cut["b_fungus"]) == (0, 67, 0)
    assert wins[1][-1]["fungus"] > 60

    # Borrowed Light. Bright UV helped the plant and increased toxin.
    light = wins[2][1]
    assert light["b_plant"] > light["a_plant"] and light["b_toxin"] > light["a_toxin"]
    assert starts[2]["uv"] == 100 and starts[2]["doses"] == 2
    flight(2, "2055" + "0"*19, outcome=2)  # A tick's delay after switching off.

    # Hairline Fracture. A cut before mending breaks containment immediately.
    seal = starts[3]
    assert (seal["leak"], seal["credits"], seal["doses"]) == (39, 6, 0)
    assert flight(3, "6", outcome=3)[-1]["leak"] == 40
    assert wins[3][-1]["leak"] == 39 and wins[3][-1]["credits"] == 0

    # The Last Slide. The same treatment pays differently depending on the pin.
    assert starts[4]["trials"] == 2 and starts[4]["credits"] == 0
    assert flight(4, "s3+1p3")[-1]["credits"] == 1
    assert flight(4, "s3+0p3")[-1]["credits"] == 3

    # Nobody Home. The graft makes the difference by one lamp. The radio is optional.
    assert losses[5][-1]["hold"] == 2
    assert locks(wins[5][:starts[5]["event"]+1]) == 2 and locks(wins[5]) == 3
    missed_pin = CASES[5][2].replace("+", "-")
    assert locks(flight(5, missed_pin, outcome=1)) == 2
    print("PASS  six rescue recordings at three draw cadences, incident markers and prefixes")
    print("PASS  66 single-action trials, paired losses, seal breach and optional downlink")


def return_signal(folder):
    # The extra transmission on the ice needs six different crews, including
    # across restarts. It can be reconstructed without a separate progress file.
    def deck():
        return subprocess.check_output([Path("xenolab").resolve(), "--frame", "42", "x", "6"],
                                       cwd=folder, timeout=5)

    def landing(number, index):
        game("--drive", f"m{number}", KEYS[number-1], 0, folder / f"xeno-{index:016x}.xlog")

    for index in range(1, 6):
        landing(index, index)
    five = deck()
    landing(5, 6)
    assert deck() == five
    landing(6, 7)
    six = deck()
    # The transmission covers the lower part of the panorama.
    box = slice(640 * 247 * 4, 640 * 291 * 4)
    assert six[box] != five[box] and deck() == six
    print("PASS  six distinct crew recordings restore the final transmission")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        check_rescues(Path(tmp))
        return_signal(Path(tmp))
