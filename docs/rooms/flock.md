# Flock: room specification

**Status, 2026-11-29:** built, in early build 0.4. After 0.5: posts to fly round, and a rounding fault put right that had the flock end up in one corner. Craig Reynolds' three rules of 1986, in whole numbers. The model is `sims/flock_model.py`.

## The one thing it teaches

**Nobody is in charge.** Each bird sees only the birds near it and follows three small rules. The flock that turns and streams across the screen is not written anywhere in the program.

## The "wait, what?" moment

> Press fire. Twelve birds scatter at random, and within a few seconds they are flying together, turning at the edges as one. No bird leads and none knows the flock exists. Pause, set ALIGN to 0, and run again: they still gather, but mill about like midges and go nowhere. One rule in three made the difference between a swarm and a flock.

Then the other two, each one knob: **COHERE** at 0 and they drift apart, still flying the same way. **SEPARATE** at 0 and they pile into one dot. And steer the **hawk** into them with the stick: they burst away from it and re-form.

Set **POSTS** to 1 or 2 and there is something in their way. The flock parts round a post and closes again on the far side, and no bird was told to: each one only turns from what is near it. Drive them at a post with the hawk.

Checked with the model. "Together" is 1 when all fly one way and 0 when every which way:

| Setting | Together | Nearest neighbour |
|---|---|---|
| All three rules at 2 | 0.92 | 3.4 dots |
| No rules | 0.22 | |
| ALIGN 0 | 0.45 | |
| COHERE 0 | | 6.6 dots |
| SEPARATE 0 | | 0.4 dots |
| Two posts | 0.72 | |

## The screen

- **The birds**, rows 0 to 63: a dot each, with a second dot behind as a tail, so you can see which way each is heading.
- **The hawk**, the white cursor.
- **The posts**, blocks three dots each way, at fixed places.
- **The status line:** `IN STEP 10`: how many of the twelve are flying the way the flock as a whole is, across and down. Updated about once a second.
- **The knob line.** Running: `STICK MOVES THE HAWK`. Paused: the knob and its value.

## Controls

| Control | What it does |
|---|---|
| Fire | Run or pause. The room starts running |
| Stick, while running | Moves the hawk, a dot a frame |
| Left, right, while paused | Choose a knob |
| Up, down, while paused | Change it. The birds carry on from where they are |
| Reset | A new flock at random |
| Select | Back to the menu |

Knobs: **SEPARATE**, **ALIGN**, **COHERE**, each 0 to 3 and starting at 2. **SIGHT** near, mid or far: 5, 8 or 11 dots each way. **SPEED** slow, mid or fast. **POSTS** 0, 1 or 2, starting at 0.

The hawk and the birds stay dots. The picture uses both of the console's sprites for its dots, and the hawk is the one object left over: a single white dot, which cannot be given a shape.

## The arithmetic

All in `sims/flock_model.py`, and the cartridge matches it bird for bird. No multiplying anywhere.

- A bird is five bytes: column, row, a sixteenth-of-a-dot fraction each way packed in one byte, and a speed each way in sixteenths of a dot a turn.
- **Birds take turns.** One bird looks at the other eleven, steers and moves; then the next. A whole round is twelve turns.
- **Looking.** A bird sees another if it is within SIGHT both across and down. For those it adds up: how far off they are (COHERE), an eighth of how their speed differs from its own (ALIGN), and, for those within 4 dots, the way straight away from them (SEPARATE).
- **Rounding is towards nought**, in that eighth and in the quarter below. A plain shift rounds down, which is a small pull up and to the left on every bird, every turn. In build 0.4 that was how it was done, and a flock left alone spent 94% of its time in the top left quarter of the picture. Now the fullest quarter has 26%.
- **Steering.** A quarter of the first sum is added to the speed COHERE times, the second ALIGN times, four times the third SEPARATE times. Every add is held to a signed byte.
- **The hawk** within 12 dots both ways adds 24 away from it. **A post** within 6 dots both ways adds 16 away from it. **An edge** within 12 dots adds 10 back from it.
- **The posts** are at column 32, row 24 and column 64, row 40. With two, a bird is within sight of one 3.7% of the time and on one 0.1%. A bird that does cross a post rubs out the dots it passes; the posts are drawn again at the end of every round.
- **Speed** is held to the SPEED knob's most each way, and a bird under 6 both ways is sped up, so none hovers.
- **A wall:** a move that would leave the picture is not made, and that speed turns round.

## Work in a frame

A bird's turn is three units: looking at six birds (1,089 cycles at most), looking at the other six, then steering, moving and redrawing (1,804). At the end of a round one more unit counts who is in step (1,063), and one for each post draws it (1,373). About two birds move each frame, so each bird moves 9 times a second.

Twelve birds, not more, because five bytes each is 60 of the room's 86 bytes of memory.

## Must reproduce

`tests/test_flock.py` drives the room by joystick and after every frame compares every bird's place, fractions and speed, and every dot of the picture, with the model, through some 5,000 turns: left alone; with the hawk steered into them; ALIGN at 0; SIGHT far and SPEED fast; SEPARATE at 0; after RESET; with one post, with two, a new flock among them, and with none again. Every frame 262 lines.

A knob changed while paused makes the bird whose turn it is look again, so that what it does next is what the model does with the knobs as they now are.

## Known

When one bird moves off a dot another bird is also on, that dot goes dark until the other bird's next turn, a ninth of a second later. The model does the same, so the test sees it too.
