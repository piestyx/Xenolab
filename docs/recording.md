[Xenolab v2.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# The flight recorder

I wanted to be able to send someone a flight and ask what they’d have done
at tick seven. A seed gives you the same crash. A recording gives you the
decisions, readings and experiments that followed it.

## Pick up a flight

```sh
./xenolab --open docs/flights/second-chance.xlog
```

Xenolab checks the recording before opening the window. If the flight is still
in progress, it copies the verified history to a new `xeno-*.xlog` in
your current directory and prints the name to standard error. You can
open the original again to try a different rescue.

A finished flight opens on its report. Review it with **Y**, **B** and **T** or
press **R** to retry the seed or the rescue handover. Reviewing a completed flight creates
no new file until you start another flight.

### Finding a recording on the deck

Each time you visit the deck, Xenolab looks in the working directory for
regular files named `xeno-` followed by 16 lower-case hexadecimal digits
and `.xlog`. The [file list](../src/catalog.inc) skips symbolic links and
checks headers and lengths before replay. The 64 newest candidates by
modification time are eligible for Flight Records. Older files still go
through replay for the journal. The first eight digits of the filename appear
beside each row. A file that fails verification stays on disk and off the
list. Use `--replay` to check it yourself.

**C · Continue** offers the latest unfinished flight. If all its decisions
match the start of a newer finished flight with the same seed and rescue
marker, Continue skips that earlier copy. You can still open it from
**L · Flight Records**. I use that to try a different treatment at a
turning point. Looking at the trace costs nothing. The first accepted
move creates a new recording with the verified history and your new move.

The six lights come from successful rescues, including older recordings
outside the list. There’s no separate progress file. Keep the recordings
if you move your game to a new folder.

### What the journal keeps

The [journal](../src/journal.inc) reads completed flights, including
v1.0, v1.1 and v1.2 recordings. The lab identifies an ecology on the final
report, so an unfinished file never gives its ecology away. A rescue
includes the experiments the crew ran before the handover.

For each treatment in each ecology, take the step-six readings in B
and subtract those in A. Add the absolute gaps in plant, bacteria and
toxin. The journal keeps the three signed gaps from the slide with
the highest total, along with its seed. Ties favour the lower seed,
then the larger signed gaps in display order. A row describes one
experiment. I’d be wary of assuming every tank will behave that way.

Practice uses the seed of the win that spent the fewest actions, including
any actions the crew spent. With no wins yet, it uses the flight with the
most slides. Ties favour the lower seed. You always start at impact.
Copying a file twice can’t unlock another ecology or inflate a score.

### Daily records

The [calendar](../src/calendar.inc) uses UTC and encodes the date as
`YYYYMMDD`. It refreshes on a visit to the deck. The featured treatment
is high UV, nutrient or cut fungus at index `(seed // 3) % 3`, counting
from zero. For the seven dates on the calendar, a win in any recording
on that seed counts towards your best action total. A win in 20 actions
or fewer with the featured experiment published earns the star.

The flight stays playable by seed after it leaves the calendar. A daily
flight, practice attempt and ordinary expedition all use the same rules
and file format. The calendar checks the seed. The simulation never
consults the date.

## Run an experiment without a window

Try this short experiment in the project folder. Pick a new filename
if `example.xlog` already exists.

```sh
./xenolab --run 42 's6+0 p1 d' example.xlog
./xenolab --replay example.xlog
./xenolab --open example.xlog
```

The script tests a cut, predicts more plant in the treated well, publishes
the result and buys a dose. That’s three events, two actions and
**zero ticks** in the live tank. Leave the filename off `--run` to print
the results without creating a recording.

### The script alphabet

Spaces between operations are optional. Use lower case. A rejected
operation stops the script with exit status 2 and leaves any recorded
prefix intact. That includes a spare wait after you’ve already won.

| Script | What happens |
| --- | --- |
| `0`–`8` | Apply the corresponding [lab action](../README.md#controls) once |
| `9`, `c` | Biological or chemical scan |
| `s6+0` | Test treatment 6 on a current drop. Pin plant higher in B than in A |
| `@0s6-0` | Test a drop from tick 0. Pin plant lower. The chosen tick must be earlier than the current tick |
| `p1` | Publish slide 1. Slides are numbered 1–3 in the order you made them |
| `g1a2` | Graft fungus from step six of slide 1, well A |
| `d`, `m`, `k` | Buy a dose, mend the seal or calibrate. Calibration uses **A** in the graphical notebook |

For a test, choose treatment **1–8**, a direction (`+` or `-`) and a
prediction target (**0** plant, **1** bacteria, **2** toxin). You can’t pin
bacteria for treatment 7 or toxin for treatments 4 and 5.

For a graft, choose a slide, a well (`a` or `b`) and a channel.
Grafts use the full order on the display, **0** plant, **1** bacteria,
**2** fungus, **3** nutrient, **4** toxin. Watch that last digit.
In a prediction, 2 means toxin. In a graft, 2 means fungus.

### Reading the output

The first line names the columns. Event zero is the moment of impact.
Each row shows the tick, actions **used**, hold, leak, outcome, supplies,
instrument readings and error bounds after every accepted operation.
The console shows actions **remaining**, so subtract `used` from 30.

| Outcome | Meaning |
| ---: | --- |
| 0 | Flight in progress |
| 1 | Habitat saved |
| 2 | Out of actions |
| 3 | Containment breached |

The slide fields start at zero. After a test they describe the most
recent slide, including step-six readings, the pinned difference
(`last_delta` is B minus A) and its publication value (`award`).
Publishing an older result changes your credits without replacing those
columns. State hashes appear in hexadecimal.

## Checking a recording

`--replay` reconstructs the starting state from the seed, checks the initial
hash, then checks each event number, operation and resulting hash.
It stops on the first difference. A bad rules identifier, inconsistent
length or extra bytes also fail verification. These hashes catch a replay
going out of step. They don’t authenticate a file or its author.

The recorder creates files exclusively with owner-only permissions.
It appends each record before updating the count in the header. An
interrupted write can leave a file that fails verification. The recorder
doesn’t repair partial files. If a write fails during graphical play,
the console warns you and lets you continue. Scripted recording reports
the failure and stops.

### Binary layout

The [recorder](../src/log.inc) uses little-endian integers. The 32-byte
header starts with an eight-byte ASCII identifier, followed by three
unsigned 64-bit values for seed, initial hash and record count.
Each 16-byte record holds a 32-bit operation, a 32-bit one-based event
number and the resulting 64-bit hash.

| Identifier | What it means |
| --- | --- |
| `XLAB01R2` | Expeditions, First Flight, daily and practice flights, including older v1.0 and v1.1 expeditions. Prompts stay out of the file. |
| `XLAB01M1` to `XLAB01M6` | A rescue, starting at the crash. The seed and first operations must match the [crew’s flight](../src/rescue.inc). The usual state checks cover every event, including the crew’s. |

That distinction matters on flight 18. The bundled `second-chance.xlog`
and rescue **m2** reach the same tank. Retrying the former starts at
impact. Retrying **m2** puts you back after the cut.

| Operation | Stored value |
| --- | --- |
| Lab | 0–10 in menu order |
| Slide | 8 + 8 × treatment + 2 × target + higher bit. Add 256 × (tick + 1) for an archived drop |
| Publish | 80 + zero-based slide index |
| Graft | 83 + 10 × zero-based slide index + 5 × well + channel. A is zero |
| Calibrate, mend, buy dose | 113, 114, 115 |

The recorder stores the operation after input handling. Clicking a button and using its
shortcut can produce identical recordings. Browsing, animation and rejected
requests leave no events.

In [engine.inc](../src/engine.inc), `snapshot` runs 64-bit FNV-1a over
the bytes from `game` up to `game_end`, including the previous hash
(initially zero). The engine clears this region at the start of a flight. It contains
no addresses. It includes the recipe, culture and hidden state, measurements,
progress, budgets, last operation, repairs, pins, slide readings, graft
material and publication flags. The engine rebuilds the archive and trace from
successive states. Sound, drawing buffers, clocks, filenames and file descriptors
stay outside that region.

## Following the assembly

The [Makefile](../Makefile) assembles five units with GNU `as --64 -march=generic64`
in Intel syntax. The linker drops local symbols from the executable with
`-x`. The object files in `build/` keep their labels. The [linker script](../src/layout.ld)
fits the ELF headers and the start of the code into one page. The constant
tables are read-only. Data and stack are writable and non-executable.
[main.s](../src/main.s) includes the engine, recorder, drawing primitives,
controls, screens, radio text, [mixer](../src/sound.inc) and entry point. The remaining units handle
the [world](../src/world.s), [specimen](../src/specimen.s),
[radio graphics](../src/signal.s) and [window](../src/x11.s).

- Integer arguments use RDI, RSI, RDX, RCX, R8 and R9. Results use RAX.
  Preserve RBX, RBP and R12–R15 and keep the direction flag clear.
  Private helpers need only eight-byte stack alignment. Linux system calls
  use R10 for the fourth argument and clobber RCX and R11.
- `new_game(seed)` starts a flight. `apply(op)` returns zero on success.
  The [world routines](world.md#assembly-interface) use caller-owned buffers.
- `x11_run(envp)` calls `ui_ready()` after setup. `ui_key(key, x, y)`
  returns one to quit. `ui_draw()` fills the 640 × 360 framebuffer.
- The [audio client](../src/pulse.inc) calls `mix_reset()` on stream creation.
  `mix_frames(buffer, frames)` writes four bytes per stereo frame, left first.
  Requests are limited to 4,096 frames. No audio state goes into a flight log.
- `specimen(x, y, radius, observation, frame, appearance)` sees the
  measured channels. `signal_art(stage, frame)` draws the downlink.

### Reproducing a screen

You can exercise the graphical controls with two headless commands. Both take
a string of keys. Use `_` for Enter, `~` for Esc and `!` for an extra draw.
In the lab and experiment views, `h j k l` stand for left, down, up and right.
Quote the string so your shell preserves spaces and punctuation.

```sh
mkdir -p build
./xenolab --frame 42 's_ ' 1 > build/slide.bgrx
./xenolab --drive 42 's_ pd' 7 build/keys.xlog
./xenolab --replay build/keys.xlog
```

`--frame SEED KEYS FRAMES` writes a single raw 640 × 360 BGRX image to
standard output after the final draws. It draws at least once.
`--drive SEED KEYS GAP FILE` records one flight with the requested number
of draws after each key. It refuses a restart. Both draw counts accept
0–10,000. The two example recordings above should be byte-for-byte identical.
Both commands accept `daily` or `m1` through `m6` in place of the seed. For example,
`./xenolab --frame m4 'z' 12 > build/tape.bgrx` shows the fourth crew’s tape.
`--run` always takes a numeric seed and starts at impact.
