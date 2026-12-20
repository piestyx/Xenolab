"""Black-box release probes. No copy of the update equations in the tests."""
from collections import Counter
import os
from pathlib import Path
import statistics
import subprocess
import sys
import tempfile

GAME = "./xenolab"
READINGS = "plant bacteria fungus feed toxin uv".split()
WIN = "s6+0p1d6551" + "0"*9
RECOVERY = "6@0s6+0p1dg1a2551" + "0"*6
RESEARCH = "s6+0p1s1-2p2s3+0p3dd"


def invoke(*args, expected=0):
    result = subprocess.run([GAME, *map(str, args)], capture_output=True, timeout=10)
    assert result.returncode == expected, (args, result.returncode, result.stderr, result.stdout[-256:])
    return result


def rows(output):
    lines = output.decode("ascii").splitlines()
    names = lines[0].split()
    data = []
    for i, line in enumerate(lines[1:]):
        vals = line.split()
        assert len(vals) == len(names)
        row = {k: int(v, 16 if k == "hash" else 10) for k, v in zip(names, vals)}
        assert row["event"] == i and 0 <= row["tick"] <= row["used"] <= 30
        assert 0 <= row["hold"] <= 3 and 0 <= row["trials"] <= 3
        assert 0 <= row["credits"] <= 9 and 0 <= row["doses"] <= 5
        assert all(0 <= row[k] <= 100 for k in READINGS)
        assert not data or data[-1]["outcome"] == 0
        data.append(row)
    return data


def run(seed, commands):
    return rows(invoke("--run", seed, commands).stdout)


def to_limit(seed, commands):
    """Use an overlong policy, checking why the next event was refused."""
    result = invoke("--run", seed, commands, expected=2)
    trace = rows(result.stdout)
    assert result.stderr == f"Invalid operation at event {len(trace)}\n".encode()
    assert trace[-1]["outcome"] != 0, (seed, commands, trace[-1])
    return trace


def startup(directory):
    banner = invoke("--version").stdout
    assert banner.startswith(b"Xenolab v") and len(banner.splitlines()) == 1
    assert invoke("--help").stdout.startswith(banner)
    invoke("--version", "extra", expected=2)
    game = Path(GAME).resolve()
    flight = Path("docs/flights/second-chance.xlog").resolve()
    for args in ([], ["--open", flight]):
        failed = subprocess.run([game, *args], cwd=directory, capture_output=True,
                                env=dict(os.environ, DISPLAY=""), timeout=5)
        assert failed.returncode == 1 and b"DISPLAY" in failed.stderr
        assert not list(directory.iterdir()), "display failure left files behind"
    print("PASS  version, help and no recordings on failed display setup")


def persist(directory):
    for i, (seed, commands, keys) in enumerate([
        (42, WIN, "s_ r lh p d~_5__1_" + " "*9 + "thj~b_~"),
        (18, RECOVERY, "_ths_pd_gjj_5__1_" + " "*6),
        (1, "9cc1s6-1p1", "9_c__1_6sjh_p"),
        (2**64-1, "8"*10, "8" + "_"*10),
        (0, "9"*30, "9" + "_"*30),
        (15, "s6-0p1s1+0p2mk", "sh_p~1s_pma"),
        (6, "s3+0s1+0s6+0g2b4", "3s_~1s_~6s_bk_gkl_"),
        (18, "s6-0p1s5+0p2s4-0p3d55", "v~sh_pv~~5s_pv~~4sh_pvhhll~d~5__"),
    ]):
        path = directory / f"{i}.xlog"
        expected = invoke("--run", seed, commands, path).stdout
        assert expected == invoke("--run", seed, commands).stdout
        assert invoke("--replay", path).stdout == expected + b"Replay verified\n"
        for gap in (0, 1, 7):
            graphical = directory / f"{i}.{gap}.xlog"
            invoke("--drive", seed, keys, gap, graphical)
            assert graphical.read_bytes() == path.read_bytes(), (i, gap, seed, commands, keys)
    good = directory / "0.xlog"
    pristine = good.read_bytes()
    assert pristine[:8] == b"XLAB01R2"
    assert len(pristine) == 32 + 16*16
    invoke("--run", 8, "0", good, expected=2)
    assert good.read_bytes() == pristine
    damaged = directory / "damaged"
    for offset, first in [(8, 0), (16, 0), (32, 1), (52, 2), (72, 3), (len(pristine)-1, 16)]:
        blob = bytearray(pristine)
        blob[offset] ^= 1
        damaged.write_bytes(blob)
        result = invoke("--replay", damaged, expected=2)
        assert result.stderr == f"Replay divergence at event {first}\n".encode()
    for blob in [b"", pristine[1:], pristine[:-1], pristine+b"x", pristine*5]:
        damaged.write_bytes(blob)
        invoke("--replay", damaged, expected=2)
    print("PASS  event hashes, eight UI recordings at three frame cadences, corrupt inputs, first divergence")


