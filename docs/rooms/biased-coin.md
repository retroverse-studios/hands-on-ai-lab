# Biased coin: room specification

**Status, 2026-12-01:** built. Not from AI Toys; the plan's Biased coin (`03-lab-plan.md`). The model is `sims/coin_model.py`. It is on the map's island How a machine learns.

## The one thing it teaches

**A belief is a curve, and evidence reshapes it.** What you believe about a coin's bias is not one number but a spread over every bias, some more likely than others. Each toss bends that curve by Bayes' rule. Two people who start out believing different things, and see the same tosses, disagree at first and agree in the end: with enough evidence, where you started stops mattering.

## The "wait, what?" moment

> Fire from the help page: no tosses. OPEN's curve is flat, every bias as likely as another; SURE's is a hump at a half, as sure the coin is fair as if it had seen 50 tosses. Toss ten times: 7 heads. OPEN's guess jumps to 0.67; SURE's has barely moved, 0.53. Same coin, same tosses, two beliefs. Hold fire to 200 tosses: 140 heads, and both curves are thin spikes side by side, OPEN at 0.70, SURE at 0.66. Push down to make SURE less stubborn and the two spikes become one.

## The screen

![After 10 tosses](../../assets/coin-10.png) ![After 200 tosses](../../assets/coin-200.png)

- **Two curves** over the bias from 0 at the left to 1 at the right: OPEN's a solid line, SURE's dashed. Each is drawn to the same height at its own peak, so its width shows how sure it is.
- **The axis**, with marks at 0, a quarter, a half, three quarters and 1, and the coin's real bias marked under it.
- **The guesses line:** `OPEN 0.67     SURE 0.53`, each curve's mean.
- **The counts line:** `TOSSES  10  HEADS   7`.
- **The knob line:** `COIN 0.70  SURE AS  50`.

## Controls

| Control | What it does |
|---|---|
| Fire | One toss. Held, twenty at a time once the curves are drawn |
| Left, right | The coin's bias, 0.05 to 0.95; a new coin, so its tosses start again |
| Up, down | How sure SURE starts: as if it had seen 2, 4, 10, 20, 50 or 100 tosses, half heads |
| Reset | No tosses, and the coin's dice from the start |
| Select | Back to the map |

## The model, and what the console does

- **The beliefs are Beta curves.** After h heads and t tails, OPEN's is p^h (1-p)^t; SURE's adds N/2 heads and N/2 tails it never saw. The console works out each curve at 96 biases, every time.
- **In logs.** At column x, for the bias (x + 0.5) / 96, the "badness" E = hh x -ln(p) + tt x -ln(1 - p), with -ln p and -ln(1 - p) kept to 1/4096. Each count is at most 250, so each product is one of the kit's multiplies, and E fits 24 bits. To 1/32, as first tried, the curves came out bumpy: the rounding adds up over 200 tosses.
- **The height** is 44 x e^(-(E - Emin)), from a table of 192 heights, so each curve's peak is 44 dots high. The lowest E is at one of the three columns round 96 hh / (hh + tt): one division finds it, and the model checks this for every count the room can reach.
- **The guess** is the mean, (hh + 1) / (hh + tt + 2), to two places.
- **A toss** steps a 16-bit shift register; heads if its low byte is below the coin's 256 x bias. The register starts at 163, picked so that the coin at 0.70 gives 7 heads in the first 10 and 140 in 200.

## How it fits

- **Two slices**: the room, 182 bytes spare; and its text and table of heights, read through `FarRd`. On the 256K cartridge (decision 53).
- **Memory:** 65 of the 86 bytes a room has.
- **Time:** a redraw takes about 35 frames: the two curves' lowest E, then the picture a strip at a time, then the text. 190 tosses with fire held take 8 seconds.

## Must reproduce

`tests/test_coin.py` drives the room by joystick beside the model. After each push, once its work is done, every dot of both curves, the axis and the coin's mark, the three text lines, and the tosses and heads, are the model's. It covers the moment (10 tosses one at a time, then fire held to 200), a toss at 200 that does nothing, every SURE, RESET, a new coin, the coin at both ends with tosses, and RESET again. Every frame is 262 lines.

## Not yet

- **Hiding the coin**, for a second player to set and the first to guess: the plan's two-player mode.
- **A believer of your own**, centred where you choose, not only at a half.
- **The 90% range** of each belief, marked on the axis.
