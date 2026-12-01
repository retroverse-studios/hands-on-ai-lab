# Wires and brains: room specification

**Status, 2026-12-01:** built. The plan's Wires and brains (`03-lab-plan.md`): Wireworld and Brian's Brain, both Brian Silverman's. The model is `sims/wires_model.py`. It is on the map's island Simple rules, big surprises.

## The one thing it teaches

**A rule about neighbours can carry signals and do logic.** In Wireworld a cell is empty, wire, an electron's head or its tail. A head becomes a tail, a tail becomes wire, and wire becomes a head if one or two of its eight neighbours are heads. That is all, and it is enough for clocks, one-way diodes and, with more room, gates and whole computers. Brian's Brain has three states and one rule too, and from a random soup it never settles.

## The "wait, what?" moment

> A little loop at the left sends an electron out every ten generations. The wire splits. Up top the electrons go through a small knot of wire, a diode, and on to the end. Below, the same knot turned round stops every one. Fill the knot's gap with wire and they get through below too.

## The screen

![The clock and two diodes](../../assets/wires-diodes.png) ![Brian's Brain](../../assets/wires-brain.png)

- **24 cells by 16**, each 4 by 4 dots: wire a small block, a head a round blob, a tail its corners and middle.
- **The cursor**, white, on the cell fire will change.
- **The world's name:** `CLOCK AND TWO DIODES`, `BRIAN'S BRAIN` or `A CLOCK: DRAW ON IT`.
- **The knob line:** `FIRE: DRAW  RESET: NEXT`.

## Controls

| Control | What it does |
|---|---|
| Stick | Moves the cursor a cell; held, a cell every 4 frames |
| Fire | Changes the cell at the generation's end: empty, wire, head, empty. In Brian's Brain: off, on, off |
| Reset | The next world, from its start |
| Select | Back to the map |

## The model, and what the console does

- **A row** is three planes of 24 bits: heads, tails and wire. The rows are in the rooms' RAM, 9 bytes each.
- **A generation** goes a row at a time. The heads of the rows above, this and below are shifted a cell each way, and the eight neighbours added a bit at a time, 24 cells at once, into a count of 0 to 3 and a flag for four or more. Wireworld's rule is then: a new head where there is wire, not a head or a tail, and the count is 1 or 2. Brian's Brain's: where a cell is off and the count is exactly 2. New tails are the old heads.
- **Edges:** in Wireworld, cells off the edge are empty. Brian's Brain wraps round, top to bottom and side to side; on a grid this small it dies out otherwise.
- **The soup:** rows 4 to 11, columns 6 to 17, a roll of the shift register each, on if under 32.
- **The picture** is drawn a row at a time: a code for each pair of cells, then four rows of the picture from a table, written whole with `PutRow`. Every row is drawn every generation, so a generation takes the same time however busy the world is.
- **The diode** was found by trying every 3 by 4 knot of wire round a gap and keeping those that pass an electron one way and not the other.

## How it fits

- **Two slices:** the room, 85 bytes spare; the worlds and the help page, 1520 spare. Zero page: 84 of 86 bytes, 12 of them the row of the picture `PutRow` writes from. On the room template, its help page read from the second slice.
- **Time:** a row is four units, about 100 ticks; a generation about 2.5 a second.

## Must reproduce

`tests/test_wires.py`: at the start of each generation the picture's top 64 rows dot for dot, every cell in RAM, both lines and the cursor are the model's. The clock and diodes for 33 generations, cells changed with fire so electrons get past the backward diode, the cursor held, Brian's Brain from its soup with cells changed, wire drawn on to the lone clock, and RESET round all three worlds. Every frame is 262 lines.

## Not yet

- **Gates**, OR and XOR, a world of their own.
- **Speed**, a knob.
