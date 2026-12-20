[Xenolab v1.1 · Flight manual](../README.md)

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
| You visit the deck | The game looks for local recordings in the working directory. It verifies recent flights for the list and checks older rescue wins for the six lights. | [File list](../src/catalog.inc) · [Flight deck](../src/deck.inc) |
| You open a window | The game opens a local Unix socket to X11 or XWayland, looks for the display cookie and sends the server the window and its pixels. | [Display setup](display.md) · [X11 client](../src/x11.s) |
| You start or resume a flight | Linux supplies random bits for a fresh recording name. A flight resumed from the deck waits for your first accepted move before writing a file. Rolling a seed also uses Linux’s random number generator. | [Controls](../src/ui.inc) · [File operations](../src/log.inc) |
| You make a decision | The recorder saves the operation and a check on the resulting state. A file contains a seed, a rules identifier, counts, operations and hashes. It contains no display credentials, screenshots or keystroke transcript. | [Recording guide](recording.md) |
| You play back a file | The game reads the file you specify and repeats the decisions. A mismatch stops playback. | [Replay code](../src/log.inc) |

The game has no updater, telemetry or online services. It doesn’t need
administrator privileges. The Python scripts are for testing and play no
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

I expect `Xenolab v1.1`, a non-executable stack, no program interpreter,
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
| `make test` | ELF layout and size under 90,000 bytes, rendering bounds, 200 generated worlds, guided flights, rescues, save selection, damaged recordings, five example flights and a short balance run |
| `make balance` | How a strategy that reads the slides fares against fixed treatments on 600 seeds |
| `make sweep` | Which of seven fixed treatment sequences can reach the target across 30,000 worlds, ignoring the cost of supplies |
| [`make test-window`](display.md#test-the-window) | Mouse-only flights, a guided win, grafts and resuming a rescue through real X11 windows |
| `make dist` | Run the standard tests and build the Linux archive with the game, manual, source, tests and example flights |

The automated tests use Python 3.7 or later with the standard library and
the build tools above. Only the window tests need a display and the host’s
`libX11.so.6`. Packaging also requires GNU tar, gzip and `sha256sum`.
To check a copy of the archive against its accompanying checksum, run
the following from the project root.

```sh
make dist
(cd build && sha256sum -c xenolab-v1.1-linux-x86_64.tar.gz.sha256)
```

I keep the archive and checksum out of the source tree on GitHub. The
checksum detects a changed download if you have a trusted copy of the checksum.

## How the lab works

- The [crew tapes](../src/rescue.inc) come with the exact decisions that put
  each crew in trouble. The game plays them through the ordinary simulation
  before you take over. The [instructor](../src/coach.inc) and the
  [mouse controls](../src/pointer.inc) use the same actions you can play
  on the keyboard.
- The [microscope](../src/specimen.s) draws the specimen from the readings you can see.
  The [console](../src/screens.inc) and [downlink](../src/signal.s)
  share the same software framebuffer. The game has no audio.
- The [flight recorder](recording.md) explains the input language, binary
  format, state checks and assembly interfaces.
- **Spoilers** · The [worked flights](flight-tests.md) show two treatments
  that look identical in isolation, and a rescue using an old drop.
  [Inside the culture](world.md) gives the hidden rules and the actual values
  behind the readings.

## Artwork

I use the [flower from my website](https://piestyx.dev/projects/xenolab/)
on the manual and in the window switcher. The [32 × 32 icon](../src/icon.inc)
is part of the executable. The screenshots in the manual come from the
running game.

| Background | Small | 2048 × 2048 |
| --- | --- | --- |
| Transparent | [SVG](assets/xenolab.svg) · [PNG](assets/xenolab.png) | [PNG](large/xenolab.png) |
| Dark | [SVG](assets/xenolab-dark.svg) · [PNG](assets/xenolab-dark.png) | [PNG](large/xenolab-dark.png) · [JPG](large/xenolab-dark.jpg) |
| Light | [SVG](assets/xenolab-light.svg) | [PNG](large/xenolab-light.png) · [JPG](large/xenolab-light.jpg) |
