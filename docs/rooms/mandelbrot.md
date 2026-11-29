# Mandelbrot: room specification

**Status, 2026-11-29:** built, after early build 0.5, with two of the six shortcuts planned in `06-more-rooms.md`. The model is `sims/mandel_model.py`.

## The one thing it teaches

**A smarter search beats a faster machine.** The Mandelbrot set is drawn by asking the same question of every dot, and the question is expensive. Two shortcuts answer it for most of the dots without asking. The picture is the same, dot for dot, and the count of multiplies on the screen is a third of what it was.

It is also the plainest answer to "can a 6507 do that?": yes, with whole numbers, and no floating point anywhere.

## The "wait, what?" moment

> The room starts drawing the whole set, a block at a time from the top. A minute later it is done: MULTS 31634, SECS 59. Now set KNOWN to YES and MIRROR to YES and watch it draw again. The same picture, the same dots. MULTS 9712, SECS 18. Nothing about the console changed between the two.

Then set DETAIL to HIGH for the picture with four times the dots, which the shortcuts bring in at 72 seconds where plain would take four minutes. And SHADE to BAND, for the stripes outside the set.

## The screen

![Rough, plain, a minute's work](../../assets/mandel-rough.png) ![High detail, with both shortcuts](../../assets/mandel-fine.png)
![Bands](../../assets/mandel-bands.png)

- **The picture**, rows 0 to 63, drawn from the top as it is worked out.
- **The status line:** `MULTS  31634  SECS 59`: multiplies done so far, and seconds on the clock. Both stop when the picture is finished.
- **The knob line:** `< KNOWN       YES > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | Pause, or go on. When the picture is finished, draw it again |
| Left, right | Choose a knob |
| Up, down | Change it. The picture starts again |
| Reset | Start the picture again |
| Select | Back to the menu |

Knobs:

| Knob | Values | Starts at |
|---|---|---|
| VIEW | WHOLE, SEAHORSE, ELEPHANT, MINI | WHOLE |
| DETAIL | LOW: blocks of four dots, 48 by 32 of them. HIGH: every dot, 96 by 64 | LOW |
| LIMIT | 8, 16 or 32: the most times a dot is tried before it is taken to be in the set | 16 |
| KNOWN | NO or YES | NO |
| MIRROR | NO or YES | NO |
| SHADE | SET: a dot in the set is lit. BAND: a dot outside is lit if it got away after an odd number of tries | SET |

## The arithmetic

No floating point. A number is 16 bits, signed, in 4096ths: 12 bits after the point, and room for sizes up to 8.

- **A dot** is a number c with two parts, cx across and cy up. z starts at c. Then, over and over: x' = x² − y² + cx and y' = 2xy + cy.
- **It has got away** when x² + y² is more than 4. If it lasts LIMIT times it is taken to be in the set.
- **A multiply** takes the two sizes, multiplies them with the lab's multiply a byte at a time, drops the low 12 bits and puts the sign back. A try is three of them: x², y² and xy.
- 2xy is not got from (x + y)², the usual saving, because that rounds differently above the middle line and below it, and MIRROR would show the difference.
- A number of 4 or more is never squared: it would not fit. A dot that reaches one has got away.
- **LOW detail** works a block out at its middle, so that the top half of the picture mirrors the bottom exactly.

## The two shortcuts

**KNOWN.** Most of the set is two shapes with simple formulas: the big heart, and the circle to its left. A dot inside either is in the set, with no trying. Two multiplies settle the circle, (cx + 1)² + cy² < 1/16, and two more the heart: with xq = cx − 1/4 and q = xq² + cy², the dot is in if q × (q + xq) < cy² / 4. Both tests leave a little to spare, so no dot is called in that is not. A dot nowhere near either shape is not tested at all. In all four views, at every LIMIT and both details, KNOWN changes no dot.

**MIRROR.** The set is the same above the real axis and below it. Where the view is centred on that axis, WHOLE and MINI, the top half is worked out and each dot drawn twice.

| WHOLE, LIMIT 16 | Multiplies | Seconds |
|---|---|---|
| LOW, plain | 31,634 | 59 |
| LOW, KNOWN | 19,426 | about 36 |
| LOW, KNOWN and MIRROR | 9,712 | 18 |
| HIGH, plain | 126,308 | about 235 |
| HIGH, KNOWN and MIRROR | 38,567 | 72 |

The multiplies are the model's and the cartridge's, which agree. The seconds marked "about" are worked out from the rate; the others were timed.

## Work in a frame

A multiply is a unit of work: 535 to 653 cycles, with its bookkeeping. The console manages about 530 a second, nine a frame, beside drawing the picture. A dot is many units: a try is three, and a dot in the set at LIMIT 16 is 48. Drawing a block and its mirror, eight dots, is 1,014 cycles.

## How it fits

- **Memory:** 55 of the 86 bytes a room has.
- **The room's slice** has about 500 bytes left.
- **Its help page** is drawn by the room itself from the shared strings slice. The slice the kit reads help pages from is full.

## Must reproduce

`tests/test_mandel.py` drives the room by joystick and, on every frame, compares the picture so far with the model's, and between dots the count of multiplies:

- the whole set, plain, for ten seconds: 5,331 multiplies;
- with KNOWN and MIRROR to the end: 9,712 multiplies, 18 seconds, and the finished picture is the plain model's dot for dot;
- bands; SEAHORSE at high detail and LIMIT 8; pause; RESET; the text;
- every frame 262 lines, no read or write out of bounds.

## Not yet

The other four shortcuts in the plan:

- **Boxes**: work out a box's edge, and fill it without working out its middle if the whole edge agrees. The biggest saving of all, and the one that can be wrong.
- **Coarse first**: a rough picture in seconds that sharpens as you watch. DETAIL gives the two ends of that, as two pictures.
- **Stuck in a loop**, for dots inside the set that KNOWN misses, which is all of them in the zoomed views.
- **Draft**, in 8-bit numbers.

And:

- **A box to zoom with**, in place of four fixed views. The zoomed views are slow: SEAHORSE at LOW and LIMIT 16 is 69,944 multiplies, over two minutes.
- **Julia sets.**
- Sound.
