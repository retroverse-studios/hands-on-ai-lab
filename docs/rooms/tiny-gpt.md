# Tiny GPT: room specification

**Status, 2026-11-29:** built, after early build 0.5. The model is `sims/gpt_model.py`; the weights are the ones `notebooks/atari_titles_gpt.ipynb` trains.

## The one thing it teaches

**A chat model is this, made enormous.** Here is the same design as the large language models: a transformer, reading what has been written so far, giving every possible next letter a share, and rolling dice. It has 4,688 weights where they have hundreds of billions, and it has read 671 Atari titles where they have read much of the internet. So it writes SPACE PACK, not essays.

And at this size it is no better than counting. Nearly English's letter table, which looks back two letters, scores the same on titles neither has seen (3.51 bits a letter against 3.52). What makes the big ones good is scale.

## The "wait, what?" moment

> The odds come up on the status line: `_  34%  H  30%  E  11%`. A space is likeliest, then H. Then the letter appears on the bench, and it is R. The dice landed on an unlikely letter, and the title goes on from there. The model never chooses a letter. It only gives odds.

Then turn TEMP up to 1.5 and the odds flatten: it takes more risks and writes nonsense. Down to 0.5 and they sharpen: it plays safe and repeats itself.

## The screen

![A minute in](../../assets/gpt-start.png) ![Two minutes in](../../assets/gpt-room.png)

- **Finished titles**, six from the top. When the page is full it is cleared for the next one.
- **The bench**, row 40: the title being written, after a `>` that stands for its start.
- **The bars** under the bench: for each place, how much the head on show looked at it when choosing the letter just written. The tallest is the place it looked at most.
- **The status line**: the three likeliest choices for the letter just written, as percents of the dice's shares. `_` is a space, `.` is the end of the title.
- **The knob line**: `< TEMP       0.7 > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | Pause, or go on |
| Left, right | Choose a knob |
| Up, down | Change it |
| Reset | The dice from the start, and a clean page |
| Select | Back to the menu |

| Knob | Values | Starts at | Takes effect |
|---|---|---|---|
| TEMP | 0.5, 0.7, 1.0, 1.5 | 0.7 | at the next letter |
| FIRST | ANY, or A to Z: every title starts with that letter, given, not rolled | ANY | at the next title |
| HEAD | 1 to 4: whose looking the bars show | 3 | at the next letter's bars |

Head 3 starts because it spreads its looking over the title. Head 1 mostly looks at a single place, which makes for one tall bar.

## The model

One layer, as the notebook trains it: an embedding of 16 numbers for each token and each place; attention with 4 heads of 4 numbers; a small network of 64 with ReLU; and a score for each of the 38 tokens (space, 0 to 9, A to Z, and one token that means both "start" and "end"). No normalisation layers, which would need square roots and division. No bias terms.

## The arithmetic

No floating point. The weights are the notebook's 8-bit ones: a signed byte each, in 64ths (proj's in 128ths).

- **The running total** for a letter, h, is 16 numbers, signed 16-bit, in 256ths.
- **Into a layer**, h is cut to signed bytes in 16ths: shifted down four, rounded down, held to −127 to 127. Every multiply is then a byte by a byte. Holding to 127, not 128, means two sizes add up to 254 at most, which lets the 6507 multiply with one table of squares: a × b = f(a + b) − f(|a − b|), with f(n) = n² / 4 rounded down.
- **A layer's output** is the exact sum of its products, shifted down to 256ths. An input of 0 is skipped; ReLU makes many.
- **Keys and values** are kept for every place so far, a signed byte in 16ths each: 23 places of 32 bytes in the cartridge's RAM.
- **A score** is the query times a key, halved (the square root of a head's 4 numbers), in 16ths. A place's weight is e^−(how far its score is below the best), from a table of 256 bytes, 0 to 127. Attention's output is the weighted sum of the values over the weights' total: eight steps of long division, a byte.
- **The dice.** Each token's share is e^−((best score − its score) × 16 / temperature), from the same table. Two bytes of Nearly English's dice, r, give a target of the shares' total × r / 65536, and the shares are taken off it in token order until one is bigger than what is left.

In whole numbers it scores 3.51 bits a letter on the 67 test titles, against the notebook's 3.52 in floating point: nothing is lost. Over 600 titles of its own, at the hottest and coldest temperatures, no sum the console keeps passes 11,494, so 16 bits are plenty.

## Work in a frame

About 3,240 multiplies a letter, by the model's count over SPACE INVADERS, and about 670 more skipped for an input of 0. A unit of work is a row of a layer (16 multiplies, about 2,100 cycles), a place of attention, or a token of the dice. The console manages about two rows a frame beside the picture. A letter takes **about 2.1 seconds**, measured over the test's 180 letters; a title, 10 to 30.

## How it fits

Seven slices. The room's own (text, controls, the embeddings, the roll, the drawing); qkv; attention and the dice; fc and out, in two halves; proj and head; and the embeddings. Each slice that multiplies starts with the same 512 bytes of squares, so that it multiplies without leaving itself. The fixed slice gained `GpFar`, 14 bytes, to call them.

- **Memory:** 84 of the 86 bytes a room has. The multiply's working borrows the low bytes of the kit's multiply-table pointers, which MulQS sets afresh each time, and never the high bytes, which the kit sets once at the start.
- **Cartridge RAM:** 958 of the rooms' 1,024 bytes: keys and values, the scores, the dice's shares, the title, and the weights for the bars.
- **ROM:** 4,688 bytes of weights in 14K.

## Must reproduce

`tests/test_gpt.py` drives the room by joystick and, after every letter, compares the room with the model: the dice, the bench, the six finished titles, the odds line and the bars, all exactly:

- temperature 0.7, then 1.5, then 0.5, past a full page and its clearing;
- FIRST at S: every title starts with S;
- head 1's bars, after HEAD is turned;
- pause; RESET; the text;
- every frame 262 lines, no read or write out of bounds;
- the model's own checks: its score on the test titles, the largest sums, that no title it writes is a real one.

## Not yet

- **Nearly English beside it.** The plan's moment: the same start given to both, side by side. They are in neighbouring rooms, so it can be done by hand.
- **Quicker.** Units of half a row would pack the frame better, and attention reads each place's score four times where once would do. Perhaps 30% between them.
- **More titles.** More text would help the GPT more than the table. A few thousand from other consoles and the 2600's homebrew games, to try.
- **A longer prompt** than FIRST's one letter.
- Sound.
