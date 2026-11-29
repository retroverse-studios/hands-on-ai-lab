# Dividing line: room specification

**Status, 2026-11-29:** built, in early build 0.5. The room `03-lab-plan.md` planned as One neuron, renamed (see The name, below), on the Decision tree's four sets of points so the two rooms can be played against each other. The model is `sims/neuron_model.py`.

## The one thing it teaches

**One neuron is a straight line that parts two kinds of point, and it learns by being nudged.** It is shown a point. If the point is on the wrong side, the line moves a little towards getting it right. Nothing else happens. That is Rosenblatt's perceptron rule of 1958, and it is enough for anything one line can part and useless for anything it cannot.

## The "wait, what?" moment

> Set SET to SLOPE and AUTO to YES. The line starts level, with 9 points wrong. A white dot lands on a point it has wrong, the line swings, and the count changes. After ten nudges it says LEARNED, WRONG 0, and the line lies along the slant. Next door, the Decision tree took 17 questions to part the same 32 points. Now set SET to ICED. The line swings and swings and never settles. After 80 nudges BEST is still 10. Take the stick and try it yourself with TILT and SLIDE: of the 1,056 lines the knobs can make, the best has 8 wrong. Next door, the tree gets all 32 with three questions.

Neither room wins. The tree is clumsy on a slant and the neuron is helpless on the drinks pattern, and they are looking at the same points.

## The name

Michael, 2026-11-29: "'One neuron' I think will confuse people. It looks more like linear regression, which is confusing, but 'neuron' feels like a neural network or something."

Both halves are fair. A line among points looks like a line of best fit, and this is the opposite job: the line runs between the points, not through them. And "neuron" promises a network, which is Iced or hot. So the room is named for what the player sees. The help page says which side each kind belongs on. The word neuron stays in this document, in the source and on the landing page's card, since that is what the line is.

Best fit is built (`best-fit.md`), and its document has a table setting the two rooms side by side. Its help page begins A LINE THROUGH POINTS; this one's says the line parts pluses from boxes.

## The screen

![The line as it starts](../../assets/neuron-start.png) ![SLOPE, half learned](../../assets/neuron-mid.png)
![SLOPE, learned](../../assets/neuron-slope.png) ![ICED, never learned](../../assets/neuron-iced.png)

- **The picture**, rows 0 to 53. The Decision tree's points: a plus for one kind, a small box for the other. The line is solid. Boxes belong below it or to one side, pluses on the other.
- **The cursor**, a white dot, on the point that caused the last nudge.
- **Line 1:** `NUDGES  10  WRONG  0`. WRONG is how many of the 32 are on the wrong side of the line as drawn.
- **Line 2:** `FIRE: NUDGE`, `LEARNING` or `LEARNED`, and `BEST  0`, the fewest wrong there have been.
- **The knob line:** `< TILT        8 > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | Show it points, from where it left off, until one is wrong, and nudge the line for that one. A whole round of 32 with none wrong and it says LEARNED |
| Left, right | Choose a knob |
| Up, down | Change it. Held on TILT or SLIDE, the line keeps moving |
| Reset | The line as TILT and SLIDE have it, and nothing learned |
| Select | Back to the menu |

Knobs: **SET** CLUMPS, SLOPE, ICED or NOISY. **TILT** 0 to 31, the line's direction, and it goes right round: 16 steps on is the same line with the sides swapped. **SLIDE** -16 to 16, the line moved across itself. **AUTO** no or yes.

TILT and SLIDE place the line by hand and throw away what was learned. Learning then starts from that line. The room opens at TILT 8, SLIDE 0: level, across the middle.

## The arithmetic

- A point's two inputs are its column less 48 and its row less 26. There are three weights: one for each input and a constant.
- **The sum** is the first weight times the first input, plus the second times the second, plus the constant. Above 0 the neuron says box. At 0 or below it says plus.
- **A nudge**, for a point it has wrong: if the point is a box, add its two inputs to the two weights and 64 to the constant. If it is a plus, take them away.
- **TILT** k sets the two weights to 32 times the cosine and sine of k / 32 of a turn, rounded. **SLIDE** s sets the constant to 128 × s.
- Every number is 16 bits, signed. From 384 starting lines and up to 600 nudges each, the largest sum met is under 11,197, so nothing overflows.
- The multiply is shift and add, written for this room: a 16-bit weight times an input under 64 in size.

**Drawing the line** takes no division. The walk starts at the top of column 0 with the sum there. In each column it steps down while the sum is below 0, or up while the row above is not, adding or taking away the second weight for each row. It puts a dot where it comes to rest and at every row it passed, so a steep line has no gaps. Then it adds the first weight and moves on a column. The weights are turned over first, if need be, so that the sum always grows downwards.

## Work in a frame

After a nudge the jobs run in this order, each cut into units that fit the time left: rub out the old line by walking it again; work out the new one; draw it; draw the 32 points again, since the rubbing out may have cut them; count the wrong ones. The longest units measured, in cycles: seven steps of the walk 1,374; a point drawn 1,183; a point shown, with a nudge 1,086; a point counted 593; the new line worked out 752.

By AUTO it makes about 3.2 nudges a second.

## How it fits

- **Memory:** 43 of the 86 bytes a room has.
- **The points:** a second copy of the Decision tree's four sets, 64 bytes each, in this room's slice. The fresh points are left out: this room does not use them.
- **The strings** are in the shared data slice, and eight of them are the Decision tree's.
- The room's 2K slice has 311 bytes left.

## Must reproduce

`tests/test_neuron.py` nudges the room by joystick, and after every nudge compares the three weights, the place in the round, the four counts and every dot of the picture with the model:

- CLUMPS learned in 3 nudges, SLOPE in 10;
- the line placed by hand, a push at a time and with the stick held, then SLOPE learned from there in 23;
- ICED by AUTO for 1,500 frames: 80 nudges, not learned, best 10 wrong; RESET; the text;
- every frame 262 lines, no read or write out of bounds.

## Not yet

- **The Perceptron's second mode** from AI Toys: three inputs, three weights, a threshold, and APPROVED or REJECTED.
- **Placing your own points**, as in the two rooms beside it.
- **Keeping the best line.** On NOISY the line never settles, and the room shows BEST as a number only. A knob to stop on the best line would show the fix that people came up with.
- Sound: a nudge wants a click.