def mechanics():
    for bad in ["", "-1", "+4", "33x", "18446744073709551616"]:
        invoke("--run", bad, "", expected=2)
    for invalid in ["55", "k", "m", "d", "p1", "s6+0p1p1", "s6+0s6-1",
                    "s6+0s1-1s2+2s3-0", "s7+1", "s4-2", "s5+2", "s6+0g2a1",
                    "s6+0g1b0g1a1", "s0+1", "s", "@0s1+0", "0@1s6+0", "@", "g1b9"]:
        invoke("--run", 42, invalid, expected=2)
    scans = run(42, "99cc99")
    for a, b in ((1, 2), (3, 4), (4, 6)):
        assert all(scans[a][k] == scans[b][k] for k in READINGS)
    assert scans[-1]["tick"] == 0 and scans[-1]["used"] == 6
    assert (scans[0]["bio_err"], scans[1]["bio_err"], scans[3]["chem_err"]) == (5, 2, 2)
    for seed in range(30):
        with_scans = run(seed, "9c0s6+09c0")[-1]
        without = run(seed, "0s6+00")[-1]
        assert all(with_scans[k] == without[k] for k in READINGS + ["tick", "last_delta"])
    for seed, gap, sign in [(42, 11, "+"), (18, -25, "-")]:
        probe = run(seed, "s6"+sign+"0p1m6")
        initial, pair, paper, repair, cut = probe
        assert pair["last_delta"] == gap and pair["award"] == 3
        assert (pair["a_plant"], pair["b_plant"], pair["a_toxin"], pair["b_toxin"]) == (
            (13, 24, 85, 46) if seed == 42 else (49, 24, 61, 61))
        assert all(initial[k] == pair[k] for k in READINGS)
        assert repair["used"] == paper["used"] == 2 and repair["tick"] == 0
        assert paper["credits"] == 3 and repair["credits"] == 1
        assert cut["leak"] == pair["leak"] == 15
        assert run(seed, "6@0s6+0")[-1]["last_delta"] == gap
    drift = run(12, "44449444449")
    assert drift[4]["leak"] == 20 and drift[4]["bio_err"] == 8
    assert drift[-1]["leak"] == 30 and drift[-1]["bio_err"] == 5
    a = run(18, "s6-0p1k0")
    assert a[3]["bio_err"] == 5 and a[4]["bio_err"] == 4
    assert run(42, "4"*14)[-1]["outcome"] == 3
    assert run(42, "c"*30)[-1]["outcome"] == 2
    win = run(42, WIN)
    assert [r["hold"] for r in win[-4:]] == [0, 1, 2, 3]
    assert win[-1]["outcome"] == 1
    # Exactly action 30, reaching the breach threshold and holding for three.
    edge = run(0, "9"*11 + RESEARCH + "g3a36551" + "3"*8)[-1]
    assert (edge["leak"], edge["used"], edge["hold"], edge["outcome"]) == (40, 30, 3, 1)
    assert run(42, "9"*15 + WIN)[-1]["outcome"] == 1
    assert run(42, "9"*16 + WIN[:-1])[-1]["outcome"] == 2
    assert run(42, WIN[:-2] + "99")[-1]["outcome"] == 1
    assert run(42, WIN[:-2] + "4")[-1]["hold"] == 0
    assert run(18, RECOVERY)[-1]["outcome"] == 1
    # A poor decision followed by sixteen inactive turns should not change
    # the test on a drop saved before those turns.
    assert run(18, "6" + "0"*16 + "@0s6+0")[-1]["last_delta"] == -25
    paid = run(18, "s6-0p1s5+0p2s4-0p3")
    assert paid[-1]["credits"] == 9
    for track in "km":
        all_levels = "s6-0p1s5+0p2s4-0p3" + track*2
        assert run(18, all_levels)[-1]["credits"] == 3
        invoke("--run", 18, all_levels+track, expected=2)
    for seed, policy, saved in [(42, "6551", 1), (42, "551", 2), (18, "6551", 2), (18, "551", 1)]:
        assert to_limit(seed, "s6+0p1d" + policy + "0"*30)[-1]["outcome"] == saved
    print("PASS  uncertainty, exposure, experiment locks, publication, repair, hold/reset, last action, graft rescue")


