# Chaos game: room specification

**Status, 2026-11-29:** built, in early build 0.3. The second room, and the first with a cursor. The model is `sims/chaos_model.py`.

## The one thing it teaches

**Order can come out of chance.** A dot jumps half way to a corner chosen by dice, again and again. Nothing in that rule mentions a shape, and nothing in it is planned. The picture that appears is exact all the same.

## The "wait, what?" moment

> Press fire. Dots land one at a time, here and there, with no pattern you can name. Leave it half a minute, or set SPEED to FAST: a triangle made of triangles made of triangles, with a clean empty triangle in the middle that no dot ever lands in. The dice chose every jump.

Two more beats, each one knob away:

- **CORNERS 4.** The same rule with four corners fills the square evenly. No pattern at all. Then set **SAME TWICE** to NO, so the dice may not pick the same corner twice running, and a pattern is back. One small rule decides between a picture and fog.
- **Move a corner** with the stick while it runs. The picture starts again, bent to fit. The shape was never in the corners or in the dice. It is in the rule.

Checked with the model: after 20,000 dots with 3 corners the middle triangle of 464 dots holds none, and a quarter of the box is lit. With 4 corners 96% of the box is lit. With 4 corners and SAME TWICE at NO, 33%.

## The screen

- **The picture**, rows 0 to 63 of the 96 by 80 dots. The corners are marked with a dot each.
- **The cursor**, a white mark two dots wide, blinking on the corner the stick moves.
- **The count**, rows 64 to 69: `DOTS    1364`.
- **The knob line**, rows 72 to 77. Running: `STICK MOVES A CORNER`. Paused: the knob and its value, `< CORNERS       3 > FIRE`.

Before the room starts, a help page: what the rule is, the question "what will random jumps draw?", and FIRE TO START.

## Controls

| Control | What it does |
|---|---|
| Fire | Run or pause. The room starts running |
| Stick, while running | Moves a corner, a dot every other frame. A third of a second after the stick is let go the picture starts again |
| Left, right, while paused | Choose a knob |
| Up, down, while paused | Change it. All but SPEED and MOVE start the picture again |
| Reset | The corners back where they started |
| Select | Back to the menu |

Knobs:

| Knob | Values | Starts at |
|---|---|---|
| CORNERS | 3, 4, 5 | 3 |
| JUMP | 1/2, 2/3, .62 of the way to the corner | 1/2 |
| SAME TWICE | YES, or NO: never the same corner twice running | YES |
| SPEED | SLOW, a dot a frame. FAST, as many as fit | SLOW |
| MOVE | Which corner the stick moves | 1 |

Worth trying: 5 corners with JUMP at .62 draws a pentagon of pentagons. 4 corners with JUMP at 2/3 draws a square of dust.

## The arithmetic

All of it is in `sims/chaos_model.py`, and the cartridge matches it dot for dot.

- **The dice** are a 16-bit shift register with taps $B400, starting at $2600. Eight steps make a roll of 0 to 255.
- **Choosing a corner.** The roll divided by 85, 64 or 51 picks one of 3, 4 or 5. A roll of 255 comes out one too many and goes to the last corner, which gets one roll in 256 more than its share. With SAME TWICE at NO the roll picks one of the *other* corners, counting on from the last one, so no roll is ever thrown away and a dot always takes the same time.
- **The dot's place** is 16 bits each way: the dot on the screen and a fraction of a dot.
- **A jump of 1/2** adds the corner to the dot and halves it: an add and a shift.
- **Other jumps** are corner + (dot − corner) × the share left, 85 or 98 256ths, rounded down, by the lab's multiply.

## Work in a frame

Units, each started only if the timer has room:

| Unit | Longest, measured | Needs |
|---|---|---|
| A dot, jump 1/2 | 473 cycles | 15 ticks |
| A dot, by the multiply | 809 cycles | 15 ticks |
| Clearing a column of the picture (12 of them, then the corners) | 881 cycles | 16 ticks |
| Half a line of text | 1,879 cycles | 32 ticks |

FAST draws about 650 dots a second at jump 1/2. The count on screen is redrawn four times a second.

## What the framework gained

Built for this room, in the fixed 2K, for every later room:

- **The cursor.** B3/S23's: the ball, switched on for one row by a `php` in the kernel with the stack pointer parked on the ball's enable register. `SetCursor` places it; a room blinks or hides it by storing the row, or $FF, in `cur`.
- **`Plot`**, which lights one dot, and **`ClearCol`**, which clears a column of the picture and leaves the text lines.
- **`HELPSTEP`**, a macro for a room's help page.

The fixed 2K has 46 bytes left. It holds things only one room uses (the network's two tables, the shaded squares). They move out when the next room needs the space.

## Must reproduce

`tests/test_chaos.py` drives the room with the joystick and, at each checkpoint, compares every dot of the picture and the moving dot's place with the model:

- 3 corners at SLOW (600 dots in 600 frames) and at FAST;
- 4 corners with SAME TWICE at NO;
- 5 corners with JUMP at .62;
- a corner moved with the stick: no dots while it moves, then a fresh picture;
- RESET puts the corners back;
- every frame 262 lines, no read or write out of bounds.
