<p align="center">
  <a href="https://piestyx.dev/projects/xenolab/"><img src="docs/large/xenolab.png" width="96" height="96" alt="Xenolab on piestyx.dev"></a>
</p>

<h1 align="center">Xenolab</h1>

<p align="center"><strong>Flight manual &nbsp;·&nbsp; Kestrel 09 &nbsp;·&nbsp; v1.0</strong><br>
A single-player, turn-based science game for Linux x86-64 by <a href="https://piestyx.dev/">piestyx</a></p>

**17 July 1997.** Kestrel Nine has come down on the ice. The air scrubber is dead.
The thing growing in the glass is the only reason you’re still breathing.

The autopilot wants you to cut the red fungus out of its roots.
Someone has written *it lied before* on the console.

![The live habitat on flight 42. Red threads run through a luminous green plant. Cut Fungus is already selected.](docs/habitat.png)

I wanted to make a game where finding out you were wrong could be the best thing
that happened to you. You’ve got three microscope slides, one dose of antidote
and thirty actions. I’d spend the first one checking the autopilot’s work.

[Start playing](#start-playing) · [Your first slide](#your-first-slide) · [Controls](#controls) · [Save and resume](#save-and-resume) · [Inside the game](docs/README.md)

## Start playing

Open a terminal in the Xenolab folder. If you have the executable, run
`./xenolab`. If you’ve downloaded the source, you’ll need GNU Make and GNU
binutils (`as` and `ld`).

```sh
make
./xenolab
```

Use a writable folder so the flight recorder can save your game. You’ll need
a local X11 or XWayland session. If the window is too big or too small,
try `XENOLAB_SCALE=2 ./xenolab` for 1280 × 720.
[Display settings and troubleshooting](docs/display.md)

The first flight is **42**. Nothing in the tank changes while you think.
Press **F1** or **?** for the manual at any point in the lab.

## Your first slide

1. Leave **6 · Cut fungus** selected. Press **S**. In the live habitat,
   **Enter** would already have made the cut.
2. You’ve got two drops of the same culture. **A** is your control.
   **B** gets the cut. In six ticks, which will have more plant left?
   Use **← →** to pick higher or lower for B, then press **Enter** to commit.
3. Watch the fronds, then press **↑** to look at toxin. **← →** lets you
   walk back through the experiment. **Space** jumps to the end.
4. Press **P** to publish. In the notebook, **D** buys another dose if
   you’ve earned two credits. **Esc** takes you back to the tank.

![Flight 42 at step six. The untreated plant reads 13 and the treated plant reads 24. Both have declined.](docs/slide-42.png)

The number that interests me here is **13**. If I’d only looked at B, I’d
have watched the plant fall from 38 to 24 and blamed the cut. Left alone,
it did considerably worse. Now look at how far you still are from 60.

Why 38 when the live gauge reads 43? The slide has its own sensor.
I gave both wells the same instrument error at each step, so much of
that error cancels when you compare them.
The live tank is still at tick zero. What you do with it is up to you.

**For your second flight, try `./xenolab 18`.** Run the same experiment.
I’d love to know which number you look at first this time.

## Getting home

Read the target at the top right. **Light all three HOLD lamps in a row**
before the lab runs out of power or the seal gives way. A failed check
puts all three out. The white marks on the gauges show the target.
The lamps use the actual state of the tank, even when the gauges are wrong.

| Mission | What has to hold |
| --- | --- |
| Stabilise | Plant at least 60 |
| Detox | Toxin at most 15 |
| Prevent collapse | Plant and bacteria both at least 25 |

The two counters at the top do different jobs. **Actions** are your power
supply. A **tick** is time passing in the tank.

| What you do | Actions spent | Ticks in the tank | Checks HOLD |
| --- | ---: | ---: | :---: |
| Treat the live tank, wait or graft | 1 | 1 | Yes |
| Scan | 1 | 0 | Yes |
| Run a slide or publish a result | 1 | 0 | No |
| Read, replay a slide or spend credits | 0 | 0 | No |

![The black box shows a plant reading of 58 plus or minus 5 and HOLD 1/3.](docs/trace.png)

Here the plant reads **58 ± 5**, yet the first lamp is on. I trust the lamp.
If you’re afraid another tick will undo your work, **scan**. You can confirm
a good state without letting the culture grow. Repeating a scan under the
same conditions gives you the same reading and still costs an action.

### The cracked seal

Leak starts at **12**. At **20** the instruments drift. At **30** the
error gets worse. At **40** you lose containment. A slide adds 3 leak and
a graft adds 8 before repairs. The lab shows the cost before you commit.
If the third lamp comes on just as the seal breaks or power runs out, you win.

### The notebook and the radio

Press **B**, select a slide with the arrows and press **Enter** to reopen it.
You can test each treatment once per flight.
Testing antidote leaves your live dose untouched. Pick a side effect to
predict. For example, if you’re adding toxin you can pin the plant or
bacteria. You can’t take credit for predicting the toxin itself.

Publishing pays **one credit** for the data, **one more** if the two final
readings on your chosen channel differ by at least two, and **one more**
if you also got the direction right. A wrong prediction can still pay for
an antidote. Each slide pays once.

| Key in the notebook | Cost | What you get |
| --- | --- | --- |
| **D** | 2 credits | One more dose |
| **M** | 2, then 4 | Each repair takes one off future leak costs. Existing damage stays |
| **A** | 2, then 4 | Calibrate the instruments for future readings. Old observations stay as recorded |

A correct prediction with a gap of at least two also clears a little static
from the radio. Press **V** to read the downlink. Can you recover all three
transmissions in a single flight?

## The black box

Every tick leaves a drop of the culture behind. If you made the cut before
you thought to run a test, press **T**, go back to the moment before the
cut, select **6** and press **S**. You can still find out what would have
happened if you’d left it alone.

Once per flight, you can bring something back. Press **G** on a slide,
choose a well and a channel, then press **Enter**. The graft takes that
one value from **step six**, even if you’re looking at an earlier step.
Everything else stays in the present and the tank advances one tick.

I’ve left you a flight where I’ve already made a rather expensive mistake.
The old drop is in the notebook. Can you get the fungus back and still
save the plant?

```sh
./xenolab --open docs/flights/second-chance.xlog
```

## Controls

You can play the whole game on the keyboard. You can also click the lab
list and the buttons along the bottom of the console.

| In the lab | Effect before the tank responds | Leak before repairs |
| --- | --- | ---: |
| **0** | Wait one tick | 0 |
| **1** / **2** | Set UV to 100 or 0. It stays there until you change it | 0 |
| **3** | Add 20 nutrient | 1 |
| **4** | Add 20 toxin | 2 |
| **5** | Neutralise 20 toxin using one dose | 1 |
| **6** / **7** | Remove all fungus or clear bacteria | 1 |
| **8** | Sterilise, stripping up to 50 fungus | 3 |
| **9** / **C** | Scan plant, bacteria and fungus or scan nutrient and toxin | 0 |

| Where | Keys |
| --- | --- |
| Live habitat | Arrows or a key above select. **Enter** applies, **Space** waits immediately, **S** prepares a slide |
| Prediction | **1–8** treatment, **↑ ↓** reading, **← →** direction, **Enter** run |
| Twin wells | **↑ ↓** reading, **← →** step, **Space** end, **R** replay, **P** publish, **G** graft |
| Graft | **← →** well, **↑ ↓** channel, **Enter** transfer, **Esc** cancel |
| **B** Notebook | Arrows choose a slide, **Enter** reopens it. **P** publishes. **D**, **M** and **A** buy immediately |
| **T** Trace | **← →** event, **↑ ↓** reading, **1–8** treatment, **S** test the selected tick |
| **V** Downlink | **← →** tune, **Esc** return |
| **N** New flight | Type a decimal seed. **Backspace** edits, **C** clears, **R** suggests a seed, **Enter** launches |
| Flight report | **R** retries immediately. During live play **R** asks you to confirm the seed |
| General | **F1** or **?** opens the guide, **← →** turns pages, **Esc** goes back, **Q** quits |

## Save and resume

The recorder prints a filename like `xeno-0123456789abcdef.xlog` in your
terminal and saves each accepted move as you play. **Q** closes the game.
To resume, use the name it printed.

```sh
./xenolab --open xeno-0123456789abcdef.xlog
```

I keep the original intact. An unfinished flight continues in a new file.
A completed flight opens on its report. Press **B** to inspect the slides
or **T** to step through your decisions. If the console warns that recording
has failed, you can keep playing but your progress may be lost.

## What runs on your machine

I’ve put the complete [game source](src/) here so you can inspect it and
build it yourself. The executable is hand-written x86-64 assembly, right
down to the lettering on the controls. It uses Linux system calls and talks
to your local display over a Unix socket. The [display code](src/x11.s)
reads your X11 authorisation file to open the window. The
[recorder](src/log.inc) writes the flight files. There’s no account,
telemetry, internet connection or external game data to download.
The downlink is part of the story.

You can check a recording without opening a window, or run the same tests
I use for the release.

```sh
./xenolab --replay docs/flights/42.xlog
make test
make balance
```

I’ve put the [build and inspection notes](docs/README.md),
[flight recorder format](docs/recording.md) and
[display guide](docs/display.md) in the manual appendix.
The [worked flights](docs/flight-tests.md) and [ecosystem rules](docs/world.md)
give away the answers to a few experiments.
