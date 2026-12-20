[Xenolab v1.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Two flights and a second chance

**Spoilers for 42 and 18.** If you fancy working these out yourself, run
the cut experiment on both flights before you read on. Everything in the
first table is visible in the lab. I’ve put the hidden values in
[the model notes](world.md).

## The plant reads 24. Do you cut?

On each flight I left **Cut fungus** selected and pressed **S**. I pinned
a direction for the plant, pressed **Enter** and let the slide run to step
six. I used **↑** to check toxin and **↓** from plant to check bacteria.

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

That pair is why I kept the two wells side by side. You can be right about
what happens after a cut and still be wrong about whether to make it.

## My routes home

I published the assay and spent two credits on a second dose. On 42 I
cut the fungus, used both doses, turned up the UV and waited. On 18
I left the fungus and lamp alone, used both doses and waited.

```sh
./xenolab --run 42 's6+0 p1 d 6551 000000000'
./xenolab --run 18 's6-0 p1 d 55 0000000'
```

These took **15** and **11** actions. To isolate the decision about the
fungus, I also tried both flights with the same upward prediction,
publication, refill, two doses and high UV. I changed only whether I cut
before dosing. With the cut I saved 42. Without it I saved 18. The other
two runs exhausted their actions.

## The one I got wrong

```sh
./xenolab --open docs/flights/second-chance.xlog
```

I cut the fungus on 18, then tested a drop from before the cut. I’ve
already published the result and bought a dose. Open the notebook with
**B**, press **Enter** to reopen the slide and **G** to prepare a graft.
Press **↓** twice to select fungus. Check that **A** is highlighted.

![The graft preview. Live fungus is zero, the control reads 67 and the leak will rise from 16 to 24.](graft.png)

Press **Enter**. That brings the fungus back, but it also pushes the
instruments into drift. I used two doses, switched on high UV and waited
six ticks. You can repeat that entire flight from the crash in one command.

```sh
./xenolab --run 18 '6 @0s6+0 p1 d g1a2 551 000000'
```

### My recordings

Open any of these with `./xenolab --open docs/flights/42.xlog`, swapping
the filename as needed. Use `--replay` instead for a text report.

| File | What to look for |
| --- | --- |
| [42.xlog](flights/42.xlog) | The first HOLD lamp lights when the plant reads 58 |
| [18.xlog](flights/18.xlog) | The untreated plant in the notebook |
| [second-chance.xlog](flights/second-chance.xlog) | The unfinished rescue above |
| [graft.xlog](flights/graft.xlog) | The same flight after the rescue |
| [breach.xlog](flights/breach.xlog) | Ten rounds of sterilisation and a broken seal |

## What I changed after testing

When I put two doses in the starting kit, it was often quicker to ignore
the microscope. I cut that to one and made even a wrong prediction worth
publishing. If you notice something useful, you can still afford to act on it.

I also found that dosing, switching on high UV and feeding twice worked
too often. I made the light reaction stronger below 40 toxin. In some
cultures the lamp helps clear what’s left. In others it releases more.
That gave me a reason to spend a slide on the lamp.

A really bad first move used to destroy the evidence you needed to
understand it. That bothered me more than losing. I added the archived
drops, then the graft. The price of getting one thing back is that you
have to live with everything else that’s happened since.

## Does looking at the slides help?

`make balance` runs [my comparison](../tests/game.py) through the game
executable on seeds **0–599**. First I try each of the eleven live actions
on its own. A second antidote is refused once the first dose is gone.
I keep repeating each of the others until the flight ends.

For the remaining runs I give every strategy the same budget. Test a cut,
bright UV and nutrient, publish all three, buy two doses and then choose
a treatment sequence. Wait out the remaining turns.

| Strategy | Wins out of 600 |
| --- | ---: |
| Any one live action repeated | 0 |
| Three doses | 290 |
| Three doses, high UV, feed twice | 332 |
| Cut, three doses, high UV | 383 |
| Choose from the three measured differences | 600 |

The last strategy uses just the step-six differences. I try these rules
in order and take the first match.

| What the slide shows | What I do | Flights |
| --- | --- | ---: |
| Cutting adds at least 2 plant | Cut, give three doses, raise UV | 120 |
| Feeding adds at least 2 plant | Give three doses, raise UV, feed twice | 120 |
| Bright UV lowers toxin | Raise UV first, then give three doses | 151 |
| None of the above | Give three doses | 209 |

The runs took 10–20 actions, with a median of 13. This tells me those
measurements are enough to solve the 600 flights I tried. It tells me
very little about how often a new player will spot the pattern.

## What I’ve checked

`make test` runs the world and rendering probes, plays eight keyboard
sequences with zero, one and seven draws between keys and compares the
resulting files with the scripted flights. I also test refused moves,
damaged files, the first divergent event, all five recordings and a win
that reaches leak 40 on the very last action.

I tested the window on Linux x86-64 under XWayland, including keyboard
input, screenshots, a resumed rescue and replay of the resulting files.
I haven’t tested native Xorg, every window manager, power-loss recovery
or the entire seed range. The results above are scripted runs. I don’t
yet have independent player timings or win rates.
