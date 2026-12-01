# Ball on a slope: room specification

**Status, 2026-11-30:** built, after early build 0.5, from AI Toys' Gradient Descent (`../../ai-toys/gradient-descent/`), with its curve. The model is `sims/slope_model.py`.

## The one thing it teaches

**Training is stepping against a slope. It is not understanding.** The "model" is one dial, w, and the curve is its error at each setting. Training reads the slope under the ball and steps the other way, again and again. Where it ends up depends on where it started and how big its steps are. It has no idea where the right answer is: it settles happily in a shallow valley, and a big enough step throws it off the curve.

## The "wait, what?" moment

> Fire from the help page: the ball sits at 8.8. Tap fire fourteen times, or hold it: it walks left and settles in the shallow valley, at 7.38, error 5.74. `SETTLED: SHALLOW VALLEY`. Now push left until the drop point is 1.0 and fire again: same curve, same rule, and in seven steps it is in the deep valley, at 2.35, error 2.13, less than half. On the first run the ball never knew the deep valley was there. It only ever reads the slope under it.

The toy's five runs, all reproduced with its step counts:

| Dropped at | Step size | Ends | Steps |
|---|---|---|---|
| 8.8 | 1.00 | shallow valley, 7.38, error 5.74 | 14 |
| 1.0 | 1.00 | deep valley, 2.35, error 2.13 | 7 |
| 0.5 | 1.00 | off the left edge | 1 |
| 2.2 | 2.50 | 200 steps, still bouncing round the deep valley | 200 |
| 8.8 | 0.05 | shallow valley, more slowly | 113 |

## The screen

![From 8.8: the shallow valley](../../assets/slope-shallow.png) ![From 1.0: the deep valley](../../assets/slope-deep.png)

- **The curve**, the toy's, across the middle: error from 0 at the bottom to 11 at the top, w from 0 to 10 across.
- **DEEP and SHALLOW** under the two valleys.
- **The ball**, three by three dots sitting on the curve.
- **Footprints:** a dot on a line under the curve wherever the ball has stepped from. The toy leaves its trail on the curve; at this size a trail there would be lost in the curve's own dots.
- **The top line:** `AT  8.80   ERROR  7.51`, where the ball is and its error.
- **The counts line:** `STEP   0   SLOPE  1.58`, steps since it was dropped and the slope under it.
- **The status line:** `FIRE: STEP. HOLD: RUN`, or the verdict: `SETTLED: DEEP VALLEY`, `SETTLED: SHALLOW VALLEY`, `DIVERGED: OFF THE EDGE` or `200 STEPS: NOT SETTLING`.
- **The knob line:** `STEP SIZE 1.00 DROP  8.8`.

## Controls

| Control | What it does |
|---|---|
| Fire | One step. Held, a step every 8 frames. After a verdict, the ball dropped again |
| Left, right | The drop point, a tenth a push, faster when held; the ball dropped there |
| Up, down | The step size: 0.05, 0.10, 0.25, 0.50, 1.00, 1.50, 2.00 or 2.50 |
| Reset | Dropped at 8.8, step size 1.00 |
| Select | Back to the menu |

The room takes a push only when it has finished drawing, a fraction of a second.

## The model, and what the console does

- **The curve is the toy's:** nine points, (0, 5.2) (1, 7.4) (2.2, 2.2) (3.6, 4.8) (5, 9.6) (6.4, 6.6) (7.6, 5.8) (9, 7.8) (10, 9.4), joined by Catmull-Rom pieces with the ends clamped.
- **The console works out the curve, the slope and every step itself.** w is kept as W = 2,560 w, so a tenth is 256. In each piece, the place t is a 16-bit fraction found with one multiply. The error is a cubic in t, worked out by Horner's rule with three 16 by 16-bit multiplies, its four coefficients the toy's times 1,024. The slope is the same, from the coefficients of the curve's derivative divided by the piece's width. The toy finds its slope from two points close together. That differs from the exact derivative only at the joins.
- **The step is the toy's**, w less step size times slope times 0.16. It settles when a step moves the ball 0.0039 or less, where the toy says less than 0.004. The ball has diverged when it leaves 0 to 10, and is kept on the screen at -0.4 or 10.4, as in the toy. It gives up at 200 steps. Settling within 0.5 of 2.2 is the deep valley, as in the toy.
- **Step sizes in eight steps** where the toy has a slider from 0.05 to 2.5.

## How it fits

- **One slice**, the room's, with 11 bytes to spare. Its text, about 400 bytes, lives in Memory that repairs' text slice and is copied a line at a time through `FarRd`.
- **Memory:** 80 of the 86 bytes a room has, nothing in the cartridge's RAM but the picture.
- **Units**, measured with `make run`: a 32-bit multiply is two of MulQS and takes 5.6 ticks. A curve column takes three units: its piece (10 ticks), its error (21), its dots (24). The ball's error and slope take 10, 21 and 14. Erasing the ball takes 23, and drawing it two units of 15 at most. A step takes 9. A line of text is copied (15), its numbers written, then each half drawn (27).

## Must reproduce

`tests/test_slope.py` drives the room by joystick beside the model. At each push, every dot of the curve, the ball and the footprints, and every text line, are the model's, and so are where the ball is, its steps and the verdict. It covers the toy's moment: the shallow valley in 14 steps from 8.8, then the deep valley in 7 from 1.0. It also covers off the edge from 0.5, 200 steps from 2.2 at step size 2.50 with fire held, three steps at each step size, RESET, and runs to the end from 5.0, 10.0 and 0.0. Every frame is 262 lines.

## Not yet

- **Step sizes between the eight**, as the toy's slider allows.
- **The toy's trail on the curve**, and its "last step size" readout.
- **Two balls at once**, dropped either side of the ridge.
- Sound: a tick for each step.
