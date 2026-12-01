# Breeding: room specification

**Status, 2026-12-01:** built. The plan's Breeding (`03-lab-plan.md`), after Richard Dawkins' biomorphs in *The Blind Watchmaker* (1986). The model is `sims/breed_model.py`. It is on the map's island Learning by trying.

## The one thing it teaches

**Selection alone can build a shape nobody drew.** Every creature is nine numbers, its genes. Each child differs from its parent in one gene by one, an accident. The player only picks which accident goes on. After a dozen picks something like an insect, a tree or a lamp is on the screen, and no one designed it. A score in place of the player's eye is a genetic algorithm; people picking the better of a model's answers is part of how chat models are tuned.

## The "wait, what?" moment

> The first parent is a tiny Y, and its eight children are tiny Ys too, a little bent or a little longer. Pick the one with the most going on, again and again. Fourteen picks later the middle cell holds a many-legged thing, the same on both sides, and you never drew a line. The line under it says what it is: `-1 0 0-1 0 1 1 2 DEPTH 6`.

## The screen

![The first brood](../../assets/breeding-start.png) ![Fourteen picks later](../../assets/breeding-14.png)

- **Nine cells**, 3 by 3. The parent is in the middle, its children round it. Marks at the corners of the cell the stick points at.
- **The genes** of that creature: ` 1 1 0-1-1 0 0 0 DEPTH 2`, eight steps and the depth.
- **The knob line:** `GENERATION  0 FIRE: PICK`.

Children are drawn one after another, so a brood appears in a second or two.

## Controls

| Control | What it does |
|---|---|
| Stick | Choose a creature |
| Fire | It becomes the parent of eight new children. The middle one again gives eight different children |
| Reset | The first creature again |
| Select | Back to the map |

## The model, and what the console does

- **Genes.** Eight are the eight directions a line can go, as steps across and down. Direction k (0 straight on, then round one way) goes (DX[k], DY[k]), with DX = 0, g0, g1, g2, 0, -g2, -g1, -g0 and DY = g3, g4, g5, g6, g7, g6, g5, g4. Each is -3 to 3. The ninth is the depth, 1 to 6.
- **Drawing.** The trunk goes in direction 0, depth times its step. A line of length L over 1 has two branches of length L - 1, one direction either side of its own. The console works out one side of the trunk and lights each dot and its mirror, so the creature is the same on both sides. Lines are Bresenham's.
- **Fitting.** A creature must fit its cell: at most 14 dots either side of the trunk and 19 rows tall, from its lines' ends. The console walks the lines once for this box, then again to draw them, the box centred in the cell.
- **A child.** A roll of the shift register (16 bits, taps $B400, eight steps a roll) picks the gene from its low 4 bits, rolled again if 9 or more, and up or down from bit 4. A gene out of its range, or a creature that does not fit, is rolled again. A brood takes about 19 rolls.
- **Memory.** The nine creatures' genes are in the rooms' RAM, 81 bytes.

## How it fits

- **One slice**, with 301 bytes spare, its help page included. On the 256K cartridge.
- **Zero page:** 80 of the 86 bytes a room has; the line of text is built where the drawing's bytes are, between broods.
- **Time:** a dot and its mirror take about 5 ticks of the timer. A brood of small creatures takes a tenth of a second, one of the largest about two seconds.

## Must reproduce

`tests/test_breed.py` drives the room by joystick beside the model. After each push, once its work is done, the top 64 rows of the picture dot for dot, both lines of text, the stick's cell and all nine creatures' genes in the cartridge's RAM are the model's. It covers the first brood, the stick round all nine cells and against the edges, twelve picks, the middle one picked again, twenty picks of the deepest child to depth 6 and fifteen of the busiest, a move while a brood is drawn, and RESET. Every frame is 262 lines.

## Not yet

- **Mutation size**, the plan's knob: a gene changed by 2 or 3.
- **Dawkins' later genes**: segments, and symmetry other than left and right.
- **A score in place of the eye**: the console picks the child nearest a target shape, as a genetic algorithm does.
