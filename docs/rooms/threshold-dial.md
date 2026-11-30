# Threshold dial: room specification

**Status, 2026-11-30:** built, after early build 0.5, from AI Toys' Threshold Dial (`../../ai-toys/threshold-dial/`), with its data. The model is `sims/threshold_model.py`.

## The one thing it teaches

**Overall accuracy is not evidence that a model works.** A detector scores 1,000 units off a line for faults; 50 are faulty. Every unit at or above the threshold is flagged. The headline, how many it gets right, is highest at a threshold that ships most of the faults, and a detector that flags nothing at all scores 95%. The threshold is a decision about which error costs more.

## The "wait, what?" moment

> Fire: the highest accuracy, worked out by the console: threshold 64, 96.5% right. The line under it says CAUGHT 21 OF 50, SHIP 29. Push down to FLAG NONE: a detector that never flags anything scores 95.0%, a point and a half behind. Fire again for catch every fault, 31, and again for the cheapest, 42: 81.6% right, 47 of 50 caught, $2,105 against the best headline's $11,630. And LINE A 60%, LINE B 15% at 64: the faults the model scores lower are the ones it ships.

The toy's numbers, all reproduced: 96.5% at 64, 95.0% flagging nothing, 81.6% and $2,105 at 42, 56.4% and $2,180 at 31, and lines A and B at 60% and 15%.

## The screen

![At 64: the highest accuracy](../../assets/threshold-64.png) ![At 42: the cheapest](../../assets/threshold-42.png)

- **The good units**, 950 of them, as bars: a column a score, 0 to 95 (none scores higher), standing on the bottom row.
- **The faults** as pins above: line A's 30 in the stack by A, line B's 20 by B, a dot each, stacked where they share a score.
- **The threshold**, a dotted line, drawn by turning dots over so that moving it leaves the bars and pins as they were.
- **The status line:** `AT  64   96.5% RIGHT`.
- **The second line**, chosen by up and down: `CAUGHT  21 OF 50 SHIP 29`, `ALARMS    6 OF 950 GOOD`, `LINE A   60% LINE B  15%`, `COST $11630   ($400, $5)`, `FLAG NONE:   95.0% RIGHT`.

## Controls

| Control | What it does |
|---|---|
| Left, right | The threshold down or up, a step at once and every 4 frames while held |
| Up, down | What the second line shows |
| Fire | The next preset: highest accuracy, catch every fault, cheapest, flag nothing |
| Reset | The threshold at 50, the counts worked out again |
| Select | Back to the menu |

No knobs and no pause: the room only ever waits for you.

## The model, and what the console does

- **The data** is the toy's. The good units: 950 scores from the toy's mulberry32 dice, seed 41, by Box-Muller with mean 30 and spread 14, rounded and held to 0-100, as the toy's JavaScript does; worked out by the model and kept as a table of how many score each value. The faults: the toy's 50 frozen scores.
- **The console counts.** On entering, it goes through every threshold from 100 down to 0, adding up the false alarms and the faults caught at or above each, and keeps them in RAM. As it goes it finds the presets: the highest accuracy (the lowest threshold of a tie), the highest threshold that still catches every fault, and the cheapest (the lowest of a tie), at $400 a missed fault and $5 a false alarm.
- **Everything shown** is worked out from those counts: right of 1,000 as a percent to one place, the cost, the lines' recall. Line A's percent of 30 is rounded from a small table; line B's is five times its count.

## How it fits

- **Two slices:** the room's (the picture, the line, the controls) and its counts' and text's, called through `Far`. The tables of scores are in both.
- **Memory:** 46 of the 86 bytes a room has; the counts for 101 thresholds in the cartridge's RAM, 404 bytes.
- **Units:** two thresholds counted, 22 ticks; half a row of the picture, 31; eight dots of the line, 18; the longest piece of text, a view's numbers, 36, so this room waits for 38 before drawing text.

## Must reproduce

`tests/test_threshold.py` drives the room by joystick: its counts at all 101 thresholds are the model's; the presets it found are 64, 31 and 42; at 50, at each preset, in each view and after the stick and RESET, every number shown and every dot of the picture (the bars, the pins, the dotted line) are the model's. Every frame 262 lines.

## Not yet

- **Changing the costs**, which the toy allows: the cheapest moving when a missed fault costs $4,000.
- Colour for the two lines, and for the flagged side.
- Sound.
