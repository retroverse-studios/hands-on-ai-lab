# The network's arithmetic: specification

**Status, 2026-11-29:** written, and running on the 6507 in a test harness. This is the first part of the lab's specification. It covers the neural network rooms: One neuron, Iced or hot, and later the Drink mixer. The code that defines it is `sims/nn_model.py`. This page says the same thing in words. Where they differ, the code is right and this page is wrong.

## Why the 6507 and Python must agree to the bit

A network that learns is a long chain of small sums, and a difference in the last bit of one of them grows. So the 6507 code is not checked against "roughly what a network does". It is checked against `sims/nn_model.py`, step by step, every weight. That makes the Python model the answer key for every network room, and lets any change be tested without a console.

## Numbers

- **Activations** (inputs, hidden outputs, the output, targets) are whole numbers 0 to 255. 0 means no, 255 means yes.
- **Weights** are signed 16-bit whole numbers. 256 stands for 1.0. They are held between -32,768 and 32,767: an addition that would go past either end stops at it.
- **The bias** is an extra input that is always 255.

## The one multiply

Every product in the network is `mul(w, b)`: a signed 16-bit `w` times `b`, the exact result, then divided by 256 and rounded down. `b` is 0 to 255, except in one place where it is a delta from -128 to 127. Rounded down means towards minus infinity, so `mul(-1, 1)` is -1, not 0.

On the 6507 that is the top two bytes of the exact 24-bit product. Two routines give it, in `src/maths/mul.inc`:

| Routine | How | Cycles, call and return included | Size |
|---|---|---|---|
| `MulQS` | Quarter squares: a×b = ⌊(a+b)²/4⌋ − ⌊(a−b)²/4⌋, from tables | 113 to 125, mean 119 | 2K of tables |
| `MulSA` | Shift and add, a bit of `b` at a time | 233 to 373, mean 303 | 30 bytes |
| `MulSSigned` | For a negative `b`: multiply by −b with `MulQS` and negate the 24-bit result | 122 to 189 | |

The lab uses `MulQS`. With 128K of ROM, 2K of tables for 2.5 times the speed is an easy trade. `MulSA` stays for anywhere the tables cannot be reached.

## Two tables

- **Sig**, the squashing curve every neuron applies to its sum: entry *i* is 255 / (1 + e^−(i−128)/32), rounded to the nearest whole number. A neuron's output is `Sig[i]` where *i* is the sum divided by 32, rounded down, plus 128, held to 0 to 255. So entry 128 is a sum of 0, and the table covers sums from −16.0 to +16.0 (in the units where 256 is 1.0), laid over the usual curve from −4 to +4. Each neuron's curve is the textbook sigmoid stretched four times wider. That is a choice, not a mistake: it is what was tested, and it learns.
- **Der**, the slope of that curve at an output *a*: a × (255 − a) / 256, rounded down. 0 to 63.

Each is 256 bytes, made by `python3 sims/nn_model.py tables`.

## One training step

For one example, inputs x and target t:

1. **Forward.** Each hidden neuron's sum is the total of `mul(weight, input)` over its inputs and its bias, each product rounded down on its own, added in 24 bits. Its output is the Sig of that sum. The output neuron does the same over the hidden outputs and its bias, or over the inputs if there is no hidden layer.
2. **The output's delta.** `d_o = mul(t − o, Der[o])`. Between −63 and 63.
3. **The hidden deltas**, from the output weights as they were before this step: `d_h = mul(mul(w2, d_o), Der[h])`. The inner multiply is the one with a negative `b`.
4. **Move the hidden weights.** Each `w1 += mul(d_h, input) × 2^L`, held to the 16-bit range.
5. **Move the output weights.** Each `w2 += mul(d_o, hidden output) × 2^L`, held the same way.

*L* is the learning-rate knob, 0 to 4, so the rate is 1, 2, 4, 8 or 16. With these sizes no product shifted by up to 4 can leave the 16-bit range before it is added, so only the addition needs holding.

## Starting weights

From a 16-bit Galois shift register with taps $B400, seeded with any number but 0. Each weight takes sixteen steps of it, then is its low 9 bits less 256, so −256 to 255: −1.0 to just under 1.0. Hidden weights first, row by row, then the output's.

Sixteen steps, not one. One step only shifts the register along by a bit, so weights taken a step apart share most of their bits and the starts are not random. The first version of the model did that, and its results looked better than they were.

## The puzzle

Iced or hot. The two inputs are **how hot the day is** and **how hot the drink is**. You enjoy it when exactly one is hot: an iced drink on a hot day, a hot drink on a cold day. That is XOR. With these inputs it is XOR itself, not XOR turned upside down as `02-neural-net-plan.md` first had it.

