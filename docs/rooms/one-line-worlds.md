# One-line worlds: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/oneline_model.py`.

## The one thing it teaches

**A rule of eight bits can make order, chaos or a computer.** A row of 96 cells; each new row is made from the one above. A cell looks at itself and its two neighbours, one of eight patterns, and the rule says what each pattern makes. That is the whole world, and the rule is drawn at the top as its eight patterns, so you can change any one of them. Stephen Wolfram numbered these 256 rules in the 1980s.

## The "wait, what?" moment

> Rule 30, from a single cell: a triangle of chaos so irregular that its middle column has been used to make random numbers. Turn the RULE knob to 90: the same single cell makes Sierpinski's triangle, perfectly. Rule 110, the same size of rule, can compute anything a computer can. Then flip one pattern with the cursor and watch what one bit does.

## The screen

![Rule 30](../../assets/oneline-30.png) ![Rule 90](../../assets/oneline-90.png)

- **The rule**, along the top: eight patterns from 111 at the left to 000 at the right, each three cells and, under the middle one, the cell it makes. A cell on is two by two dots; off, one dot. The cursor is under one of them.
- **The world**, picture rows 8 to 63: a row a step, from the top; when it is full the rows go on from the top again.
- **The status line:** `RULE   30 ROWS 90`.
- **The knob line:** `< RULE        30 > FIRE`.

## Controls

| | Running | Paused |
|---|---|---|
| Left, right | Move the cursor along the rule's patterns | Choose a knob |
| Up, down | | Change it, and the world starts again |
| Fire, a tap | Turn over what the pattern above the cursor makes: a new rule, from the start | Go on |
| Fire, held two thirds of a second | Pause | |
| Reset | The world from its first row again | The same |
| Select | Back to the menu | Back to the menu |

| Knob | Values | Starts at |
|---|---|---|
| RULE | 30, 90, 110, 184, 54, 150, 45, 73; the number shown is the rule as it is, after any flips | 30 |
| START | ONE cell in the middle, or RAND: 96 cells from twelve rolls of Nearly English's dice | ONE |
| SPEED | SLOW, a row every 8 frames; FAST, as fast as it goes, about one every 3 frames | FAST |

## The model

- Cell i of the new row is bit (left << 2 | itself << 1 | right) of the rule, the ends joined round.
- The model's checks: rule 90 from one cell has 32 cells at row 31, two to the number of 1s in 31; rule 30's middle column starts 1101110011000101100100111010111001110101; rule 184 carries one car along.

## How it fits

- One slice, a row in six units of 16 cells, about 31 ticks the longest. The row is drawn with the kit's `PutRow`.
- **Memory:** 53 of the 86 bytes a room has: the row and the one above, 24.

## Must reproduce

`tests/test_oneline.py` drives the room by joystick and runs the model beside it with the same dice. On every frame, once the model has made as many rows, every dot is the model's: the rule's patterns and the world. Rule 30 past a full world; two patterns flipped with the cursor (30 to 158, then 142); RULE 90 and START at random; SLOW, 30 rows in 240 frames; RESET. Every frame 262 lines.

## Not yet

- **Typing a rule's number.**
- **Scrolling** the world rather than going on from the top.
- Sound.
