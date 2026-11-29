# Best fit: room specification

**Status, 2026-11-29:** built, after early build 0.5. From AI Toys' [Best Fit](https://aitoys.borck.education/best-fit/), with its eighteen points. The plan called it Squares. The model is `sims/bestfit_model.py`.

## The one thing it teaches

**"Best fit" has a plain, exact meaning: the line whose squared misses add up to the least.** Draw the squares and the definition becomes something you can see. The level line through the middle of the points looks sensible and carries enormous squares at both ends. The machine's line looks no better to the eye, and nothing beats it.

## The "wait, what?" moment

> The room opens on a level line at the mean score, with a square on every point it misses. YOURS 2014, BEST 108. The squares at the two ends are as big as the cloud of points. Push the stick down and the left end of the line drops; the squares on the left shrink and the number falls. Work both ends until YOURS reads 108, the same as BEST. Press fire: the machine's own line appears, dotted, on top of yours. Now try to do better. Every move makes the number rise.

The level line carries nineteen times the area of the best one. Of the 3,721 lines the two ends can make, exactly one reaches 108, and it is the machine's.

## How this differs from Dividing line

The two rooms both have points and a line, and they are opposite jobs.

| | Dividing line | Best fit |
|---|---|---|
| The points | Two kinds | One kind |
| The line | Goes between them | Goes through them |
| It is judged by | How many points are on the wrong side | How far the points are from it, squared |
| What it is for | Sorting: which kind is this? | Predicting: how much, given this? |
| How the machine finds it | A nudge for each mistake, and it may never settle | One sum, worked out once, and it is exact |

## The screen

![The level line it opens on](../../assets/bestfit-flat.png) ![Matched](../../assets/bestfit-matched.png)
![The machine's line shown, and the player's a little off](../../assets/bestfit-machine.png)

- **The picture**, rows 0 to 63. Across is hours of study, 0 to 10; up is the score, 30 to 90, a row for each point of score. The eighteen points are plus signs. The player's line is solid and the machine's dotted.
- **The squares.** One upright edge of a point's square runs from the point to the line, and the square lies to the right of it, or to the left if it would leave the picture. A dot on this screen is close to square, so a miss of ten points of score is a square ten dots each way.
- **The status line:** `YOURS  2014 BEST    108`: the squares' total area for each line, in points of score squared.
- **The knob line:** `< LEFT        59 > FIRE`: which end the stick moves, and its height in score.

## Controls

| Control | What it does |
|---|---|
| Up, down | Move the chosen end a point of score. Held, it goes on moving, about ten points a second |
| Left, right | Choose the other end |
| Fire | Show or hide the machine's line |
| Reset | The level line again, and the machine's line hidden |
| Select | Back to the menu |

While the line is moving the squares are not drawn, only the line and the number. A third of a second after the stick is let go, they come back.

## The arithmetic

All whole numbers. Across, a point is in half hours, h. The line's ends are at 0 and 20 half hours, at heights L and R.

- **A miss**, in twentieths of a point of score: 20 × (score − L) − (R − L) × h. It is exact, since the line's height at h is L + (R − L) × h / 20.
- **A square's side** in dots: (miss + 10) / 20, the miss as a size.
- **The area shown:** the misses squared, added up, plus 200, over 400.

**The machine's line** is worked out on the console when the room opens, by the closed form. With n = 18:

- sxx = n × the sum of h × h − the sum of h, squared; sxy = n × the sum of h × score − the sum of h × the sum of scores.
- Its height at 0 is (the sum of scores × sxx − sxy × the sum of h) / (n × sxx), and at 20 half hours that with 20 × n × sxy more on top. Each division is to the nearest.
- That gives 38 and 78. Its area is then added up exactly as the player's is, and comes to 108.

The true best line has ends at 38.28 and 77.95 and an area of 107.6. Rounded to whole points of score it is a line the player can set, and its area to the nearest whole number is the same.

## Work in a frame

Jobs cut into units that fit the time left. The longest measured, in cycles: a step of the machine's sums 2,808; a line of text with a number 2,597; the division for the area 2,401; two points drawn 1,497; eight dots of a square 1,446; eight steps of a line 1,310; one point's miss, squared and added 1,221.

From fire on the help page to the first picture with its squares is 62 frames, which includes the machine's line. With the stick held the line moves 20 points in 120 frames. The squares are back 43 frames after it is let go.

## How it fits

- **Memory:** 77 of the 86 bytes a room has.
- **The room's slice** has 70 bytes left. The first build was over, with a second way of working out the machine's area by formula. Adding its squares up like the player's does the job in less, and is the number the player can match.

## Must reproduce

`tests/test_bestfit.py` drives the room by joystick:

- the machine's line as the cartridge works it out: its four sums, sxx and sxy, its two ends and its area, all the model's;
- for every line set, the area is the model's and the picture is the model's dot for dot: the level line; an end moved a push at a time, without squares and then with; both ends moved with the stick held to the machine's line, where the two areas are equal; the machine's line shown and hidden; an end at its limit; RESET;
- the text; every frame 262 lines, no read or write out of bounds.

## Not yet

- **Your own points**, and one point you can drag away to see the line follow it. K-Means Stepper has the placing.
- **How much worse**, as the toy shows it: the player's area over the machine's as a percentage.
- **A word when the two match.** The equal numbers say it; the toy says it in green.
- Sound.
