[Xenolab v1.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Two flights and a second chance

**Spoilers for 42 and 18.** If you fancy working these out yourself, run
the cut experiment on both flights before you read on. Everything in the
first table is visible in the lab. I’ve put the hidden values in
[the model notes](world.md).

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

## What the tests cover

`make test` runs the world and rendering probes, plays eight keyboard
sequences with zero, one and seven draws between keys and compares the
resulting files with the scripted flights. The suite also checks refused moves,
damaged files, the first divergent event, all five recordings and a win
that reaches leak 40 on the very last action.

The [window tests](display.md#test-the-window) ran on Linux x86-64 under
XWayland. They covered keyboard input, screenshots, a resumed rescue and
replay of the resulting files. Native Xorg, other window managers,
power-loss recovery and the full seed range remain unverified. The figures
above come from scripted runs. Independent player timings and win rates
are still unknown.
