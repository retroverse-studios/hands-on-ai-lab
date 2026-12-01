# Darts for pi: room specification

**Status, 2026-12-01:** built. The plan's Darts for pi (`03-lab-plan.md`). The model is `sims/darts_model.py`. It is on the map's island Chance makes shapes.

## The one thing it teaches

**Randomness can measure something exact, but slowly.** Darts land at random in a square with a quarter circle in it. The share that land inside is the circle's share of the square, pi over 4, so four times it estimates pi. Each extra right digit costs about a hundred times the darts. This is the Monte Carlo method: a sum too hard to work out, estimated by throwing dice at it.

## The "wait, what?" moment

> Ten darts say pi is 2.8. A hundred say 3.08. A thousand say 3.136, off by 0.0056, and you think it is nearly there. Ten thousand say 3.1488: off by 0.0072, no better. The darts settle on pi, but at a crawl.

## The screen

![Ten darts](../../assets/darts-10.png) ![Ten thousand darts](../../assets/darts-10000.png)

- **The square**, 64 dots by 64, its right edge drawn. Each dart inside the quarter circle lights its dot, so the quarter circle fills in.
- **The sum beside it:** `4 X IN / DARTS = PI ?`.
- **The count:** `  769 IN  1000 DARTS`.
- **The estimate:** `PI 3.1360 OFF BY 0.0056`, to four places.

It stops by itself at 10, 100, 1000 and 10000 darts.

## Controls

| Control | What it does |
|---|---|
| Fire | On to the next stop, or a pause |
| Reset | The darts cleared, from none |
| Select | Back to the map |

## The model, and what the console does

- **A dart** is two rolls of the shift register (16 bits, taps $B400, eight steps a roll): u and v, each the roll's low 7 bits. It is inside if u² + v² < 16218, from a table of squares. That circle, radius 127.35, holds 12867 of the 16384 places a dart can land, and 4 × 12867 / 16384 = 3.14136: the nearest the grid comes to pi.
- **Its dot** is (u / 2, 63 − v / 2).
- **The counts** are kept twice: in binary for the sum, and in decimal, two digits a byte, for the screen.
- **The estimate** is 4 × inside / darts by long division, a digit at a time, cut to four places. Off by is worked out in decimal: the estimate less 3.1416, or the other way round.

## How it fits

- **One slice**, 401 bytes spare. Zero page: 59 of 86 bytes.
- **Time:** a dart is about 11 ticks, so about 8 a frame; ten thousand take about 20 seconds. The estimate's line, the long division, is 44 ticks, the longest unit of any room, and fits only at the start of a spell.
- **Built on the room template** (`src/rooms/room_base.tpl`, decision 62): the help page, the scheduler, the text lines and the shift register.

## Must reproduce

`tests/test_darts.py`: at each stop the picture's top 64 rows dot for dot and both lines of text are the model's; paused by fire part way, the darts so far, dart for dart; fire at 10000 does nothing; RESET at a stop and while the darts fly. Every frame is 262 lines.

## Not yet

- **Bet a number before it settles**, the plan's idea.
- **A graph** of the estimate against the darts, on a scale of their logarithm.
