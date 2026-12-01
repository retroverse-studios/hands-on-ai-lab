# Random walkers: room specification

**Status, 2026-12-01:** built. The plan's Random walkers (`03-lab-plan.md`). The model is `sims/walkers_model.py`. It is on the map's island Chance makes shapes.

## The one thing it teaches

**A random walk gets about as far as the square root of its steps.** Sixteen walkers each take a step of one dot any way at random. Their trails spread from the middle, but four times the steps only take them twice as far. The same square root is why a thousand darts are not ten times better than ten.

## The "wait, what?" moment

> At 16 steps they are about 4 dots away. At 64, about 8. At 256, about 15. Each line under the picture puts the square root of the steps beside it: 4, 8, 16.

## The screen

![16 steps](../../assets/walkers-16.png) ![256 steps](../../assets/walkers-256.png)

- **The trails** of sixteen walkers, from the middle.
- **How far:** `256 STEPS: ABOUT 15 AWAY`.
- **The square root beside it:** `SQUARE ROOT OF 256 IS 16`.

It stops by itself at 16, 64 and 256 steps.

## Controls

| Control | What it does |
|---|---|
| Fire | On to the next stop, or a pause at the end of a step |
| Reset | Every walker back to the middle |
| Select | Back to the map |

## The model, and what the console does

- **A step** moves the walkers in fours: a roll of the shift register, two bits a walker: right, left, down, up. A walker at the edge stays where it is. Each place a walker comes to is lit.
- **About so far away** is the whole square root of the mean of each walker's x² + y² from the middle, from a table of squares, by counting up the squares.

## How it fits

- **One slice**, 756 bytes spare. Zero page: 79 of 86 bytes. On the room template.
- **Time:** four walkers a unit, 14 ticks; a step is four units, so about a step a frame.

## Must reproduce

`tests/test_walkers.py`: at each stop, and paused part way, the picture dot for dot, both lines and every walker's place are the model's; fire at the end does nothing; RESET at a stop and while they walk. Every frame is 262 lines.

## Not yet

- **The lean**, the plan's knob: a walker likelier to go one way.
- **The number of walkers.**
