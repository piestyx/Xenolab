"""Build the Linux player ZIP from the same file list as the source archive."""
from pathlib import Path
import stat
import sys
from zipfile import ZIP_DEFLATED, ZipFile, ZipInfo


START_HERE = """XENOLAB   /   KESTREL 09                                  Linux x86-64

Unpack the game into a folder you can write to. Open a terminal there
and run ./xenolab under X11 or XWayland. If the extractor dropped the
execute permission, run chmod +x xenolab first.

I’d start with F for First Flight. When the autopilot tells you to cut
the fungus, press S to try it on glass. The tank can wait.

F1 opens the guide in the lab. X returns to the deck. Q quits.
U toggles sound. Audio uses a local PulseAudio or PipeWire-Pulse server.
For a silent start, run XENOLAB_AUDIO=0 ./xenolab
For a smaller window, run XENOLAB_SCALE=1 ./xenolab

Launch from the same folder and press C to continue. Keep your
xeno-*.xlog files when you move or update the game. They hold your
flights, rescue lights, journal and daily scores.

I used AI to design, implement and test Xenolab, including its graphics
and sound. I’ve included the source and the full flight manual (README.md).
https://github.com/piestyx/Xenolab
"""


def add(archive, name, data):
    # Use a fixed DOS timestamp and Unix file modes on every build host.
    entry = ZipInfo(name, (1980, 1, 1, 0, 0, 0))
    entry.create_system = 3
    mode = 0o755 if name == "xenolab" else 0o644
    entry.external_attr = (stat.S_IFREG | mode) << 16
    archive.writestr(entry, data, compress_type=ZIP_DEFLATED, compresslevel=9)


if __name__ == "__main__":
    with ZipFile(sys.argv[1], "w") as package:
        add(package, "START-HERE.txt", START_HERE.encode("utf-8"))
        for filename in sys.argv[2:]:
            add(package, filename, Path(filename).read_bytes())
