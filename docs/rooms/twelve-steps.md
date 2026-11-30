# Twelve steps: room specification

**Status, 2026-11-30:** built, after early build 0.5, from AI Toys' Drift Compounds (`../../ai-toys/drift-compounds/`), with its data. The model is `sims/drift_model.py`.

## The one thing it teaches

**Small errors compound, and a wrong answer does not look wrong.** A job has twelve steps, each right 95% of the time. A step that goes wrong does not stop the job: every later step builds on it, and the job ends with a finished, tidy, wrong result. Checking only the end catches little, because by then the mistake is buried. Checks spread through the job catch nearly everything.

## The "wait, what?" moment

> Fire from the help page: 100 runs of the job go down the track, a bead each. At 95% a step, 54 come out right and 46 come out wrong. Nothing stopped the 46: they finished like the others, and only the hollow middle of their beads gives them away. Put one review at the end, after step 12: 64. Put four, after steps 3, 6, 9 and 12: all 100.

The toy's numbers, all reproduced: 54 at 95% with no checks, 90 at 99%, 64 with a review after 12, 65 with one after 6, 100 with four.

## The screen

![95%, no reviews: 54 right](../../assets/steps-none.png) ![Four reviews: 100 right](../../assets/steps-four.png)

- **The track:** twelve boxes across the top, one a step.
- **The reviews:** a flag in the gap after a step, and under it a bracket over the steps it can see back to: that step and the two before.
- **The cursor**, a white dash in the gap where fire puts or takes away a review.
- **The beads:** 100 runs, ten by ten, one drawn each frame as it comes off the track. Solid if it ended right; hollow if it ended wrong.
- **The status line:** `CORRECT   54  WRONG   46`, counting up as the beads arrive.
- **The second line:** `STEP  95%      0 REVIEWS`, the chance a step is right and the reviews' cost, 100 for each.

## Controls

| Control | What it does |
|---|---|
| Left, right | The cursor to another gap, after step 1 to 12 |
| Fire | A review in that gap, or the one there taken away. Four at most |
| Up, down | How reliable a step is: 80, 85, 90, 95, 97, 99 or 99.9% |
| Reset | No reviews again |
| Select | Back to the menu |

Each change sends all 100 runs down the track again, about two seconds.

## The model, and what the console does

- **The runs are the toy's.** Its mulberry32 dice, seed 7, one stream for each reliability, run by run and step by step: a step goes wrong when a draw is above the reliability. The model works them out and the cartridge keeps them as a table, 12 bits a run, 7 times 100 runs, in a slice of their own.
- **The console does the rest.** For each run it walks the twelve steps: the first step that goes wrong makes the run wrong; a review after step c puts it right if the step it went wrong at is c, c - 1 or c - 2. Older mistakes have been built on and pass the review unseen. It counts the right runs and draws each bead.

What reviews do at each reliability, runs right of 100:

| Step | No reviews | After 12 | After 4, 8, 12 | After 3, 6, 9, 12 |
|---|---|---|---|---|
| 80% | 13 | 23 | 64 | 100 |
| 85% | 20 | 32 | 73 | 100 |
| 90% | 27 | 39 | 80 | 100 |
| 95% | 54 | 64 | 89 | 100 |
| 97% | 69 | 74 | 92 | 100 |
| 99% | 90 | 90 | 95 | 100 |
| 99.9% | 99 | 99 | 99 | 100 |

Four reviews three steps apart see every step, so they catch every run at any reliability. That is the toy's rule, and the room keeps it: a review that sees three steps back is generous.

## How it fits

- **Two slices:** the room's and its runs' table, read through `FarRd`.
- **Memory:** 34 of the 86 bytes a room has, twelve of them noughts for clearing a row. Nothing in the cartridge's RAM.
- **Units**, measured with `make run`: rows 0 to 23 cleared on the way in, six a unit, 14 ticks; half a box, 23; a review's flag or half its bracket, 24; ten bead rows cleared, 23; a run walked and its bead drawn, 31, one a frame; the longest piece of text, 28.

## Must reproduce

`tests/test_steps.py` drives the room by joystick: at 95%, 99%, 99.9% and back to 95%; with a review after 6, after 6 and 12, after 12 alone, after 3, 6, 9 and 12, a fifth refused, and after RESET, the runs right, both lines of text and every dot of the picture (boxes, flags, brackets, solid and hollow beads) are the model's. Every frame 262 lines.

## Not yet

- **A review that sees further back**, or less far: the toy fixes it at three steps.
- **The cost of a review against the cost of a wrong answer**, which the second line hints at.
- Colour for the wrong beads, and sound.
