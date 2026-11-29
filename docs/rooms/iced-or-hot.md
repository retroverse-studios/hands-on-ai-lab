# Iced or hot: room specification

**Status, 2026-11-29:** built, in early build 0.1. The first room, and the one that proves the lab's framework. The arithmetic is `../04-maths-spec.md`.

## The one thing it teaches

**One neuron draws one straight line. Some questions need more than one.** You enjoy an iced drink on a hot day and a hot drink on a cold day. No single straight line on the map separates those two corners from the other two, so a single neuron can never learn it. Give it a hidden layer of two neurons and it can.

## The "wait, what?" moment

> The room starts with one neuron (HIDDEN 0) at RATE 16. Press fire and it trains. Usually it settles on OR: three drinks right, and quite sure that a hot drink on a hot day is lovely. The map lights everything except the cold-day, iced-drink corner. RIGHT stops at 3/4 and stays there however long it runs. Pause, set HIDDEN to 2, press fire. In about 200 epochs the hot-hot corner goes dark as well, two opposite corners stay lit, and the status line says SURE. Same data, same rule for learning. The only change is one extra layer.

From some starts, and at lower rates, one neuron settles instead on "maybe" for every drink: the map goes an even grey. Either way it never gets all four. Checked with `sims/nn_model.py`: at rate 16, starts 1 and 2 learn OR and start 3 goes grey; at rate 8, all three go grey.

## The screen

All of it is the 96 by 80 picture.

- **The map**, rows 0 to 63: 12 by 8 squares of 8 by 8 dots. Across: how hot the day is, cold on the left, hot on the right. Up: how hot the drink is, iced at the bottom, hot at the top. Each square is shaded by the network's answer for that day and drink, from empty (won't enjoy it) to solid (will), in 17 steps of an ordered dither. The four corner squares are the four training drinks.
- **The status line**, rows 64 to 69: what the network is doing. `EPOCH 123  RIGHT 2/4`, then `SURE AFTER 374 EPOCHS` when all four training drinks are within a quarter of their targets.
- **The knob line**, rows 72 to 77: `HIDDEN 0  RATE 16  START 1`. While paused, a `>` marks the knob being changed.

Before the room starts, a help page: what the axes mean, what lit means, and "FIRE TO START".

## Controls

| Control | What it does |
|---|---|
| Fire | Run or pause |
| Left, right, while paused | Choose a knob |
| Up, down, while paused | Change it. The network starts again from the same start |
| Reset | The next start: new random weights from the next seed in a fixed list, then paused |
| Select | Back to the menu |

Knobs: **HIDDEN** 0 to 4 (0 is one neuron), starting at 0. **RATE** 1, 2, 4, 8, 16, starting at 16. **START**, which start of the fixed list is in use; Reset moves it on. Starts come from the LFSR in `../04-maths-spec.md`, so start 3 is the same network on every console and in the Python model.

## Work in a frame

Training and drawing are split into units of work that each fit in the time left in a frame, as B3/S23 does:

- a training step is: one unit per hidden neuron, one for the output, one for all the deltas, one per hidden neuron's update, one for the output's update. None is over about 1,500 cycles;
- a map square is: one unit per hidden neuron, one for the output, one to draw the square;
- a line of text is one unit.

After each epoch (four training steps) the room redraws 8 map squares, so the whole map refreshes every 12 epochs while it trains. While paused it redraws continuously.

RIGHT and SURE count the outputs the network gave during the epoch's training steps, before each step's weights moved. That saves four extra forward passes an epoch. So the epoch at which it reports SURE can be one later than `sims/nn_model.py learn` reports, which checks after the epoch.

## Measured

From `tests/test_lab.py` and `tools/run_lab.py`, in the cycle-exact 6507:

- HIDDEN 2, RATE 8, start 1: every weight equals the model's through 1,500 steps; SURE after 375 epochs, as the model gives by the room's rule. About 4,400 frames, 73 seconds.
- HIDDEN 2, RATE 16, start 1: SURE after 197 epochs, about 2,800 frames, 46 seconds. Slower than the half a minute hoped for: the map squares drawn between epochs, and units that start only when 28 timer ticks are left, cost more than estimated. To tune.
- HIDDEN 0, RATE 16, start 1: 801 epochs without SURE; RIGHT never above 3/4. It settles on OR.
- The longest unit of work is a half line of text, 1,855 cycles. The longest network unit is 1,017 cycles (the deltas, HIDDEN 2).
- The stack reaches $F6; the variables end at $F3.

## Must reproduce

- One neuron, any start: never SURE, and RIGHT never 4/4.
- HIDDEN 0, RATE 16, starts 1 and 2: settles on OR (outputs about 34, 214, 212, 250).
- HIDDEN 2, RATE 8, start 1: the weights after every step equal `sims/nn_model.py`'s for the same seed.
- Every frame 262 lines, with the picture on.