def views():
    def frame(keys, seed=42, n=4):
        fb = invoke("--frame", seed, keys, n).stdout
        assert len(fb) == 640*360*4
        return fb
    lab = frame("")
    assert frame("n18_") == frame("", 18) != lab
    assert frame("n18446744073709551615_") == frame("", 2**64-1)
    assert frame("n18446744073709551616_") != frame("", 0)
    assert frame("n100000000000000000000_") != frame("", 10**19)
    assert frame("?n~") == lab == frame("r_")
    assert frame("8" + "_"*10 + "r") == lab
    distinct = ["", "s", "s_", "s_g", "s_b", "t", "?", "?_", "?__", "n", "8"+"_"*10]
    assert len({frame(keys) for keys in distinct}) == len(distinct)
    assert frame("s_", 18, 85) != frame("s_", 18, 20)
    assert frame("s_h", 18, 85) != frame("s_", 18, 85)
    print("PASS  views, animations, u64 seed entry and restart")


def balance(n):
    # Inputs come only from published/visible readings. No recipe or seed lookup.
    # Use separate executions for observation and the branch to avoid inspecting
    # any future result when choosing an intervention.
    scores, costs, choices = Counter(), [], Counter()
    for seed in range(n):
        for key in "0123456789c":
            if key == "5":
                blocked = rows(invoke("--run", seed, "55", expected=2).stdout)
                assert len(blocked) == 2 and not blocked[-1]["doses"]
                final = blocked[-1]
            else:
                final = to_limit(seed, key*31)[-1]
            scores[key] += final["outcome"] == 1
        readings = run(seed, RESEARCH)
        cut, uv, food = [readings[i]["last_delta"] for i in (1, 3, 5)]
        path = "65551" if cut >= 2 else "555133" if food >= 2 else "1555" if uv < 0 else "555"
        choices[path] += 1
        end = to_limit(seed, RESEARCH + path + "0"*30)[-1]
        assert end["outcome"] == 1, (seed, cut, uv, food, end)
        costs.append(end["used"])
        for policy in ("555", "555133", "65551"):
            final = to_limit(seed, RESEARCH + policy + "0"*30)[-1]
            scores[policy] += final["outcome"] == 1
    assert all(scores[k] == 0 for k in "0123456789c")
    assert max(scores.values()) < n * .85 and len(choices) == 4
    print(f"PASS  {n} seeds. Single-action wins 0 (second dose blocked). Fixed policies after research")
    for policy in ("555", "555133", "65551"):
        print(f"  {policy:<8} {scores[policy]}/{n}")
    print(f"  adaptive {n}/{n}, actions min/median/max {min(costs)}/{statistics.median(costs)}/{max(costs)}")
    print(f"  observed paths {dict(choices)}")


if __name__ == "__main__":
    if sys.argv[1:] == ["--balance"]:
        balance(600)
    else:
        with tempfile.TemporaryDirectory(dir="build") as tmp:
            startup(Path(tmp))
            persist(Path(tmp))
        mechanics()
        views()
        balance(60)
