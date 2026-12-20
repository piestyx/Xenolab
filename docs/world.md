[Xenolab v1.0 · Flight manual](../README.md) / [Inside Xenolab](README.md)

# Inside the culture

**Spoilers.** I’ve included the values the instruments hide, the rules
behind all five ecosystems and the results of the longer tests. For the
same puzzle with just the information available to you in the lab, try
[the field notes for flights 42 and 18](flight-tests.md).

## What the microscope misses

There are six gauges and seven things changing in the tank. The missing
one is an enzyme. The fungus helps produce it, light affects it and the
plant depends on it. The enzyme responds slowly. After a cut,
the plant can keep going on what’s left for a while.

Some strains of fungus also secrete toxin. Take one of those out and
you’ve removed a source of both food and poison. Here’s what the two
opening experiments look like before instrument error enters the picture.

| Seed | Initial plant | Initial fungus | Initial toxin | Plant A at +6 | Plant B after cut at +6 | Toxin A / B at +6 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: |
| 42 | 40.4 | 58.8 | 54.6 | 10.9 | 22.2 | 83.8 / 44.8 |
| 18 | 43.2 | 63.3 | 53.8 | 47.4 | 22.2 | 60.7 / 60.7 |

Both treated plants end up at 22.2 by coincidence. The fall in toxin
on 42 gives you time to treat the plant. On 18 you’ve taken its support
away and gained nothing in return.

### What happens on the slide

Each well starts with a copy of the entire culture, enzyme included.
A waits for six ticks. B gets one treatment and waits five ticks. The live
tank and both wells use the same [update routine](../src/world.s).

The instruments round each channel, add an offset and keep the result
between 0 and 100. The offset depends on the seed, tick and channel.
The wells use their own time scale and share the same offset at the same
step. A difference between them can survive some fairly awful drift.
Rounding and the limits at either end of the scale can still hide a
small change. The lamp setting is exact.

The microscope draws the specimen from those measurements. You can watch a frond curl
or a thread grow, but waiting for a different frame won’t let you read
the hidden enzyme or roll a better scan.

## Five kinds of trouble

| Ecosystem | What I’d test | Why |
| --- | --- | --- |
| UV sensitive | Turn the lamp up on a slide | Light has a strong effect on enzyme production |
| Nutrient limited | Add nutrient | Growth consumes the supply. Uptake stops increasing above 50 |
| Toxin driven | Cut fungus and compare toxin | The fungus produces toxin as well as supporting the plant |
| Fragile symbiosis | Compare a cut with a change of light | The plant depends heavily on the fungal contribution |
| Detox | Watch the bacteria after dosing | They clear toxin quickly, but toxin damages them and more keeps arriving |

The seed modulo five selects the row above, starting at zero. The seed
modulo three selects stabilisation, detox or collapse prevention. A private
SplitMix64 sequence determines starting conditions and strengths within
each family. Once the recipe is ready, the update routine needs no
information about the family, mission, seed or tick.

## What happens in a tick

Your intervention takes effect first. A dose can bind up to 20 toxin. Any
capacity left over can catch arrivals during that tick. Cutting all the
fungus removes it permanently from an isolated sample. Clearing the
bacteria leaves a dormant reserve. Scans, tests and publications never
advance the live tank.

The order matters. Each change can affect the next calculation.

1. **Enzyme** moves halfway towards the equilibrium set by light and fungus.
2. **Toxin** gains the background influx and any fungal secretion. Bacteria
   remove some. Decay and the light reaction also apply.
3. **Nutrient** decays, with consumption or recycling where the recipe allows.
4. **Plant** growth depends on enzyme, toxin and in some worlds nutrient.
   Maintenance costs rise with size. Self-shading starts above 45 plant
   and extra damage starts above 67 toxin.
5. **Fungus** grows towards a carrying capacity of 80 if any survives.
6. **Bacteria** recover from their reserve while taking toxin damage.

There’s a reason I check the UV slide before dosing. Bright light starts
at 80. With a strong enough light-to-toxin effect (absolute coefficient
at least 0.40), dropping below 40 toxin exposes another reaction. A
positive coefficient releases an extra 8.5 in bright light. A negative
coefficient releases 8.5 in dim conditions and clears an extra 4.5 in
bright light. The order of the lamp switch and the dose can decide the flight.

## Assembly interface

The two routines in [world.s](../src/world.s) take separate, caller-owned
buffers and return the results in memory. They preserve RBX, RBP and
R12–R15 and use no mutable global storage.

| Routine | RDI | RSI | RDX |
| --- | --- | --- | --- |
| `world_gen` | Unsigned 64-bit seed | Output recipe, 128 bytes | Output habitat, 64 bytes |
| `world_tick` | Read-only recipe | Mutable habitat | Action in EDX, 0–8 in lab order |

The habitat has seven little-endian 32-bit integers in tenths, each in
the range 0–1000. In order these are plant (P), bacteria (B), fungus (F),
nutrient (N), toxin (T), UV and enzyme (E). Unused bytes are zero.
The simulation uses integer arithmetic with division towards zero.

| Recipe byte offset | Field |
| ---: | --- |
| 0, 4 | Family and mission, both 32-bit |
| 8–36 | Eight 32-bit strengths in hundredths, F→E, UV→E, E→P, T→P, T→B, B→T, N→P, F→T |
| 40 | Toxin influx per tick in tenths |
| 44 | Signed UV→T coefficient in hundredths |
| 48, 52 | P→N and B→N strengths in hundredths |
| 56 | Rejected candidates before acceptance |
| 64 | Original 64-bit seed |

A zero coefficient means no connection. T→P, T→B, B→T and P→N are
inhibitory. The other fixed-sign connections are positive. Each recipe
has six to eight connections. The enzyme has two inputs, the plant up
to three, UV none and the other channels at most two each. Absolute
incoming strengths sum to at most 2.00 per channel.

## How a world qualifies for play

The generator runs trial ticks on copies before accepting a recipe. It requires
at least five units of movement in plant, bacteria or toxin after 30 passive
ticks. Over 80 ticks the plant must never spend more than 30 consecutive
ticks at 95 or above. After three passive ticks, a toxin pulse and three
more waits, bacteria must have fallen by at least three from the pre-pulse
level. The generator also compares responses to a cut, light and feeding. A separate
bright-lamp check catches worlds where light alone clears the toxin too
easily. After 32 rejected candidates the generator uses a fixed draw sequence tested
across all 15 combinations of ecosystem and mission.

`make test` uses an [assembly adapter](../tests/world.s) to sample the
actual world routines and [independent checks](../tests/test_world.py)
to measure their behaviour over seeds 1–200. The adapter keeps going
after a normal flight would end so you can measure longer trajectories.

### Can the tank recover at all?

`make sweep` tries seven fixed sequences on seeds 0–29,999. It allows
three doses, pads short sequences with waits up to 24 ticks and counts a
win after three consecutive qualifying ticks. This isolates the world
rules. It leaves out the cost of research, instrument error and grafts.

| Sequence | Worlds that recovered |
| --- | ---: |
| Wait, high UV alone or repeated feeding, each tried separately | 0 |
| Three doses | 14,728 |
| Three doses, high UV, two feeds | 16,580 |
| Cut, three doses, high UV | 19,203 |
| High UV, three doses | 13,602 |

At least one of these sequences worked in each of the 30,000 worlds.
The more interesting question is whether you can pick a working sequence
from what the lab shows you and still afford it. That’s the question behind
the [600-flight test](flight-tests.md#does-looking-at-the-slides-help).
