# K-Means Stepper: room specification

**Status, 2026-11-29:** built, in early build 0.4. From AI Toys' [K-Means Stepper](https://aitoys.borck.education/k-means-stepper/), with the toy's own 60 points and its starts, so a class that played the web toy meets the same data here. The model is `sims/kmeans_model.py`.

## The one thing it teaches

**The clusters are not in the data.** K-means always converges and always sounds certain. Which grouping it hands you depends on choices a person made first: how many groups, and where the search started.

## The "wait, what?" moment

> K is 3 and START is A. Press fire: every point throws a line to its nearest centre. Fire again: each centre moves to the middle of its points. After five presses it says CONVERGED, DIST 6.15, and the clump in the middle belongs to the group on the left. Now set START to B and do it again. CONVERGED, DIST 6.27, and the clump belongs to the group on the right. Ten of the sixty points changed sides. The machine is as sure of one answer as of the other.

A second beat: set K to 5. It splits one tight clump into two "groups" and converges with the same confidence. Nothing on screen says "too many".

The toy's figures are 6.18 and 6.26. The cartridge's differ a little because it works in whole numbers. The groups are the toy's exactly: 28, 20 and 12 from A; 18, 30 and 12 from B; 10 points apart.

## The screen

- **The picture**, rows 0 to 63. A dot for each point. Each centre is an X five dots across. After an assign, a line from every point to its centre, since one colour cannot show groups any other way.
- **The status line:** `60 POINTS` at first; then `MOVED 10   DIST  6.15`; then `CONVERGED`.
- **The knob line:** `< K          3 > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | The next step: assign, then move, turn about. Nothing once converged |
| Left, right | Choose a knob |
| Up, down | Change it. K and START begin again |
| Reset | Begin again with this K and START |
| Select | Back to the menu |

Knobs: **K** 2 to 5, starting at 3. **START** A, B or C, the toy's fixed starts for each K. **AUTO** no or yes: with yes it steps by itself to convergence.

This room has no run and pause: it is a stepper, and fire steps it.

## The arithmetic

- A place is two whole numbers from 0 to 252, a quarter of a dot on a grid of 63, the same both ways so that distance means the same across and down. It is drawn at column × 3 / 8 and row / 4.
- **Assign:** each point goes to the centre with the least (x − cx)² + (y − cy)², the squares from the lab's multiply. A tie goes to the earlier centre.
- **The distance shown** is the sum, over the points, of the square root of that, to the nearest whole number, by a root worked out a bit at a time. Times 102 / 256 it is hundredths of the toy's unit.
- **Move:** each centre goes to the sum of its points divided by how many, rounded down. A centre with no points stays.
- **Converged** when an assign changes no point.
- Each point's group is half a byte, so 60 groups fit in 30 bytes.

## Work in a frame

A step is a job made of units: for each point, its nearest centre (up to 1,991 cycles at K 5), then its root, its group and its line set up (1,811), then the line, eight dots a unit (1,574). A move is four units of adding and one of dividing for each centre. An assign takes about a second.

## Must reproduce

`tests/test_kmeans.py` steps the room by joystick and after every step compares the centres, every point's group, the total, the counts and every dot of the picture with the model:

- K 3 from A, and from B, to convergence, a step at a time;
- the two converged answers on the cartridge disagree on 10 of 60 points;
- K 5 from B and K 2 from C by AUTO; RESET;
- every frame 262 lines, no read or write out of bounds.

## Not yet

Placing your own points, which `03-lab-plan.md` listed. The 60 points are in ROM and the room's memory is full: it needs the cartridge's RAM, and a way for a room to keep data there.
