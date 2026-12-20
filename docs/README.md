[Xenolab v2.0 · Flight manual](../README.md)

# Inside Xenolab

If you’ve just crashed and the autopilot is telling you to cut the fungus,
I’d start with [your first slide](../README.md#your-first-slide).
If you’re wondering what the executable does on your machine, this is
where I’d start reading the code.

![The flight deck on a fresh installation, with First Flight selected and six rescue lamps unlit.](deck.png)

## What the game reads and writes

| When | What happens | Where to look |
| --- | --- | --- |
| You start the game | The game reads its arguments and environment. With no arguments it opens the deck. A seed or a rescue number such as `m4` launches a flight directly. | [Entry point](../src/start.inc) |
| You visit the deck | The game verifies local flight recordings in the working directory. It rebuilds the journal, rescue lights and daily scores, and lists up to 64 recent flights. | [File list](../src/catalog.inc) · [Flight deck](../src/deck.inc) |
| You play a daily flight | The game reads the computer’s clock to work out the UTC date. The same eight digits select the same crash on any machine. | [Calendar](../src/calendar.inc) · [Daily rules](../src/daily.inc) |
| You open a window | The game opens a local Unix socket to X11 or XWayland, looks for the display cookie and sends the server the window and its pixels. | [Display setup](display.md) · [X11 client](../src/x11.s) |
| You enable sound or start with it on | The game sends stereo samples to the local PulseAudio socket. It requests playback only. **U** closes the stream or tries to open it again. | [Sound settings](display.md#sound) · [Audio client](../src/pulse.inc) · [Mixer](../src/sound.inc) |
| You start or resume a flight | Linux supplies random bits for a fresh recording name. A flight resumed from the deck waits for your first accepted move before writing a file. Rolling a seed also uses Linux’s random number generator. | [Controls](../src/ui.inc) · [File operations](../src/log.inc) |
| You make a decision | The recorder saves the operation and a check on the resulting state. A file contains a seed, a rules identifier, counts, operations and hashes. It contains no display credentials, screenshots or keystroke transcript. | [Recording guide](recording.md) |
| You play back a file | The game reads the file you specify and repeats the decisions. A mismatch stops playback. | [Replay code](../src/log.inc) |

The game has no updater, telemetry or online services. It doesn’t need
administrator privileges. The Python scripts are for testing and packaging. They play no
part in running the game.

## Build and inspect a copy

You’ll need Linux x86-64, GNU Make and GNU binutils. From the top of the source tree,
these commands assemble and link the game, then inspect the executable.

```sh
make
./xenolab --version
make check-elf
readelf -lW xenolab
readelf -dW xenolab
nm -u xenolab
```

I expect `Xenolab v2.0`, a non-executable stack, no program interpreter,
no dynamic section and no undefined symbols. Those checks tell you how
the executable was linked. To see what it actually does, follow the
[entry point](../src/start.inc) or look for `syscall` in [the source](../src/).

To compare a packaged executable with a fresh build, run this from the
unpacked folder. It keeps a copy of the packaged binary under `build/`.

```sh
mkdir -p build
cp xenolab build/packaged
make -B
cmp build/packaged xenolab
```

If the bytes match, `cmp` prints nothing. Different assembler or linker
versions can change the binary, so compare tool versions as well if you
get a difference.

## Run the release checks

| Command | What it checks |
| --- | --- |
| `make test` | ELF layout and size under 90,000 bytes, rendering bounds, stereo pitch and levels, 200 worlds, guided flights, rescues, debriefs, journal entries, calendar dates, daily scores, damaged files and the five example flights |
| `make balance` | Strategies on 600 expeditions and 365 daily flights, including the optional research star |
| `make sweep` | Which of seven fixed treatment sequences can reach the target across 30,000 worlds, ignoring the cost of supplies |
| [`make test-window`](display.md#test-the-window) | Mouse-only flights, a guided win, grafts, a resumed rescue, debrief, journal, practice and daily calendar in real X11 windows. A private audio test checks mute, reconnect and server loss |
| `make player` | Test and build a Linux ZIP with the executable, quick start guide, manual, source, tests and example flights |
| `make dist` | Build the player ZIP and a source tarball, each with a SHA-256 checksum |

The automated tests use Python 3.7 or later with the standard library and
the build tools above. Only the window tests need a display and the host’s
`libX11.so.6`. Packaging also requires GNU tar, gzip and `sha256sum`.
To check a copy of the archive against its accompanying checksum, run
the following from the project root.

```sh
make dist
(cd build && sha256sum -c xenolab-v2.0-linux-x86_64.*.sha256)
```

I keep the downloads and checksums out of the source tree on GitHub. The
checksum detects a changed download if you have a trusted copy of the checksum.

## How the lab works

- The [crew tapes](../src/rescue.inc) come with the exact decisions that put
  each crew in trouble. The game plays them through the ordinary simulation
  before you take over. The [instructor](../src/coach.inc) and the
  [mouse controls](../src/pointer.inc) use the same actions you can play
  on the keyboard.
- The [microscope](../src/specimen.s) draws the specimen from the readings you can see.
  The [console](../src/screens.inc) and [downlink](../src/signal.s)
  share the same software framebuffer.
- The [synthesiser](../src/sound.inc) reads the same step and channel as the
  microscope. It plays the control first and the treated drop second.
  [Here’s how the sound reaches your headphones](display.md#sound).
- The [flight recorder](recording.md) explains the input language, binary
  format, state checks and assembly interfaces.
- The [debrief](../src/debrief.inc) uses the readings available to the pilot.
  The [field journal](../src/journal.inc) compares experiments across
  [verified flights](recording.md#what-the-journal-keeps).
- **Spoilers** · The [worked flights](flight-tests.md) show two treatments
  that look identical in isolation, and a rescue using an old drop.
  [Inside the culture](world.md) gives the hidden rules and the actual values
  behind the readings.

## Artwork

I use the [flower from my website](https://piestyx.dev/projects/xenolab/)
on the manual and in the window switcher. The [32 × 32 icon](../src/icon.inc)
is part of the executable. The screenshots in the manual come from the
running game.

<details>
<summary>Under the Ice · first transmission</summary>

![A suited figure on the ice facing another Kestrel beneath a fissure.](under-ice.png)

The [shortwave receiver](../src/receiver.inc) has its own
[animated view beneath the ice](../src/echo.inc). I’ve left the other transmissions
for you to find. Try tapping back on the glass.

</details>

| Background | Small | 2048 × 2048 |
| --- | --- | --- |
| Transparent | [SVG](assets/xenolab.svg) · [PNG](assets/xenolab.png) | [PNG](large/xenolab.png) |
| Dark | [SVG](assets/xenolab-dark.svg) · [PNG](assets/xenolab-dark.png) | [PNG](large/xenolab-dark.png) · [JPG](large/xenolab-dark.jpg) |
| Light | [SVG](assets/xenolab-light.svg) | [PNG](large/xenolab-light.png) · [JPG](large/xenolab-light.jpg) |
