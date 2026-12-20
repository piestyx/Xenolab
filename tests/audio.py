"""Listen to the assembly mixer without opening a display or a sound device."""
from array import array
from math import cos, pi, sqrt
from pathlib import Path
import subprocess
import sys
import tempfile

sys.dont_write_bytecode = True
from catalog import frame, place, record
from debrief import check_text
from game import invoke, rows

MIX = Path("build/test_mix").resolve()
FRAME = 816                  # 34 ms, 24 kHz, two 16-bit samples per frame
COLUMNS = ("plant", "bacteria", "fungus", "feed", "toxin")


def render(keys, seed=42, block=816, folder=None):
    data = subprocess.check_output([MIX, str(seed), keys, str(block)], cwd=folder, timeout=10)
    assert len(data) == len(keys) * FRAME * 4
    samples = array("h", data)
    assert max(map(abs, samples)) <= 22528, "stereo limiter lost headroom"
    return samples


def energy(samples):
    return sqrt(sum(x*x for x in samples) / len(samples))


def amplitude(samples, hz):
    # Goertzel projection onto one candidate pitch.
    a = b = 0
    c = 2*cos(2*pi*hz/24000)
    for sample in samples:
        a, b = c*a - b + sample, a
    return 2*sqrt(a*a + b*b - c*a*b) / len(samples)


def pair(seed, channel, keys):
    # Dereference the same *printed* numbers a player can check. Only
    # 50–100 ms of each attack are needed to tell the two wells apart.
    result = rows(invoke("--run", seed, "s6+0").stdout)[-1]
    pcm = render(keys + "."*10, seed)
    for index, well in enumerate(("a", "b")):
        expected = 220 + 5*result[well+"_"+channel]
        start = (len(keys)-1)*FRAME + 3200*index + 160
        raw = pcm[2*start:2*(start+2160)]
        side, other = raw[index::2], raw[1-index::2]
        pitch = max(range(220, 721, 5), key=lambda f: amplitude(side, f))
        assert pitch == expected, (seed, channel, well, pitch, expected)
        assert energy(side) > 1.9*energy(other), (seed, channel, well)


def signals(folder):
    def read(keys):
        return memoryview(frame(folder, "xjv"+keys)).cast("I")
    check_text(read("143256"), 372, 97, "CARRIER LOST")
    for n, name in enumerate(("breach", "42", "18"), 1):
        place(folder, n, name+".xlog", n)
    for n, seed in enumerate((0, 1, 4), 4):
        record(folder, n, n, seed, "9"+"_"*30)
    before = {p: p.read_bytes() for p in folder.iterdir()}
    check_text(read("143254"), 550, 254, "LAST NOTE?")
    check_text(read("143256"), 371, 90, "04   /   SIX MINUTES EARLY")
    check_text(read("143256hl"), 371, 90, "03   /   THE CONTROL")
    check_text(read("h143256"), 371, 90, "02   /   ROOT CONTACT")
    check_text(read("l143256"), 371, 90, "01   /   THE WINDOW")
    check_text(read("1432hl56"), 371, 90, "03   /   THE CONTROL")
    for keys in ("xjv"+"1"*65, "xjv"+"143256"*12, "xjv"+"123456"*12):
        assert render(keys, folder=folder) == render(keys, block=71, folder=folder)
    # On the second tape the reply is one note ahead. Listen on the
    # right for a low A instead of the D that answers the first tape.
    for tape, hz in (("h", 220), ("l", 147)):
        pcm = render("xjv"+tape+"1"+"."*12, folder=folder)
        start = 4*FRAME+5500+120
        right = pcm[2*start+1::2]
        assert amplitude(right, hz) > 2*amplitude(right, 367-hz)
    assert before == {p: p.read_bytes() for p in folder.iterdir()}


if __name__ == "__main__":
    for seed in (42, 18):
        for i, channel in enumerate(COLUMNS):
            pair(seed, channel, "s........_ "+"j"*i)
    # Let the slide unfold without skipping. The sixth pair begins
    # on draw 84. Moving the cursor quickly must cancel the old B tone.
    pair(42, "plant", "s........_"+"."*83)
    pair(18, "toxin", "s........_ hljjjj")
    print("PASS  stereo pitches match both visible wells on all five channels, playback and fast scrubbing")
    for seed, keys in ((42, "s_ ....p.d.~._5__1_"+" "*9), (42, "9"+"_"*30),
                       (42, "8"+"_"*10), ("m2", "b_gjj_5__1_"+" "*6),
                       ("m6", "t05sj_pd~1_5__c_"), (42, "v"+"."*100)):
        take = render(keys+"."*30, seed)
        assert take == render(keys+"."*30, seed, 127)
        assert max(map(abs, take)) > 100
    with tempfile.TemporaryDirectory(dir="build") as tmp:
        signals(Path(tmp))
    print("PASS  stereo headroom, request size independence, audible replies and the silent route under the ice")
