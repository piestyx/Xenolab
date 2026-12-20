<p align="center">
  <a href="https://piestyx.dev/projects/xenolab/"><img src="docs/large/xenolab.png" width="96" height="96" alt="Xenolab on piestyx.dev"></a>
</p>

<h1 align="center">Xenolab</h1>

<p align="center"><strong>Flight manual &nbsp;·&nbsp; Kestrel 09 &nbsp;·&nbsp; v2.0</strong><br>
A single-player, turn-based science game for Linux x86-64 &nbsp;·&nbsp; <a href="https://piestyx.dev/">piestyx.dev</a></p>

<p align="center"><a href="https://piestyx.itch.io/xenolab"><strong>Download Xenolab for free on itch.io</strong></a></p>

**17 July 1997.** Kestrel Nine has come down on the ice. The air scrubber is dead.
The thing growing in the glass is the only reason you’re still breathing.

The autopilot wants you to cut the red fungus out of its roots.
Someone has written *it lied before* on the console.

![The live habitat on flight 42. Red threads run through a luminous green plant. Cut Fungus is already selected.](docs/habitat.png)

I wanted to make a game where finding out you were wrong could be the best thing
that happened to you. You’ve got three microscope slides, one dose of antidote
and thirty actions. I’d spend the first one checking the autopilot’s work.

