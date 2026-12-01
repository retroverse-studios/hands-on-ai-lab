# Peg board: room specification

**Status, 2026-12-01:** built. The plan's Peg board (`03-lab-plan.md`), Francis Galton's board of 1889. The model is `sims/pegs_model.py`. It is on the map's island Chance makes shapes.

## The one thing it teaches

**Many small random choices add up to a bell.** Each ball goes left or right at random at each of eight pegs. Nobody aims it. The bins still fill in a bell curve, the shape behind most of the averages and errors in this lab.

## The "wait, what?" moment

> The first ten balls bounce where you can watch them, and land anywhere. By 500 the bins make a bell, the middle bin 132 high and the two ends 2. Push up: right is now 5 times in 8, the bins empty, and the new bell grows a bin over, still a bell.

## The screen

![A ball falling](../../assets/pegs-falling.png) ![500 balls](../../assets/pegs-500.png)

- **Eight rows of pegs**, a triangle, and **nine bins** under them.
- **The balls**: the first ten fall a bounce every four frames; then a ball a unit, too fast to see.
- **The count and the lean:** `500 BALLS, RIGHT 4 IN 8`.
- **The knob line:** `STICK: LEAN  FIRE: PAUSE`.

It stops by itself at 10, 100 and 500 balls.

## Controls

| Control | What it does |
|---|---|
| Up, down | The lean: right 1 to 7 times in 8. A new lean empties the bins |
| Fire | On to the next stop, or a pause |
| Reset | The bins emptied, the lean kept |
| Select | Back to the map |

## The model, and what the console does

- **A ball** is eight rolls: right if a roll's low three bits are under the lean. Its bin is how many times it went right.
- **Bin j's c-th ball** is the dot (13 + 8 j + c mod 7, 63 − c / 7). Each bin keeps where its next ball goes, so landing is a dot, not a division.
- **The pegs:** row k, peg i at (48 + 8 i − 4 k, 2 + 3 k). **The walls:** columns 12 + 8 j, rows 26 to 63.

## How it fits

- **One slice**, 852 bytes spare. Zero page: 64 of 86 bytes. On the room template.
- **Time:** a ball is 31 ticks, its eight rolls most of it. 500 balls take about 4 seconds after the first ten.

## Must reproduce

`tests/test_pegs.py`: at each stop, level and leaning both ways, the picture's top 64 rows dot for dot and both lines are the model's; a pause part way; the lean against both ends; RESET. Every frame is 262 lines.

## Not yet

- **Rows of pegs**, the plan's other knob.
- **The bell drawn over the bins**, the curve the balls make for.
