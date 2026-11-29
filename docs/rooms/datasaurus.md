# Datasaurus: room specification

**Status, 2026-11-29:** built, after early build 0.5. From AI Toys' [Datasaurus](https://aitoys.borck.education/datasaurus/), with its figures. The model is `sims/datasaurus_model.py`.

Michael, 2026-11-29: "Is it worth adding the datasaurus dozen set in a different room?"

## The one thing it teaches

**A summary does not tell you the shape of the data.** Thirteen sets of points share their means, their spreads and their correlation to one decimal place, and one is a dinosaur, one a star, one a pair of rings. Anything that keeps only the summary, a table in a report or a number on a dashboard, cannot tell them apart.

## The "wait, what?" moment

> The room opens on the dinosaur. Its 142 dots arrive one at a time as the console adds them up, and then five numbers appear: MEAN X 54.3, Y 47.8, SD X 16.8, Y 26.9, R -0.1. Push the stick right. The numbers go blank, a star draws itself, and the same five numbers come back. Again: a circle, and the same numbers. They are not printed from a list. The console adds up every set from nothing, and reaches the same answer thirteen times.

The blanking matters. If the numbers stayed on screen while the picture changed, nobody could know they had been worked out again.

## The screen

![The dinosaur](../../assets/datasaurus-dino.png) ![The star](../../assets/datasaurus-star.png)
![The bullseye](../../assets/datasaurus-bullseye.png) ![The X](../../assets/datasaurus-x.png)

- **The picture**, rows 0 to 54: a dot for each point. Several points can share a dot; DOTS, which is nine heaps, lights only 34.
- **Three lines of numbers:**

```
MEAN X 54.3    Y 47.8
SD   X 16.8    Y 26.9
< DINOSAUR  > R  -0.1
```

MEAN is the mean, SD the spread (the sample standard deviation), R the correlation between x and y.

## Controls

| Control | What it does |
|---|---|
| Right, or fire | The next set |
| Left | The set before |
| Reset | Back to the dinosaur |
| Select | Back to the menu |

The list goes round at both ends. The sets, in order: DINOSAUR, STAR, CIRCLE, BULLSEYE, X SHAPE, AWAY, DOTS, H LINES, V LINES, HIGH LINES, WIDE LINES, SLANT UP, SLANT DOWN.

There are no knobs. The hand on the stick chooses what to look at; the lesson is that the numbers do not follow.

## The figures

The Datasaurus Dozen: Justin Matejka and George Fitzmaurice, Autodesk Research, "Same Stats, Different Graphs", 2017, after Alberto Cairo's Datasaurus. `data/datasaurus.txt` holds them as AI Toys embeds them, to two decimal places, written as whole hundredths. Nothing was rounded further or adjusted: each coordinate takes two bytes of ROM so that the cartridge adds up the same figures the web toy does.

That costs five slices of ROM for 7,384 bytes. One byte a coordinate would have fitted in two. A trial on these figures showed the spreads then coming out 16.7 or 16.8, and 26.9 or 27.0, from set to set, and the room would have had to nudge the data to make its point.

## The arithmetic

All whole numbers. With n = 142, x and y in hundredths, and every division rounding down:

- **The sums**, as each point is added: of x and of y, 24 bits each; of x × x, y × y and x × y, 40 bits each. The products come from the lab's multiply, a byte of one number at a time.
- **A mean**, in tenths: (sum + 710) / 142 / 10. Adding 710 first rounds to the nearest tenth.
- **q**, the sum of squares about the mean: sum of squares − sum × sum / 142.
- **A spread**, in tenths: (√(q / 141) + 5) / 10.
- **The correlation**, in tenths: with c = sum of x × y − sum of x × sum of y / 142 and d = √qx × √qy, it is (10 × |c| + d / 2) / d, and takes c's sign.

The largest number met is under 2 to the 40th, and the working number is 48 bits. Three routines do the heavy part: a multiply of two 24-bit numbers, a divide of 48 bits by one byte, and a square root of 32 bits found a bit at a time.

The dot for a point is at column x × 39 / 4096 and row 54 − y × 22 / 4096.

## Work in a frame

Three jobs, cut into units that fit the time left: clear the picture, twelve units; add a point and draw it, 142 units of up to 2,160 cycles; then twenty steps of working out, the longest 3,037 cycles, which is a divide or a square root with a little round it.

A set takes 68 to 82 frames from the push of the stick to the last number: about a second and a quarter.

## How it fits

- **Memory:** 85 of the 86 bytes a room has. The five sums are 21 bytes, the three sums about the mean 15, the working number and its helpers 17.
- **The figures** are in five slices of their own, three sets a slice, read a byte at a time through `FarRd` in the fixed slice.
- **The room's slice** has 602 bytes left.

## Must reproduce

`tests/test_datasaurus.py` goes through all thirteen sets by joystick. For each: the five sums equal the model's to the last bit, the five numbers are the model's, the three lines of text read them, and the picture is the model's dot for dot.

- the numbers are blank while a set is added up;
- right and fire both go on a set, left goes back, the list goes round at both ends, RESET returns to the dinosaur;
- every frame 262 lines, no read or write out of bounds.

## Not yet

- **All thirteen at once**, the web toy's last move. The screen has room for one.
- **Your own points**, with the numbers moving as you place them. K-Means Stepper has the placing; this room would need the sums kept up as points come and go.
- **Two decimal places.** At two the sets differ in the last digit, as the toy's document says: the mean of x is 54.26 for some and 54.27 for others. One place is where they agree, and it is what the toy shows.
- Sound.

## To check before a wider release

The terms the Datasaurus Dozen is offered under. AI Toys already publishes the same figures, and the set is widely copied, but Autodesk's terms have not been read for this project. `sources.md` lists it as unchecked.
