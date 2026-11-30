# Langton's ant: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/ant_model.py`.

## The one thing it teaches

**Simple rules can hide long stories.** An ant on a grid of dots: on an empty dot it turns right, on a lit one left; it turns the dot over and steps forward. Nothing else. For about ten thousand steps it scribbles a mess that looks like nothing. Then, from nowhere, it starts building a highway: the same 104 steps over and over, marching off for ever. Chris Langton described it in 1986. Nobody has proved that every start ends in a highway; nobody has found one that does not.

## The "wait, what?" moment

> Set SPEED to FAST and watch. A blob grows, ragged, for thousands of steps. At about step 10,000 a stripe breaks out of one side and runs diagonally off the screen, comes back round the other side, and keeps going. The rule never changed.

## The screen

![At 8,188 steps](../../assets/ant-mess.png) ![At 20,088: the highway, round the edges](../../assets/ant-highway.png)

- **The grid** is the kit's picture itself, 96 by 64 dots, the edges joined round.
- **The dot**, the kit's cursor, for turning dots over by hand.
- **The status line:** `STEPS 20088`.
- **The knob line:** `< SPEED     FAST > FIRE`.

## Controls

| | Running | Paused |
|---|---|---|
| Stick | Move the dot, a dot a frame | Left, right: choose a knob. Up, down: change it |
| Fire, a tap | Turn over the dot under the cursor | Go on |
| Fire, held two thirds of a second | Pause | |
| Reset | A clear grid, the ants where they start | The same |
| Select | Back to the menu | Back to the menu |

| Knob | Values | Starts at |
|---|---|---|
| ANTS | 1 to 4, each starting at its own place and facing its own way; a change starts again | 1 |
| SPEED | SLOW, a step a frame; MID, 8; FAST, as many as fit, about 10 | MID |

## The model

- Each step every ant, in order, reads its dot, turns (right on empty, left on lit), turns the dot over and moves one dot, round the edges.
- The ants start at (48, 32) facing up, (32, 20) right, (64, 44) left, (40, 48) down.
- The model's checks: one ant's highway has begun by step 9,984; at 10,000 steps its mess, 720 dots, fits on the screen, columns 29 to 77 and rows 10 to 54, so the highway is not an artefact of the edges.

## How it fits

- One slice, 990 bytes free. `FlipDot`, about 60 bytes in the fixed slice, reads a dot and turns it over in one go, so a step is a few hundred cycles.
- **Memory:** 34 of the 86 bytes a room has.

## Must reproduce

`tests/test_ant.py` drives the room by joystick and runs the model beside it. On every frame, once the model has taken as many steps, every dot, every ant and the count are the model's: one ant at MID and at FAST past 11,000 steps, where it is building its highway; three dots turned over by the cursor; ANTS 3 at SLOW, a step a frame; RESET. Every frame 262 lines.

## Not yet

- **Rules of more colours** (LLRR, RLR...): the picture has one colour.
- **The ant drawn**: it shows only by the dots it changes.
- Sound.
