# Every town: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/route_model.py`. Michael asked for it on 2026-11-29: "were we going to add traveling salesmans or something". Planned and first built as Shortest route; renamed Every town on 2026-11-30, when the algorithms cartridge planned a Shortest way home (Dijkstra's shortest path, a different problem). Michael: "Perhaps Every town is more approachable".

## The one thing it teaches

**When there are too many answers to try, improve one.** A route through 12 towns and home can go 19,958,400 ways; through 16, 653,837,184,000. Nobody tries them all. The console takes the route it has and changes it a little at a time, keeping the changes that help. That is how a great deal of AI works: search, not knowledge.

The change it makes is the simplest there is. Take two roads out of the route and put two back the other way round, which reverses the stretch between them ("2-opt"). Where two roads cross, that change uncrosses them and makes the route shorter, so a route that cannot be improved this way never crosses itself.

## The "wait, what?" moment

> The knob line says `< TOWNS 12: 20 MILLION`. Twelve towns, joined in the order the dice dealt them: a star of crossing roads, length 541. The roads comb themselves out, a pair at a time, and the status line stops at `LEN 229 TRIES 203  DONE`. Twenty million routes, and it looked at 203 changes.

Then the second, quieter one. Set METHOD to COOLING. On the same towns it makes changes at random, and some make the route longer, on purpose: fewer as it cools. It wanders, settles, and untangles. Over 60 sets of 16 towns it ends shorter than untangling in 27 and longer in 12, by 2% on average. On the twelve towns above it ends at 234, longer. Getting out of a dead end costs something, and it does not always pay.

## The screen

![The towns as the dice dealt them](../../assets/route-tangle.png) ![203 tries later](../../assets/route-done.png)

- **The towns**, squares of three by three dots, and **the roads** of the route between them.
- **The dot**, the kit's cursor, for moving a town.
- **The status line:** `LEN 229 TRIES 203  DONE`: the route's length in dots, the changes tried, and DONE when untangling has stopped.
- **The knob line:** for TOWNS, how many routes there are: `< TOWNS 16: 654 BILLION`. For METHOD, `< METHOD UNTANGLE > FIRE`.

## Controls

| | Searching | Paused |
|---|---|---|
| Fire, a tap | Move the town nearest the dot to the dot. The search untangles again from there | Go on |
| Fire, held two thirds of a second | Pause | |
| Stick | Move the dot, a dot a frame | Left, right: choose a knob. Up, down: change it |
| Reset | New towns | New towns |
| Select | Back to the menu | Back to the menu |

The same as the Mandelbrot room: a tap acts on the dot, holding pauses.

| Knob | Values | Starts at | Takes effect |
|---|---|---|---|
| TOWNS | 8, 12, 16 | 12 | new towns at once |
| METHOD | UNTANGLE, COOLING | UNTANGLE | the same towns, from the order they were dealt |

## The model

- **The towns** come from Nearly English's dice: across 2 + a roll times 92 over 256, down 2 + a roll times 60 over 256, kept only if at least 6 dots from every other town across or down. The first route visits them in the order they were dealt.
- **A distance** is the square root of across squared plus down squared, in dots, rounded to the nearest. Worked out for every pair when the towns are made or one is moved, and kept in a table of 16 by 16 in the cartridge's RAM.
- **A change** at places i and j takes out roads a-b and c-e, where a and b are the towns at i and i + 1 and c and e at j and j + 1, and puts in a-c and b-e. It makes the route longer by d(a,c) + d(b,e) − d(a,b) − d(c,e).
- **UNTANGLE** looks at every change in turn, i from 0, j from i + 2, round and round, and makes any that shortens the route. When a whole round of n (n − 3) / 2 changes makes none, it is done.
- **COOLING** chooses i and j with the dice. A change that shortens the route is made; one that lengthens it by g is made if a roll is under e^−(g K / 64) out of 256, from a table. K goes 8, 10, 12, 16, 20, 24, 32, 48, 64, 256 tries each, so a longer route is turned down more and more often. Then it untangles.
- **Moving a town** works its distances out again, and the route's length, and untangles from where the route is.

## The picture

A road is drawn with the same Bresenham steps as the K-means room's lines, always from its left end (or its top, if it goes straight down), so that undrawing it takes away exactly the dots drawing it put there.

After a change the room undraws the two roads that went and draws the two that came. Undrawing leaves gaps where other roads or towns crossed them, so then it draws again every road and town whose box meets an undrawn road's box. Two boxes that do not meet share no dot, so the picture is then exactly the route's roads and towns: the test checks it dot for dot every time the drawing has caught up. Mending only what was touched made cooling three times quicker than drawing everything again.

## Work in a frame

| Unit | Longest, ticks of 64 cycles |
|---|---|
| A town made | 27.1 |
| A distance | 12.8 |
| The route's length | 21.4 |
| A column cleared | 14.4 |
| Eight dots of a road, with its setting up | 31.3 |
| A town drawn | 23.4 |
| A try, untangling or cooling | 30.2 |
| Eight dots of a change's road | 30.5 |
| The controls, moving a town | 30.7 |

Measured with `make run`. About three units a frame. Untangling 12 towns takes about 7 seconds; cooling them about 37, most of it drawing the 79 changes it makes.

## How it fits

- **Two slices.** The room's own (controls, text, drawing) and its search's (the dice, the towns, the distances, the tries, the tables of squares and e^−x). `RtFar`, 13 bytes in the fixed slice, calls the second.
- **Memory:** 70 of the 86 bytes a room has. The route is in it; the towns and the distances are in the cartridge's RAM, 288 bytes.

## Must reproduce

`tests/test_route.py` drives the room by joystick and runs the model beside it with the same dice. On every frame the route, its length, the tries, the stage, DONE and the dice must be the model's after as many tries, and the towns and distances the model's; whenever the drawing has caught up, the picture is the model's, dot for dot:

- 12 towns untangled to the end: 541 to 229 in 203 tries, no roads crossing, and the status line;
- pause; METHOD to COOLING, which starts again paused; the same towns cooled to the end;
- a town moved by the dot and a tap, the nearest one, and untangled again with no roads crossing;
- TOWNS to 16, cooling for a while; RESET, new towns;
- every frame 262 lines, no read or write out of bounds;
- the model's own checks: the counts of routes, that no finished route crosses itself, and the comparisons with the best route (8 towns, all 2,520 tried) and between the methods.

## Not yet

- **Nearest town first**, the plan's third method: a greedy route to start from.
- **Placing towns** from nothing, rather than moving them.
- The help text stays behind the first towns for about half a second, until the room clears the picture.
- Quicker cooling: a try spends most of its time on three rolls of the dice, eight steps each.
- Sound.
