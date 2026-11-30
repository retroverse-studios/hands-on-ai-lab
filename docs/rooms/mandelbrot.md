# Mandelbrot: room specification

**Status, 2026-11-29:** built, after early build 0.5, with two of the six shortcuts planned in `06-more-rooms.md`. The model is `sims/mandel_model.py`. **2026-11-30:** zooming added, as Michael asked: "For the manadlebrot room, can we zoom in on section?", then "Fir cleare the screen and draw abot, no box".

## The one thing it teaches

**A smarter search beats a faster machine.** The Mandelbrot set is drawn by asking the same question of every dot, and the question is expensive. Two shortcuts answer it for most of the dots without asking. The picture is the same, dot for dot, and the count of multiplies on the screen is a third of what it was.

It is also the plainest answer to "can a 6507 do that?": yes, with whole numbers, and no floating point anywhere.

## The "wait, what?" moment

> The room starts drawing the whole set, a block at a time from the top. A minute later it is done: MULTS 31634, SECS 59. Now hold fire to pause, set KNOWN to YES and MIRROR to YES, and tap fire to watch it draw again. The same picture, the same dots. MULTS 9712, SECS 18. Nothing about the console changed between the two.

Then move the dot to the edge of the set and tap fire. The screen clears and the set is drawn again, twice as close, around the dot. Seven taps go 128 times closer, where a dot is one 4096th from the next: the smallest step the console's numbers have, and as far as it can go. On the way in the picture fills up with lit dots. They are not in the set: near its edge a dot takes more tries to get away than LIMIT allows, so the deeper you go, the higher LIMIT must be.

Then set DETAIL to HIGH for the picture with four times the dots, which the shortcuts bring in at 72 seconds where plain would take four minutes. And SHADE to BAND, for the stripes outside the set.

## The screen

![Rough, plain, a minute's work](../../assets/mandel-rough.png) ![High detail, with both shortcuts](../../assets/mandel-fine.png)
![Bands](../../assets/mandel-bands.png)
![The whole set with the dot on its neck, and one tap of fire later](../../assets/mandel-zoom.png)

- **The picture**, rows 0 to 63, drawn from the top as it is worked out.
- **The dot**, the kit's cursor: where the next zoom is centred.
- **The status line:** `MULTS  31634 SECS  59`: multiplies done so far, and seconds on the clock. Both stop when the picture is finished.
- **The knob line:** `< KNOWN       YES > FIRE`.

## Controls

| | Drawing, or finished | Paused |
|---|---|---|
| Fire, a tap | Zoom: the screen clears and the picture is drawn twice as close, centred on the dot, which goes back to the middle | Go on |
| Fire, held two thirds of a second | Pause | |
| Stick | Move the dot, a dot a frame | Left, right: choose a knob. Up, down: change it. The picture starts again, still paused |
| Reset | Back to the view VIEW has, not zoomed | The same |
| Select | Back to the menu | Back to the menu |

Tap to act on the dot, hold to pause: the same as Life, where a tap acts on the cell under the cursor and holding fire runs.

Knobs:

| Knob | Values | Starts at |
|---|---|---|
| VIEW | WHOLE, SEAHORSE, ELEPHANT, MINI. Zoomed, it shows ZOOM and how many times; up or down goes back out to the view, and the next press changes it | WHOLE |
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

## Zooming

A view is four numbers: the first dot's place across and up, and the step from a dot to the next across and down. The four fixed views are four such. A zoom, on the dot at column c and row r:

- the dot's place is x0 + c × step across, and y0 + r × step down (the dot itself, as at high detail, even at low);
- the step across halves, and the step down becomes 37/32 of it, rounded, so a dot keeps its shape. From WHOLE that is 128, 64, 32, 16, 8, 4, 2, 1 across and 148, 74, 37, 19, 9, 5, 2, 1 down;
- the new first dot is 48 steps left of the dot and 32 up, so the dot is in the middle.

At a step of 1 it can get no closer, and a tap only moves the view to the dot. Seven zooms from WHOLE, three from SEAHORSE or ELEPHANT, two from MINI. Every view's corners fit in 16 bits. MIRROR is used where the view is the same above and below the middle line, which is where 2 × y0 = −63 × the step down; after a zoom it almost never is.

Zoomed views are slow, and KNOWN does little for them: from WHOLE at low detail and LIMIT 16, the model's eight zooms into the seahorse valley take 57,635 multiplies at the first and 73,728 at the seventh, two minutes or more each.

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

- **Memory:** 65 of the 86 bytes a room has: 10 more for the view, the zoom, the dot and fire's hold.
- **The room's slice** has 131 bytes left, after zooming took about 370.
- **Its help page** is drawn by the room itself from the shared strings slice. The slice the kit reads help pages from is full.

## Must reproduce

`tests/test_mandel.py` drives the room by joystick and, on every frame, compares the picture so far with the model's, and between dots the count of multiplies:

- the whole set, plain, for ten seconds: 5,331 multiplies;
- with KNOWN and MIRROR to the end: 9,712 multiplies, 18 seconds, and the finished picture is the plain model's dot for dot;
- fire held pauses without zooming, knobs turned while paused leave it paused, and a tap goes on without zooming;
- eight taps on the model's path into the seahorse valley: each view is the model's, the cursor goes back to the middle, the eighth only moves; ten seconds of the seventh zoom's picture; the knob line `< VIEW ZOOM    7 > FIRE`; up on VIEW back to the whole set;
- bands; SEAHORSE at high detail and LIMIT 8, then zoomed once; RESET back to SEAHORSE, not zoomed; the text;
- every frame 262 lines, no read or write out of bounds.

## Not yet

The other four shortcuts in the plan:

- **Boxes**: work out a box's edge, and fill it without working out its middle if the whole edge agrees. The biggest saving of all, and the one that can be wrong.
- **Coarse first**: a rough picture in seconds that sharpens as you watch. DETAIL gives the two ends of that, as two pictures.
- **Stuck in a loop**, for dots inside the set that KNOWN misses, which is all of them in the zoomed views.
- **Draft**, in 8-bit numbers.

And:

- **Zooming out** a step at a time. RESET goes all the way out.
- **LIMIT that follows the zoom.** LIMIT goes to 32; deep zooms want more. Stuck in a loop would make a higher LIMIT affordable.
- **Julia sets.**
- Sound.