[Start playing](#start-playing) · [Your first slide](#your-first-slide) · [Rescue calls](#rescue-calls) · [Daily flight](#daily-flight) · [Field journal](#field-journal) · [Controls](#controls) · [Save and resume](#save-and-resume) · [Inside the game](docs/README.md)

## Start playing

Unzip the Linux download into a folder you can write to. Open a terminal
in that folder and run `./xenolab`.

To build from source, you’ll need GNU Make and GNU binutils (`as` and `ld`).
Run these commands in the Xenolab folder.

```sh
make
./xenolab
```

The flight recorder saves your game in the folder you launch it from.
You’ll need a local X11 or XWayland session. If the window is too big or too small,
try `XENOLAB_SCALE=2 ./xenolab` for 1280 × 720.

**U** switches sound on or off. You can also click the sound indicator
on the flight deck. For a quiet start use `XENOLAB_AUDIO=0 ./xenolab`.
The lab works in silence if there’s no local PulseAudio or PipeWire-Pulse
server.
[Display and sound settings](docs/display.md)

I’d pick **F · First Flight** on the flight deck. The gold strips mark the
controls you need for your first experiment on seed **42**. You’ll make
the prediction yourself. After the first refill, the tank is yours.
Press **I** to leave the lesson at any time and carry on with the same flight.

Nothing in the tank changes while you think. Press **F1** or **?** for the
manual in the lab. **X** returns to the deck.

Already know your way around? **R** picks up the [rescue calls](#rescue-calls).
**N** lets you enter a seed or roll one at random. You can also go straight
to a fresh tank with `./xenolab 42`.

If you’ve already lost a few flights, **J · Field Journal** is where I’d
go next. Pick an ecology and press **Enter** to try it again with notes
from the lab. Your old recordings work too.

## Your first slide

1. Leave **6 · Cut fungus** selected. Press **S**. The lesson protects you
   from an early cut. In free play **Enter** applies it straight away.
2. You’ve got two drops of the same culture. **A** is your control.
   **B** gets the cut. In six ticks, which will have more plant left?
   Use **← →** to pick higher or lower for B, then press **Enter** to commit.
3. Watch the fronds to step six, or press **Space** to jump there.
   Press **↑** to look at toxin. **← →** lets you walk back through the experiment.
4. Press **P** to publish. In the notebook, **D** buys another dose if
   you’ve earned two credits. **Esc** takes you back to the tank.

![Flight 42 at step six. The untreated plant reads 13 and the treated plant reads 24. Both have declined.](docs/slide-42.png)

Listen to a step as it happens. The first note comes from **A** on the left,
then **B** answers on the right. Higher readings give higher notes. At
step six on this slide, the plant plays a rising pair. Switch to toxin
and listen to the same instant again.

The number that interests me here is **13**. If I’d only looked at B, I’d
have watched the plant fall from 38 to 24 and blamed the cut. Left alone,
it did considerably worse. Now look at how far you still are from 60.

Why 38 when the live gauge reads 43? The slide has its own sensor.
Both wells share the same instrument error at each step, so much of
that error cancels when you compare them.
The live tank is still at tick zero. What you do with it is up to you.

**For your second flight, try `./xenolab 18`.** You can also press **F**
on the guided flight’s report. Run the same experiment. I’d love to know
which number you look at first this time.

## Rescue calls

Six more crews have come down on the ice. One has already made the cut.
Another has a seal at **39 out of 40** and six credits to spend.
The last crew can hear two voices on the radio. They’re asking about a third.

![The distress receiver with False Dawn selected. The crew want to know why a HOLD lamp is lit.](docs/rescues.png)

Press **R** on the deck, then **1–6** or click a call. **Enter** takes over.
I’d read the tape before touching anything. The crew’s choices are still
in **T · Trace**, their experiments are in **B · Notebook**, and you
inherit exactly what they had left.

| Call | The question I’d start with |
| --- | --- |
| **1 · False Dawn** | What does a lit lamp tell you that the gauge can’t? |
| **2 · Second Chance** | Is there any fungus left anywhere on the ship? |
| **3 · Borrowed Light** | What else grew under that lamp? |
| **4 · Hairline Fracture** | How much of the seal can you afford to fix? |
| **5 · The Last Slide** | Which prediction is worth spending the last slide on? |
| **6 · Nobody Home** | When did you last have a healthy colony of bacteria? |

**H** reveals a hint before launch. In the lab, press **Z** for the tape,
again for the hint and once more to put it away. **R** on the report
retries from the handover. If you’re still playing, press **R** twice
in the lab to retry. You can launch a call directly with `./xenolab m1`
through `./xenolab m6`.

Each rescue lights one square on the flight deck. I’d go back and look
at the ice once you’ve lit all six.

## Daily flight

Press **D** on the deck. Everyone gets the same crash for the same UTC
date. The date *is* the seed. If you want to compare notes with someone,
give them those eight digits. The game works offline.

![Daily flight for 20 December 2026. The habitat was saved in 14 actions and the cut experiment earned a research star.](docs/daily.png)

Your first job is still to save the habitat. For a **research star**,
publish the experiment named on the card and win in **20 actions or fewer**.
A wrong prediction counts as long as you publish. The little STAR counter
under the microscope tracks the shorter deadline. You still have all 30
actions to get home.

Use **← →** or click a date under the glass to revisit the last seven
days, including today. **D** returns to today and **Enter** launches.
Try as many times as you like. The game remembers your quickest win
and your star separately. You can also start today’s flight straight
from a terminal with `./xenolab daily`.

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

I’ve included a flight that starts just after a rather expensive mistake.
The old drop is in the notebook. Can you get the fungus back and still
save the plant?

```sh
./xenolab --open docs/flights/second-chance.xlog
```

## After a flight

Before you hit Retry, press **Y · Debrief**. I’d start at the gold line.
It might mark the moment you lost a HOLD lamp, the graft that changed
the culture or the last procedure the seal could take.

The table shows what the instruments read immediately before and after
that decision. Press **T** to visit it in the trace, or click another
part of the graph. If you ran any experiments, **B** reopens the slide
with the largest gap on the reading you predicted. **Esc** takes you back.

My favourite question after a near miss is *did I actually need another
tick?* If a lamp was already on, a scan could have checked the same tank
again. **R** lets you try a different ending.

## Field journal

Press **X** for the deck, then **J**. Each finished flight identifies
one of five ecologies. Power failures and broken seals count too.
Choose a page with **1–5**, the arrows or a click.

![The journal for flight 11. Feeding gave the treated plant ten more points than its control. Cutting left it six points behind.](docs/journal.png)

I’d compare **Add nutrient** with **Cut fungus** here. The numbers
are the differences you saw at step six, treated well minus control.
Each row keeps the pair with the largest combined change in plant,
bacteria and toxin. A dash means you haven’t recorded that test yet.
Zero means you did the experiment and saw no difference on that channel.

**Enter** starts a fresh attempt on the seed printed at the bottom.
The field note stays with you and the prompts change as you play.
You can ignore them or press **I** to hide them. All the controls work
from the start.

There’s another frequency in the journal. Press **V · Under the Ice**
after identifying one, three and five ecologies. You don’t have to win a
single flight to hear all three messages.

The six keys under the message are live. Click them or use **1–6** to
tap back on the glass. The numbers show the tune and the keys light up
as it plays. Take as long as you like between notes. I’d pay attention
to who plays first.

## Controls

You can play with the keyboard or just the mouse. Click a treatment to
select it, then **Apply** to use it. Try clicking a point on a graph, a
row in the notebook or a value in the graft table. In the twin wells,
click **UP** or **DN** below the left well to change the reading.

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
| **T** Trace | **← →** event, **0** jump to impact, **↑ ↓** reading, **1–8** treatment, **S** test the selected tick |
| Field journal | **V** opens Under the Ice. Use **← →** to tune and **1–6** to play. **J** returns to the journal |
| **V** Downlink | **← →** tune, **Esc** return |
| **N** New flight | Type a decimal seed. **Backspace** edits, **C** clears, **R** suggests a seed, **Enter** launches |
| Flight report | **Y** opens the debrief. **R** retries the seed or rescue. **B**, **T** and **V** review the flight |
| Flight deck | **C** continue, **F** lesson, **N** new seed, **R** rescues, **L** records, **D** daily flight, **J** journal |
| General | **U** toggles sound or retries the connection. **F1** or **?** opens the guide in the lab, **← →** turns pages, **Esc** goes back, **X** opens the deck, **Q** quits |

## Save and resume

The recorder saves each accepted move in the folder you launched Xenolab
from. **Q** closes the game. Start it again in the same folder and press
**C · Continue** for your latest unfinished flight.

Use **L · Flight Records** to choose for yourself. Click a row or use
**↑ ↓**, then **Enter**. **← →** turns pages. You can still pick an
earlier branch here after you’ve finished its rescue. A resumed flight
creates a new file on your first accepted move. The original stays intact.
Continuing a lesson or practice flight puts you back in free play.

The deck lists up to 64 recent recordings. The journal, daily scores and
rescue lights draw on **all** your local flight files. Keep them together
if you move the game. To open an older recording, a file a friend sent you
or one you’ve renamed, use the filename directly.

```sh
./xenolab --open xeno-0123456789abcdef.xlog
```

With `--open`, an unfinished flight gets a new file as soon as the window
opens. A completed flight opens on its report. Press **Y** for the debrief, **B** to inspect the slides
or **T** to step through your decisions. If the console warns that recording
has failed, you can keep playing but your progress may be lost.

## What runs on your machine

I’ve included the complete [game source](src/) so you can inspect it
and build it yourself. The Linux version uses x86-64 assembly for the
simulation, graphics, controls and sound.

The game makes Linux system calls directly. The [display code](src/x11.s)
reads your X11 authorisation file and connects to your local display over
a Unix socket. The [synthesiser](src/sound.inc) makes the music and
instrument sounds as you play. The [audio client](src/pulse.inc) sends
them to your local desktop sound server through a second Unix socket.
The [flight deck](src/catalog.inc) checks local recordings
in the working directory. The [recorder](src/log.inc) saves your flights there.
You can play offline. There’s no account or telemetry, and the downlink
is part of the story.

You can check a recording or run the release tests without opening a window.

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