| Day | Drink | Enjoy |
|---|---|---|
| 0 | 0 | 0 |
| 0 | 255 | 255 |
| 255 | 0 | 255 |
| 255 | 255 | 0 |

An epoch is the four in that order, once each. The network counts as **right** when all four outputs are on the correct side of 128, and **sure** when all four are within 64 of their targets.

## What it does, measured

From `python3 sims/nn_model.py stats 500`: 500 random starts for each setting, up to 3,000 epochs.

| Hidden neurons | Rate | Right | Sure | Median epochs to sure |
|---|---|---|---|---|
| 0, one neuron | any | 0 of 500 | 0 of 500 | never, as it should be |
| 2 | 2 | 500 | 500 | 1,529 |
| 2 | 8 | 500 | 500 | 380 |
| 2 | 16 | 500 | 500 | 201 |
| 3 | 8 | 500 | 500 | 365 |
| 4 | 8 | 500 | 500 | 355 |

All 500 starts learn it with a hidden layer, every time. With real fractions a network of two hidden neurons is known to get stuck on XOR now and then. It has not done so here. Why is not known, and it means the room will not show a network getting stuck unless a start that sticks is found and kept as a preset.

## On the 6507, measured

From `python3 tests/maths/test_net.py --full`. The harness is a 4K ROM run in B3/S23's cycle-exact 6507 (`game-of-life/shared/tools/vcs.py`).

- **Exact agreement.** For 0 to 4 hidden neurons, at four rates, from three random starts each, 400 steps each: every output and every weight after every step equals the Python model's. A copy with one wrong byte in Sig disagrees, from step 236, so the check can fail.
- **A whole run.** Two hidden neurons at rate 8 is sure after 374 epochs on the 6507, the same as in Python. Its answers for the four drinks end at 30, 204, 194 and 16, against 0, 255, 255 and 0.
- **The cost of one training step:**

| Hidden neurons | Cycles, mean, at rate 8 |
|---|---|
| 0 | 1,675 |
| 1 | 3,129 |
| 2 | 5,471 |
| 3 | 7,812 |
| 4 | 10,154 |

- **RAM:** 85 bytes of the console's 128 for a network of up to 4 hidden neurons, its workings and the multiply's: 14 for the multiply, shared by every room, and 71 for the network. In the cartridge the network's 71 are part of the room's own variables, laid over other rooms' (`src/rooms/iced_zp.inc`).

## What that means for the room

With two hidden neurons at rate 8, learning to "sure" takes 374 × 4 = 1,496 steps, about 8.2 million cycles.

- With the 96 by 80 picture on screen, B3/S23 has about 5,000 cycles a frame for work. That is about one step a frame, so about 27 seconds to learn, watching. At rate 16, about 15 seconds. **Measured in the cartridge, 2026-11-29:** 50 seconds at rate 8 and 26 seconds at rate 16, including redrawing the map (`docs/rooms/iced-or-hot.md`).
- With the picture off between updates (turbo), roughly 20,000 cycles a frame: **about 7 seconds**.
- The map of answers, 16 by 16, needs 256 forward passes of about 2,500 cycles each: about 640,000 cycles, so a full redraw takes about two seconds with the picture on. It would be redrawn a strip at a time while the network learns, which should look like a scan line passing over it.

Those last two figures are estimates built on the measured step cost and B3/S23's measured budget. The lab's own frame budget is not set yet.

**As units.** In the cartridge a training step is split into units that each fit the time between pictures: one per hidden neuron forward, the output, the output's delta, one per hidden delta, one per hidden update, and the output's update. The longest is the output's update at 4 hidden neurons, 1,595 cycles with its bookkeeping. Setting up a network is units too, one weight each. `src/maths/net.inc` lists them; `Train` and `NetInit` run them in order for the tests.

**Faster if needed.** Half of the training inputs are 0, and `mul(w, 0)` is always 0, so skipping those multiplies would save about a quarter of a step. Not done, because it is not needed yet.

## Open

- Whether a preset start that gets stuck exists, for the room to show that networks can fail.
- The drink mixer has 5 inputs, not 2. `NIN` in `src/maths/net.inc` is a constant now, and becomes a setting then.

## Running the checks

```
python3 sims/nn_model.py stats 500      # how often and how fast it learns, about a minute
python3 tests/maths/test_mul.py         # both multiplies, 56,832 products each, about 10 seconds
python3 tests/maths/test_net.py --full  # 6507 against the model, about 50 seconds
```

The two tests need B3/S23's `vcs.py`, which they find in `../game-of-life/shared/tools/` or at `$B3S23_TOOLS`.
