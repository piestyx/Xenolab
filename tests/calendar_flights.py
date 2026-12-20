"""Read the UTC calendar and daily scores from the headless game window."""
from datetime import datetime, timedelta, timezone
import os
from pathlib import Path
import sys
import tempfile

sys.dont_write_bytecode = True
import game
from debrief import check_text, frame


FOCUS = ((1, "HIGH UV"), (3, "ADD NUTRIENT"), (6, "CUT FUNGUS"))


def utc_today():
    return datetime.now(timezone.utc).date()


def calendar(days):
    today = frame(42, "xd")
    for age, seed in enumerate(days[:7]):
        keys = "xd" + "h" * age
        panel = frame(42, keys)
        treatment, name = FOCUS[seed // 3 % 3]
        check_text(panel, 342, 53, seed, 2)
        check_text(panel, 464, 60, "FLIGHT ARCHIVE  /  UTC" if age else "TODAY  /  UTC")
        check_text(panel, 400, 157, name)
        check_text(panel, 418, 236, "NO LANDING YET")
        check_text(today, 28 + 42 * (6 - age), 300, seed % 100)
        lab = frame(42, keys + "_")
        assert lab == frame(seed, "")
        check_text(lab, 156, 11, "DAILY FLIGHT")
        check_text(lab, 149, 270, name)
        check_text(lab, 118, 270, 20)
        published = frame(seed, f"{treatment}s_p~")
        check_text(published, 149, 270, "PUBLISHED")
        check_text(published, 118, 270, 18)
    assert frame(42, "xdhhhhhhh") == frame(42, "xdhhhhhh")
    assert frame(42, "xdhhd") == frame(42, "xdhl") == today
    check_text(frame(days[7], ""), 158, 11, "LIVE HABITAT")
    assert frame("daily", "") == frame(days[0], "")
    for seed, path in [("daily", "today.xlog"), (days[0], "numeric.xlog")]:
        game.invoke("--drive", seed, "s_p~1_ ", 0, path)
    game.invoke("--run", days[0], "s6+0p110", "operations.xlog")
    log = Path("today.xlog").read_bytes()
    assert log == Path("numeric.xlog").read_bytes() == Path("operations.xlog").read_bytes()


def paired_wins(days):
    # Select a short win from this week's actual worlds. Two other papers
    # fund the doses, so we can vary publication of slide three independently.
    for age, seed in enumerate(days[:7]):
        focus, _ = FOCUS[seed // 3 % 3]
        assays = f"s5+0p1s4-0p2s{focus}+0"
        slide = game.run(seed, assays)[-1]
        if slide["credits"] < 4:
            continue
        # The requested paper counts even with a wrong or flat prediction.
        if slide["last_delta"] > 0:
            assays = assays[:-2] + "-0"
        for route in ("555", "1555", "555133", "65551"):
            moves = route + "0" * 30
            end = game.to_limit(seed, assays + "dd" + moves)[-1]
            if end["outcome"] == 1 and end["used"] < 19:
                tail = "dd" + moves[:end["tick"]]
                return age, assays, tail, end["used"]
    raise AssertionError(f"No short matched flight for {days[:7]}")


def scores(days):
    age, assays, tail, fast = paired_wins(days)
    seed = days[age]

    def record(number, commands, actions):
        name = f"xeno-{number:016x}.xlog"
        result = game.rows(game.invoke("--run", seed, commands, name).stdout)[-1]
        assert (result["outcome"], result["used"]) == (1, actions)
        assert result["award"] < 3  # no correct prediction bonus on the focus slide
        os.utime(name, (number, number))
        return Path(name)

    def check_score(best, star):
        # Every frame starts a fresh process and rebuilds progress from disk.
        panel = frame(42, "xd" + "h" * age)
        check_text(panel, 418, 236, best)
        check_text(panel, 531, 236, "STAR EARNED" if star else " " * 11)
        check_text(frame(42, "xl_"), 30, 299, "RESEARCH STAR" if star else "DAILY FLIGHT")

    # Neither an unfinished experiment nor a breach is a saved habitat.
    for number, moves in enumerate((assays + "p3", "8" * 10), 4):
        path = f"xeno-{number:016x}.xlog"
        game.invoke("--run", seed, moves, path)
        os.utime(path, (0, 0))
    check_text(frame(42, "xd" + "h" * age), 418, 236, "NO LANDING YET")

    # Extra scans consume actions without advancing the culture.
    filed = assays + "p3" + tail
    record(1, "9" * (20 - fast) + filed, 21)
    check_score(21, False)
    record(2, assays + tail, fast)
    check_score(fast, False)
    path = record(3, "9" * (19 - fast) + filed, 20)
    valid = path.read_bytes()
    path.write_bytes(valid[:-1] + bytes([valid[-1] ^ 1]))
    check_score(fast, False)
    path.write_bytes(valid)
    check_score(fast, True)
    other = frame(42, "xd" + ("h" if age == 0 else ""))
    check_text(other, 418, 236, "NO LANDING YET")


if __name__ == "__main__":
    home = Path.cwd()
    game.GAME = str(home / "xenolab")
    for attempt in range(2):  # A midnight rollover can change the seed between processes.
        today = utc_today()
        dates = [int((today - timedelta(days=i)).strftime("%Y%m%d")) for i in range(8)]
        try:
            with tempfile.TemporaryDirectory() as directory:
                os.chdir(directory)
                try:
                    calendar(dates)
                    scores(dates)
                finally:
                    os.chdir(home)
        except AssertionError:
            if attempt or today == utc_today():
                raise
        else:
            break
    print("PASS  UTC week, focus, daily seed parity, local best, publication and 20-action star")
