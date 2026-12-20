"""Read the actual debrief display and compare its evidence with the flight log."""
from pathlib import Path
import sys
import tempfile

sys.dont_write_bytecode = True
import game


# Seed, cockpit keys, observation and highlighted event. The last two attempts
# differ only by one scan, leaving one or two lamps at the end of the same rescue.
EDGE = "9" + "_"*11 + "6s_p~1skh_p~3s_pdd_gjjj_6_5__1_3" + "_"*8
HOME = "t05sj_pd~1_5__"
CASES = [
    (42, "s_pd~_5__1_" + " "*9, "FIRST LIGHT", 14),
    ("m1", "c__", "TIME STOOD STILL", 7),
    ("m2", "b_gjj_5__1_" + " "*6, "SECOND PULSE", 5),
    (0, EDGE, "BY A BREATH", 32),
    (42, "8" + "_"*10, "THE SEAL GAVE WAY", 10),
    (42, "9" + "_"*30, "FROZEN IN TIME", 30),
    (42, " "*30, "NO CONTROL", 30),
    (18, "_" + " "*29, "THE MISSING THREAD", 1),
    (42, "s_~" + " "*29, "UNSENT RESULTS", 30),
    (42, "s_p~" + " "*28, "NO FIRST LIGHT", 30),
    ("m1", " "*26, "LIGHTS OUT", 6),
    ("m6", HOME + "c_" + " "*12, "A LATE SIGNAL", 34),
    ("m6", HOME + " "*13, "ONE CHECK SHORT", 34),
]


# Use the game's own 5x7 stencil so a change in lettering or panel colour
# needn't invalidate tests of the text. Sample just the values under test.
font = Path("src/draw.inc").read_text().split("typeface:", 1)[1].split("rim:", 1)[0]
glyphs = [list(map(int, line[6:].split(","))) for line in font.splitlines() if line.startswith(".byte ")]


def check_text(pixels, x, y, value, scale=1):
    background = pixels[y*640+x-1]
    for i, char in enumerate(str(value) + " "):
        start = y*640 + x + i*6*scale
        for row, mask in enumerate(glyphs[ord(char)-32][:7]):
            actual = sum(16 >> col for col in range(5)
                         if pixels[start+(640*row+col)*scale] != background)
            assert actual == mask, (x, y, value, char, row, actual, mask)


def frame(seed, keys):
    return memoryview(game.invoke("--frame", seed, keys, 1).stdout).cast("I")


def check_flight(seed, keys, title, event, path):
    game.invoke("--drive", seed, keys, 0, path)
    replay = game.invoke("--replay", path).stdout
    assert replay.endswith(b"Replay verified\n")
    rows = game.rows(replay[:-len(b"Replay verified\n")])
    pixels = frame(seed, keys + "y")
    check_text(pixels, 24, 222, title, 2)
    check_text(pixels, 459, 47, event)
    check_text(frame(seed, keys + "yt"), 387, 49, event)
    assert frame(seed, keys + "yt~") == pixels
    assert pixels[61*640 + 50 + event*336//(len(rows)-1)] == 0xffbd58
    for i, field in enumerate("plant bacteria toxin fungus feed uv leak hold".split()):
        check_text(pixels, 517, 86+i*15, rows[event-1][field])
        check_text(pixels, 581, 86+i*15, rows[event][field])
    slides = [b for a, b in zip(rows, rows[1:]) if b["trials"] > a["trials"]]
    if slides:
        assert frame(seed, keys + "yb~") == pixels
        pair = max(slides, key=lambda row: abs(row["last_delta"]))
        key = ("plant", "bacteria", "toxin")[(pair["op"] >> 1) & 3]
        check_text(pixels, 66, 286, pair["trials"])
        check_text(pixels, 221, 286, key.upper())
        check_text(pixels, 323, 286, pair["a_" + key])
        check_text(pixels, 391, 286, pair["b_" + key])
        check_text(pixels, 490, 286, f'{pair["last_delta"]:+d}')
    else:
        check_text(pixels, 24, 287, "NO SLIDES ON FILE.")


if __name__ == "__main__":
    with tempfile.TemporaryDirectory() as directory:
        for i, case in enumerate(CASES):
            check_flight(*case, Path(directory) / f"{i}.xlog")
    seed, keys, *_ = CASES[0]
    assert frame(seed, keys + "y~") == frame(seed, keys)
    print("PASS  debrief observations, event markers, before/after readings and measured slide gaps")
