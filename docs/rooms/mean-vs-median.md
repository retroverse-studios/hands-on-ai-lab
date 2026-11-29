# Mean vs median: room specification

**Status, 2026-11-29:** built, after early build 0.5. From AI Toys' [Mean vs Median](https://aitoys.borck.education/mean-median/), with its twenty wages. The model is `sims/meanmedian_model.py`.

## The one thing it teaches

**The mean and the median answer different questions, and one extreme value can pull the mean away from every real person.** The mean shares the total equally. The median points at the person in the middle. "Average pay rose" means nothing until you know which average moved, and whose money moved it.

## The "wait, what?" moment

> Twenty marks along a line are the staff's wages, from 38 to 160 thousand. The owner is off the right of the picture at 260. MEAN 83, MEDIAN 65. Hold the stick right. The owner's pay runs up to 2,000, and the dotted line, the mean, walks to the right across the staff until it stands beyond the last of them. MEAN 166. ABOVE THE MEAN 1 OF 21. The solid line, the median, has not moved a dot. The "average wage" in this building is now more than anyone who works there is paid.

Press fire for the wider view, to 2,000 across: the staff are a heap in the first few columns and the owner is a box far to the right. That is the same picture drawn to the owner's scale.

A second beat: hold the stick left to 40. The median does move, from 65 to 62. A very low value pulls it as a very high one does not, but only by a place.

## The screen

![As it opens](../../assets/meanmedian-start.png) ![The owner at 2,000](../../assets/meanmedian-top.png)
![The wider axis](../../assets/meanmedian-wide.png)

- **The staff**, a mark three dots tall each, heaped where two share a column.
- **The owner**, a box under the line of staff, or an arrow at the right edge when the pay is off the picture.
- **The median**, a solid upright line. **The mean**, a dotted one.
- **Three lines of text:**

```
MEAN    83  MEDIAN  65
ABOVE THE MEAN   7 OF 21
OWNER  260  AXIS   200
```

Pay is in thousands of dollars. AXIS is what the picture's full width stands for: 200 or 2,000.

## Controls

| Control | What it does |
|---|---|
| Left, right | The owner's pay, 5 a push, from 40 to 2,000. Held, it goes on, after a while by 25 and then by 100. Bottom to top takes about four seconds |
| Fire | The other axis |
| Reset | The owner's pay back to 260 |
| Select | Back to the menu |

No knob line: the stick is the owner's pay.

## The arithmetic

All whole numbers, worked out again each time the pay changes.

- **The sum** is the twenty wages and the owner's, added up.
- **The mean** is (the sum + 10) / 21, which rounds to the nearest thousand.
- **The median** is the eleventh of the 21 in order. The console counts how many wages are below the owner's: more than ten, and the eleventh wage, 65, is the middle one; fewer than ten, and the tenth, 62, is; exactly ten, and the owner is.
- **Above the mean** counts those whose pay times 21 is more than the sum, so the mean is compared exactly and not as rounded.
- **A column** is pay × 123 / 256 on the near axis, and pay × 3 / 64 on the wide one.

The toy's table, which the model reproduces:

| Owner's pay | Mean | Median | Above the mean, of 21 |
|---|---|---|---|
| 40 | 73 | 62 | 7 |
| 260 | 83 | 65 | 7 |
| 500 | 95 | 65 | 5 |
| 1,000 | 118 | 65 | 3 |
| 2,000 | 166 | 65 | 1 |

From 1,875 on, only the owner is above the mean.

## Work in a frame

When the pay changes, nothing is cleared. The numbers are worked out; the two lines and the owner's mark are rubbed out where they were; the staff are drawn again, since the rubbing out may have cut them; and the mark and the lines are drawn where they now are. Fifteen steps, the longest 2,348 cycles: sixteen dots of a line, or four of the staff. Changing the axis clears the picture first.

## How it fits

- **Memory:** 34 of the 86 bytes a room has.
- **The room's slice** has about 800 bytes left.

## Must reproduce

`tests/test_meanmedian.py` drives the room by joystick. For every pay it sets, the sum, the mean, the median and the count above the mean are the model's, the three lines of text read them, and the picture is the model's dot for dot:

- as it opens; a push each way; the stick held to the top, where the mean is 166 and one of 21 is above it;
- both axes, at the top and at the bottom of the range, where the median is 62;
- the owner at 60, 65 and 70, either side of being the middle one; RESET;
- every frame 262 lines, no read or write out of bounds.

## Not yet

- **How far each has moved** since the room opened, which the toy shows as two counters.
- **The middle person picked out** from the rest of the staff.
- **Your own wages.** K-Means Stepper has the placing.
- Sound.
