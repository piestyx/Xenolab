[Xenolab v2.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Two flights and six rescues

**Spoilers for 42, 18 and the Second Chance rescue.** If you fancy working these out yourself, run
the cut experiment on both flights before you read on. Everything in the
first table is visible in the lab. I’ve put the hidden values in
[the model notes](world.md). You can also [skip straight to the rescues](#rescue-flights).

## The plant reads 24. Do you cut?

To follow along, leave **Cut fungus** selected and press **S**. Pin
a direction for the plant, press **Enter** and let the slide run to step
six. From plant, press **↑** to check toxin or **↓** to check bacteria.

| Seed | Live plant / fungus / toxin | Plant A → B | Toxin A → B | Bacteria A → B |
| --- | --- | --- | --- | --- |
| 42 | 43 / 56 / 50 | 13 → 24 | 85 → 46 | 15 → 24 |
| 18 | 47 / 67 / 54 | 49 → 24 | 61 → 61 | 13 → 13 |

On **42**, the cut buys me time. Toxin drops by 39 compared with the
control. Both plants are in trouble, but the one on the right has a chance.

![Flight 42. The untreated plant has almost collapsed. Removing the fungus leaves 11 more plant points.](slide-42.png)

On **18**, I get exactly the same reading on the right. Now the plant
on the left is doing nicely. I’d be giving up 25 plant points for no
measurable improvement in toxin.

![Flight 18. The control remains upright at 49. The treated plant has wilted to 24.](twin-well.png)

That’s why I’d look at both wells. You can be right about
what happens after a cut and still be wrong about whether to make it.

## Two routes home

I’d publish the assay and spend two credits on a second dose. On 42,
cut the fungus, use both doses, turn up the UV and wait. On 18,
leave the fungus and lamp alone, use both doses and wait.

```sh
./xenolab --run 42 's6+0 p1 d 6551 000000000'
./xenolab --run 18 's6-0 p1 d 55 0000000'
```

These routes take **15** and **11** actions. A [separate test](../tests/game.py)
uses the same upward prediction, publication, refill, two doses and high UV
on both flights. Only the decision to cut before dosing changes. With the
cut, 42 survives. Without it, 18 survives. The other two flights exhaust their power.

## A second chance

```sh
./xenolab --open docs/flights/second-chance.xlog
```

You’re taking over flight 18 after a cut and a test on an earlier drop.
The result is published and a spare dose is on board. Open the notebook with
**B**, press **Enter** to reopen the slide and **G** to prepare a graft.
Press **↓** twice to select fungus. Check that **A** is highlighted.

![The graft preview. Live fungus is zero, the control reads 67 and the leak will rise from 16 to 24.](graft.png)

Press **Enter**. That brings the fungus back, but it also pushes the
instruments into drift. I’d use two doses, switch on high UV and wait
six ticks. You can repeat that entire flight from the crash in one command.

```sh
./xenolab --run 18 '6 @0s6+0 p1 d g1a2 551 000000'
```

Press **Y** on the report, or open the finished example with
`./xenolab --open docs/flights/graft.xlog` and press **Y**.

![Second Chance debrief with the graft at event five. The fungus gauge rose from 0 to 76.](debrief.png)

The gold line marks the graft at event five. The fungus reading jumps
from 0 to 76. The plant reading drops a point. I’d press **T** and move
right through the next few events before deciding whether the graft helped.
Press **Esc** and **B** to revisit the evidence on the original slide.

### Example recordings

Open any of these with `./xenolab --open docs/flights/42.xlog`, swapping
the filename as needed. Use `--replay` instead for a text report.

| File | What to look for |
| --- | --- |
| [42.xlog](flights/42.xlog) | The first HOLD lamp lights when the plant reads 58 |
| [18.xlog](flights/18.xlog) | The untreated plant in the notebook |
| [second-chance.xlog](flights/second-chance.xlog) | The unfinished rescue above |
| [graft.xlog](flights/graft.xlog) | The same flight after the rescue |
| [breach.xlog](flights/breach.xlog) | Ten rounds of sterilisation and a broken seal |

## Rescue flights

Each call puts you partway through a flight. I’d start with
`./xenolab m1` and check what the crew left in the notebook and the trace.
The numbers `m1` to `m6` select the calls. Entering the seed alone takes
you back to the crash.

<details>
<summary>Show the six solutions and the keys to replay them</summary>

| Call | What I’d look for | One way home |
| --- | --- | --- |
| **m1 · False Dawn** | Toxin reads 16 ± 5. Wait once and it drops to 11, yet the first lamp goes out. | Trust the lamp. Scan twice before the tank changes. |
| **m2 · Second Chance** | The live fungus reads zero. Well A still reads 67. | [Graft from A](#a-second-chance), dose twice, raise UV and wait six ticks. |
| **m3 · Borrowed Light** | Slide 1 shows the plant ahead by 9 under bright UV. Toxin is up by 9 too. | Switch off the lamp, give both doses straight away, then wait twice. Even one wait before dosing spoils this route. |
| **m4 · Hairline Fracture** | Leak is 39. Cutting now breaks the seal. | Spend six credits on one repair and two doses. Raise UV, cut, dose twice, wait eight ticks and scan twice. |
| **m5 · The Last Slide** | Test a feed. The plant reads 49 in A and 55 in B. Bacteria read 2 in both. | Predict more plant in B. Publish for three credits, buy a dose, dose twice, feed twice and wait four ticks. |
| **m6 · Nobody Home** | At tick zero, before the purge, a dose on a slide leaves 7 bacteria in A and 12 in B. | Test that old drop. Pin bacteria higher in B for the third transmission. Publish, buy a dose, raise UV, dose twice, graft bacteria from B and wait eight ticks. |

On the last call you can get the prediction wrong and still save both
colonies. Leave out the graft on this route, though, and the power runs
out with just two lamps lit.

### Replay a rescue

Run any of these from the game folder. `--drive` presses the keys for you
without opening a window. Keep the spaces inside the quotes. Each is a
wait. `_` presses Enter, `~` presses Esc, `j` moves down and `l` moves right.
In the last line, `t0` opens the trace and jumps to tick zero.

```sh
./xenolab --drive m1 'c__' 1 dawn.xlog
./xenolab --drive m2 'b_gjj_5__1_      ' 1 chance.xlog
./xenolab --drive m3 '2_5__  ' 1 light.xlog
./xenolab --drive m4 'bmdd~1_6_5__        9__' 1 fracture.xlog
./xenolab --drive m5 '3s_pd~5__3__    ' 1 slide.xlog
./xenolab --drive m6 't05sj_pd~1_5__b_gl_        ' 1 home.xlog
```

Use a fresh filename each time. For the last flight, try
`./xenolab --open home.xlog` and press **V** for the downlink, or
`./xenolab --replay home.xlog` for the event log.

</details>

## What changed after testing

With two doses in the starting kit, it was often quicker to ignore the
microscope. You now start with one dose, and even a wrong prediction is
worth publishing. If you notice something useful, you can still afford to act on it.

Dosing, switching on high UV and feeding twice worked too often in early
tests. The light reaction is now stronger below 40 toxin. In some cultures
the lamp helps clear what’s left. In others it releases more. That’s why
I’d spend a slide on the lamp.

A really bad first move used to destroy the evidence you needed to
understand it. Archived drops let you test the decision afterwards.
The graft lets you bring one thing back. You still have to live with
everything else that’s happened since.

## Does looking at the slides help?

`make balance` runs [a scripted comparison](../tests/game.py) through the game
executable on seeds **0–599**. First it tries each of the eleven live actions
on its own. A second antidote is refused once the first dose is gone.
The script repeats each of the other actions until the flight ends.

The remaining strategies all start with the same budget. Each tests a cut,
bright UV and nutrient, publishes all three results, buys two doses and then
chooses a treatment sequence. It waits out the remaining turns.

| Strategy | Wins out of 600 |
| --- | ---: |
| Any one live action repeated | 0 |
| Three doses | 290 |
| Three doses, high UV, feed twice | 332 |
| Cut, three doses, high UV | 383 |
| Choose from the three measured differences | 600 |

The last strategy uses just the step-six differences. The script tries
these rules in order and takes the first match.

| What the slide shows | Treatment | Flights |
| --- | --- | ---: |
| Cutting adds at least 2 plant | Cut, give three doses, raise UV | 120 |
| Feeding adds at least 2 plant | Give three doses, raise UV, feed twice | 120 |
| Bright UV lowers toxin | Raise UV first, then give three doses | 151 |
| None of the above | Give three doses | 209 |

The runs took 10–20 actions, with a median of 13. This tells me those
measurements are enough to solve these 600 flights. It tells me
very little about how often a new player will spot the pattern.

## Is a research star always within reach?

I used a full year of dates for the [daily comparison](../tests/daily.py),
21 December 2025 to 20 December 2026 inclusive. All nine combinations
of target and featured treatment occur. Each strategy chooses live
treatments using only the readings and credit values on the slides.

| Strategy | Saved habitats | Stars |
| --- | ---: | ---: |
| Test and publish just the featured treatment | 81 | 76 |
| Test the cut, lamp and feed, then publish all three | 365 | 364 |
| Test all three, publish the featured result first and stop once four credits are available | 365 | 365 |

On seed **20260824**, publishing every slide took 21 actions. Leaving
one result in the notebook got the same habitat home on action 20.
The extra publication cost power even though the tank stood still.
This gives a working route on every date in the sample. I haven’t
checked every possible date for a winning route.

## What the tests cover

`make test` runs the world and rendering probes, plays eight keyboard
sequences with zero, one and seven draws between keys and compares the
resulting files with the scripted flights. The suite also checks refused moves,
damaged files, the first divergent event, all five recordings and a win
that reaches leak 40 on the very last action.

The [rescue tests](../tests/rescues.py) play all six calls at the same
three drawing rates. Apart from the rescue marker, each recording must
match a flight played from the crash. The tests also try each live action
on its own on every call. Only False Dawn can be won that way.

The [debrief checks](../tests/debrief.py) read the rendered numbers
for thirteen different endings and compare them with the recorder.
The [journal checks](../tests/journal.py) cover conflicting evidence,
duplicates, older files, losses and all three shortwave messages. The
calendar comparison covers the 146,097 days in a Gregorian cycle.
The [daily score tests](../tests/calendar_flights.py) check the current
week, the 20-action cutoff and what survives a restart.

The [mixer tests](../tests/audio.py) compare the pitches in each ear with
the readings on seeds 42 and 18. They also check fast scrubbing, changes
of audio buffer size and rapid taps on the glass. The shortwave receiver
accepts the same answers with sound off.

The [window tests](display.md#test-the-window) ran on Linux x86-64 under
XWayland. They covered keyboard input, screenshots, a resumed rescue and
replay of the resulting files. I captured stereo output through a private
PipeWire-Pulse server with a virtual output. I haven’t tested standalone
PulseAudio or physical speakers. Native Xorg, other window managers,
power-loss recovery and the full seed range remain unverified. The figures
above come from scripted runs. Independent player timings and win rates
are still unknown.
