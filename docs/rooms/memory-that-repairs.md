# Memory that repairs: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/hopfield_model.py`.

## The one thing it teaches

**A memory can be a shape the network falls into.** A Hopfield network is taught some pictures, and then forgets nothing in the usual sense: there is no list of pictures inside it, only how strongly each pair of its 64 cells pulls on each other. Show it a damaged picture and each cell, in turn, goes the way the others pull it. The damage heals, and what is left is the picture it was taught. Memory as a valley the state rolls into, which is John Hopfield's idea of 1982 and part of why he shared the 2024 Nobel prize in physics.

And it has a limit. Teach it too many and the valleys run into each other: a picture it was taught no longer stays put, and a damaged one settles into a blend that is none of them.

## The "wait, what?" moment

> The face appears with 8 of its cells wrong. One cell at a time, the wrong ones turn back: CELLS OFF 6, 3, 1, and then MENDED. Move the dot onto the face and harm it yourself, six cells, and it mends again. Then turn STORED up to 16. RESET, and the next picture it was taught comes up damaged, and this time it settles into something that is none of the 16: STUCK OFF 7.

In the model, at NOISE 10%, 40 tries a setting: with up to 8 taught it mends 39 or 40; at 9, 31; at 10, 16; at 16, 2. With 10 taught, only 5 of them stay put even when shown undamaged. A network of 64 cells holds about 9 pictures, about one for every seven cells, which is what the theory says.

## The screen

![Damaged](../../assets/hopfield-damaged.png) ![Mended](../../assets/hopfield-mended.png) ![Sixteen taught: stuck](../../assets/hopfield-stuck.png)

- **The cells**, 8 by 8 on the left, each a square of 8 by 8 dots: solid on, empty off.
- **The pictures taught**, small on the right, three across; the nearest one underlined.
- **The dot**, the kit's cursor.
- **The status line:** `NEAREST  1  CELLS OFF  6` while settling; `MENDED` when it has settled on a taught picture; `STUCK OFF  7` when it has settled on something else.
- **The knob line:** `< STORED       4 > FIRE`.

## Controls

| | Running | Paused |
|---|---|---|
| Stick | Move the dot a cell a push | Left, right: choose a knob. Up, down: change it |
| Fire, a tap | Turn the cell under the dot over; the network goes on settling | Go on |
| Fire, held two thirds of a second | Pause | |
| Reset | The next picture taught, damaged by NOISE | The same |
| Select | Back to the menu | Back to the menu |

| Knob | Values | Starts at |
|---|---|---|
| STORED | 1 to 16: the first so many of the 16 pictures are taught | 4 |
| NOISE | 5%, 10%, 20%, 30%: how many cells RESET damages | 20% |
| SPEED | SLOW, a cell a frame; FAST, as many as fit | SLOW |

## The model

- **Cells** are +1 or −1. The pictures are 16 drawings of 8 by 8: a face, a cross, an arrow, squares, a house, a chequer, a heart, quarters, and the letters A, T, L, H, E, C, Y, N.
- **Weights**, by Hebb's rule: w_ij is the sum over taught pictures of x_i x_j, and w_ii is nought. They are never stored. A cell's pull is the sum over j of w_ij s_j, which is the sum over pictures p of x_i^p m_p, less P s_i, where m_p is the overlap: how many cells agree with picture p, less how many do not.
- **A step** looks at cell i: above nought, it goes on; below, off; nought, it stays. Cells are looked at in order, 0 to 63, round and round. When a cell turns over, every overlap moves by 2. After 64 cells in a row with no change, it has settled and stops.
- **RESET** shows the next taught picture with each cell turned over if a roll of Nearly English's dice is under 13, 26, 51 or 77 out of 256.
- **Nearest** is the picture with the most overlap, the first of a tie; cells off is (64 − overlap) / 2.

## How it fits

- **Two slices:** the room's (the cells, the steps, the controls, the pictures) and its text's (the status and knob lines, the underline, the help page), called through `Far`.
- **Memory:** 50 of the 86 bytes a room has: the cells are 8 bytes and the 16 overlaps 16.
- **A step** with 16 taught takes 36.5 ticks, so at FAST one a spell. With 4 taught it takes 13.5.

## Must reproduce

`tests/test_hopfield.py` drives the room by joystick and runs the model beside it with the same dice. On every frame, once the model has looked at as many cells, every cell, every overlap, where it is looking and the dice are the model's; whenever it has settled and the text is drawn, every dot of the picture is too.

- the first picture, 8 cells damaged, mended at SLOW; the text;
- six cells harmed by the cursor, mended;
- RESET twice, the next pictures, mended;
- SPEED FAST, STORED up to 16; six pictures shown: none mended, and the text says STUCK;
- every frame 262 lines, no read or write out of bounds;
- the model's own checks: how many it mends at each STORED and NOISE, and how many stay put.

## Not yet

- **Drawing your own pictures** to teach it, which the plan has.
- **The pull on each cell** shown as it is looked at.
- Sound.
