# Life: room specification

**Status, 2026-11-29:** built, after early build 0.5. Conway's Game of Life at the picture's full width, with seeds to start from and a cursor to draw your own. The model is `sims/life_model.py`.

Michael, 2026-11-29: "Add the simple high res version of game of life (well, same resolution as the current games appear), have some starting seed and allow seeding using joystick."

## The one thing it teaches

**Nobody wrote what you are watching.** The whole program is one rule about a cell and the eight cells round it. Gliders that walk, a gun that fires them, five cells that take 1,103 generations to settle: none of it is in the rule. It is the plainest case there is of a simple rule and a lifelike result, and the reason the theme has that name.

## The "wait, what?" moment

> The room opens on five cells, the R-pentomino, and they boil for a minute. Press RESET until the status line says EMPTY, and fire to pause. Draw three cells in a row and hold fire: they blink, and that is all they ever do. Add two more cells to make the five you first saw, and they fill the screen. Three cells or five is the difference between a blinker and a minute of chaos, and the rule does not mention either.

A second beat: DIEHARD. Seven cells that grow, spread, and at generation 130 are all dead.

## The screen

![The R-pentomino at generation 86](../../assets/life-rpentomino.png) ![The glider gun](../../assets/life-gun.png)
![Paused, with the cursor](../../assets/life-paused.png) ![SOUP after nine generations](../../assets/life-soup.png)

- **The grid** is the picture's rows 0 to 63: 96 cells across and 64 down, 6,144 in all. It wraps at every edge, so a glider that leaves on the right comes back on the left.
- **The status line:** `GEN 0086    R-PENTOMINO`. The count goes to 9999 and round.
- **The hint line** says what the controls do now: `FIRE: PAUSE RESET: SEED` while it runs, `FIRE: DRAW  HOLD: RUN` when paused.
- **The cursor**, a white dot, when paused.

The other rooms have a knob line. This one needs the stick for the cursor, so it has no knobs, and its two controls are fire and RESET.

## Controls

| | Running | Paused |
|---|---|---|
| Fire | Pause, once the generation in hand is done | A tap flips the cell under the cursor. Held still for two thirds of a second: run |
| Stick | | Move the cursor. Held, it repeats. It wraps at the edges. With fire down it paints live cells |
| Reset | The next seed | The next seed, still paused |
| Select | Back to the menu | Back to the menu |

Fire held while the stick moves paints, and does not run however long it is held.

## The seeds

RESET steps through them. Each is a list of cells in ROM, placed by `sims/life_model.py`.

| Seed | What it does |
|---|---|
| **R-PENTOMINO** | Five cells. 121 after 100 generations. On an open plane it takes 1,103 to settle; here the edges wrap and it meets itself first |
| **GLIDER** | Five cells that move one cell down and right every four generations, and are back where they began after 768 |
| **GLIDER GUN** | Gosper's, 36 cells. A new glider every 30 generations. They go round the edges and come back at the gun |
| **ACORN** | Seven cells, another slow one |
| **DIEHARD** | Seven cells. Two are left at generation 129 and none at 130 |
| **SOUP** | A quarter of the cells alive, 1,569 of them, from a 16-bit shift register. The same field every time |
| **EMPTY** | Nothing. Draw your own |

## How a generation is worked out

The grid is the picture, and it is updated in place: there is no second copy. The room's code cannot see the picture, because the picture's memory takes the room's place in the address space when it is switched in. Two short routines in the fixed slice, `GetRow` and `PutRow`, copy one row of twelve bytes between the picture and zero page. A generation is worked out a row at a time in three buffers of twelve bytes.

For each row, with A the row above, B the row below and C the row itself, all as they were:

1. **The column sums.** For each cell, how many of the three cells in its column are alive, as two bits: the low bit is A xor B xor C and the high bit is the majority of the three.
2. **The neighbours.** A cell's eight neighbours are the column to its left, the column to its right, and A and B in its own column. That is three numbers of two bits. They add up to 2 or 3 exactly when one, and only one, of four bits is set: the three high bits and the carry from the three low bits.
3. **The rule.** The cell lives if that is so, and it is alive now or the low bits make the count 3.

Eight cells are done at once, a bit each, with and, or and exclusive or. Nothing is counted and nothing is multiplied.

The row above is kept as it was while its new cells go back to the picture. Row 0 is kept for the whole generation, for row 63 to read at the end.

**Rows with nothing in them are passed over.** A bit a row records whether the row may have live cells. A row is worked out only if it, or the row above or below, may have. A glider costs five rows of work a generation and a full grid costs 64.

## Work in a frame

The work is units, each started only if the timer shows it will finish. The two inner loops look at the timer after every byte and stop when there is no time for another, so little of a frame is wasted.

Measured, in cycles: a byte of column sums 71; a byte of new cells 210; `GetRow` and `PutRow` 113 each; fetching a row's three neighbours' rows up to 510. A row with cells in it costs about 4,200 cycles in all, and a frame has about 7,000 for work.

| Starting from | Generations a second |
|---|---|
| GLIDER | 9.8. It is held to 10: a generation takes at least six frames |
| ACORN | 8.7 at first |
| R-PENTOMINO | 7.0 at first |
| GLIDER GUN | 6.5 at first |
| SOUP, a quarter full | 1.3: 45 frames a generation |

The picture shows each generation arriving from the top, as B3/S23's does.

## How it fits

- **Memory:** 84 of the 86 bytes a room has. Four rows of twelve bytes, three guard bytes, sixteen bytes of row bits, and seventeen for everything else. The scratch bytes for the inner loop are the kit's shared ones.
- **The fixed slice** gave up 142 bytes for `GetRow` and `PutRow`, and has 168 left. They are written out a byte at a time, twelve loads and twelve stores, because a loop would cost three times the cycles on the routine every row uses three times.
- **The room's slice** has 462 bytes left.
- **The strings** every room shares moved out of the data slice to a slice of their own, to make room for this room's help page.

## What is different from B3/S23

B3/S23 on its own cartridge is 96 by 80 with a status line above the grid, and its engine sits in ROM that stays in reach of the grid. Its engine keeps three rows of sums between rows and works out only the busy span of each row. This one is 96 by 64 with the lab's text lines under it, keeps no sums between rows because a room has 86 bytes, and works out whole rows. On a full grid the two come out close: B3/S23 measures 1.0 to 1.6 generations a second on 80 rows.

## Must reproduce

`tests/test_life.py` drives the room by joystick and compares the grid with the model after every frame, 2,011 of them. Part way through a generation the rows above the one being worked out must be the next generation's and the rest this one's.

- Every seed as RESET loads it; the R-pentomino for 60 generations, the glider 40, the gun 35, the acorn 30; SOUP for 3;
- pause waits for the generation in hand, and the cursor comes on;
- a tap flips a cell and a second tap flips it back; the cursor goes round both edges; a cell in the last column of the last row;
- fire held while moving paints three cells round the edge; an R-pentomino drawn by hand; fire held still runs it, and both patterns run 40 generations as the model's do;
- the text; every frame 262 lines, no read or write out of bounds.

## Not yet

- **A knob for the rule itself**, which the landing page promised: HighLife, Seeds and the rest. It needs the full count of neighbours, where this engine only asks whether the count is 2 or 3.
- **Walls** in place of wrapping edges, which B3/S23 has on a switch.
- **The 40 by 38 grid**, B3/S23's fast one.
- **A count of live cells**, and a speed control.
- **Only the busy part of each row**, B3/S23's trick, for more speed on sparse patterns.
- Sound.
