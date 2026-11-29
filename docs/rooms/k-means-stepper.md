# K-Means Stepper: room specification

**Status, 2026-11-29:** built in early build 0.4; rebuilt after 0.5 with more sets, centres and points the player can place, a mark for each group, and tracks. From AI Toys' [K-Means Stepper](https://aitoys.borck.education/k-means-stepper/). Its first set and its starts are the toy's own, so a class that played the web toy meets the same data here. The model is `sims/kmeans_model.py`.

## The one thing it teaches

**The clusters are not in the data.** K-means always converges and always sounds certain. Which grouping it hands you depends on choices a person made first: how many groups, and where the search started.

## The "wait, what?" moments

> SET is TOY, K is 3 and START is A. Press fire: every point takes the mark of its nearest centre, a plus, a box or a cross. Fire again: each centre moves to the middle of its points and leaves a dotted track behind it. After five presses it says CONVERGED, DIST 6.15, and the clump in the middle wears the left group's mark. Now set START to B and do it again. CONVERGED, DIST 6.27, and the clump wears the right group's. Ten of the sixty points changed sides. The machine is as sure of one answer as of the other.

> Set SET to FOUR: four clumps a child could circle. With K at 4, start B finds them. Starts A and C converge just as firmly with two clumps sharing a centre and one clump split in two.

> Set SET to BANDS and K to 2: two long bands, one above the other. From every start it cuts them down the middle, left from right, and puts about half of each band in the wrong group. Now set START to OWN and drop one centre in each band. It keeps the bands. The answer it could not find was there all along; it depended on where you started it.

Then make your own: SET to OWN, and place the points yourself.

The toy's figures for the first are 6.18 and 6.26. The cartridge's differ a little because it works in whole numbers. The groups are the toy's exactly: 28, 20 and 12 from A; 18, 30 and 12 from B; 10 points apart.

## The screen

![After the first assign](../../assets/kmeans-assign.png) ![TOY, converged from start A](../../assets/kmeans-converged.png)
![BANDS, cut the wrong way](../../assets/kmeans-bands.png) ![Placing a centre](../../assets/kmeans-place.png)

- **The picture**, rows 0 to 63. A point in no group yet is a dot. Once assigned it is its group's mark, three dots across: a plus, a box, a cross, a bar or a post. Each centre is an X five dots across, and a dotted line joins each place it has been to the next.
- **The status line:** `60 POINTS` at first; then `MOVED 10   DIST  6.15`; then `CONVERGED`.
- **The knob line:** `< K            3 > FIRE`. While the player is placing, it says what the controls do instead.

One colour is all this picture has. The console can change colour from one scanline to the next but not from dot to dot along a line, so a group cannot have a colour. It has a shape.

Michael, 2026-11-29, on being offered marks and spokes together: "different dot, plus, box works, save drawing a line from the centre to each point, so we see the centre and the clusters." The spokes of build 0.4 are gone.

## Controls

| Control | What it does |
|---|---|
| Fire | The next step: assign, then move, turn about. Nothing once converged |
| Left, right | Choose a knob |
| Up, down | Change it. All but AUTO begin again |
| Reset | Begin again with these points and starts |
| Select | Back to the menu |

Knobs: **SET** TOY, TWO, THREE, FOUR, BANDS or OWN. **K** 2 to 5, starting at 3. **START** A, B, C, the toy's fixed starts for each K, or OWN. **AUTO** no or yes: with yes it steps by itself to convergence.

**START at OWN: place the centres.** A white cursor comes on where the first centre last started. The stick moves it; held, it repeats. Fire drops the centre there and the cursor goes to the next. After the last, the stepper is back. Changing K with START at OWN places them all again.

**SET at OWN: place the points.** The picture empties. The stick moves the cursor and a tap of fire drops a point, up to 60. Fire held still for two thirds of a second ends the placing. Choosing another set throws the points away.

While placing, RESET starts the placing again.

No delay is added anywhere. An assign takes a little over a second and a move under half a second, so with AUTO on the steps are easy to follow.

## The sets

All but OWN are 60 points, made in `sims/kmeans_model.py` from fixed seeds.

| Set | What it is | What happens |
|---|---|---|
| **TOY** | The toy's: three clumps and a small one between two of them | At K 3, starts A and B disagree on 10 points |
| **TWO** | Two clumps | At K 2, found from every start |
| **THREE** | Three clumps | At K 3, found from A and B. From C, 29 points are in the wrong group |
| **FOUR** | Four clumps | At K 4, found from B only. From A, 17 points are wrong; from C, 18 |
| **BANDS** | Two long bands, one above the other | At K 2 it cuts across them from every start: 26, 26 and 28 points in the wrong band |
| **OWN** | Up to 60 points the player places | |

## The arithmetic

- A place is two whole numbers from 0 to 252, a quarter of a dot on a grid of 63, the same both ways so that distance means the same across and down. It is drawn at column × 3 / 8 and row / 4. A point or centre placed with the cursor takes the lowest place that is drawn in the cursor's column, and four times its row.
- **Assign:** each point goes to the centre with the least (x − cx)² + (y − cy)², the squares from the lab's multiply. A tie goes to the earlier centre.
- **The distance shown** is the sum, over the points, of the square root of that, to the nearest whole number, by a root worked out a bit at a time. Times 102 / 256 it is hundredths of the toy's unit.
- **Move:** each centre goes to the sum of its points divided by how many, rounded down. A centre with no points stays.
- **Converged** when an assign changes no point.
- **A track** holds sixteen places. No set and start needs more than twelve assigns. If the player's own data did, the track's last piece would be redrawn.

## Work in a frame

A step is a job made of units. An assign clears the picture, draws the tracks and the centres, and then for each point: its nearest centre (2,176 cycles at K 5), its root and its group (1,637), and its mark (1,358). A move is eight units of adding and one of dividing for each centre, then the picture drawn again.

Measured from fire to rest, in frames: an assign 65 to 69, a move 27 to 31.

## How it fits

This is the first room that does not fit the console's memory or one slice of ROM, and the first to use what was added for it.

- **The points, their groups and the tracks are in the cartridge's RAM**, a second 1K bank beside the picture's. The room's code cannot see RAM directly, so two short routines in the fixed slice read and write a byte of it. The 3E cartridge always had this memory; no chip was added.
- **The sets are in a slice of their own**, read a byte at a time by a third short routine, and copied to RAM when a set is chosen.
- **The room is two slices of code.** The first steps and draws. The second has the text and the placing, and is called through a short routine in the fixed slice. It cannot call back, so it leaves a note when it wants a fresh start.
- Memory: 66 of the 86 bytes a room has. The first slice has 214 bytes left, the second 1,140, the fixed slice 101.

## Must reproduce

`tests/test_kmeans.py` steps the room by joystick and after every step compares the points, the centres, every point's group, the total, the counts and every dot of the picture with the model:

- TOY at K 3 from A, and from B, to convergence, a step at a time; the two converged answers on the cartridge disagree on 10 of 60 points;
- THREE, FOUR and BANDS from start C by AUTO;
- two centres placed with the stick, one in each band, and BANDS stepped from there: no point in the wrong band;
- nine points placed with the stick, and stepped; RESET; the text;
- every frame 262 lines, no read or write out of bounds.

## Not yet

- **Marks run together in a tight clump.** A clump of boxes is a blob. The groups can still be told apart by texture, but not point by point.
- **Taking a point back**, and adding to a set that is not your own.
- **The centre sliding** to its new place, where now it jumps and leaves a track.
- Sound.
