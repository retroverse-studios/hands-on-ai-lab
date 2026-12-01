# Word pieces: room specification

**Status, 2026-12-01:** built. The plan's Tokens (`06-more-rooms.md`), named for what the player sees. The model is `sims/pieces_model.py`. It is on the map's island Words.

## The one thing it teaches

**Language models do not read letters or words, but pieces, and nobody designed the pieces.** They are made by counting: start from letters, glue the commonest pair of neighbours into one new piece, and again. The pieces that come out are whatever the counting finds. Some are words, some are parts of words, and some, like IDER, are nothing a person would call either.

## The "wait, what?" moment

> Six Atari titles, every letter underlined on its own: 66 pieces. Fire: E and R are the commonest pair, five times, and become ER. Fire again: S+P. Then A+C, D+ER, S+T, SP+AC, and at the seventh push SPAC+E: SPACE, one piece, underlined in one stroke in all three titles. Keep going: AR, then IDER, a piece that SPIDER and RAIDERS share and no dictionary has. After STAR, at the eleventh push, no pair is left that is found twice.

## The screen

![Letters only](../../assets/pieces-letters.png) ![After seven steps](../../assets/pieces-space.png)

- **Six titles**: SPACE INVADERS, SPACE CAVERN, SPACE SHUTTLE, STAR RAIDERS, STARMASTER, SPIDER MAN. Under each piece, a line as long as the piece, so pieces glued together show as one line.
- **The step:** `SPAC+E = SPACE`, and `FOUND  3 TIMES`. At the start, `LETTERS ONLY`; at the end, `NO PAIR TWICE: DONE`.
- **The count:** `PIECES  42   KINDS 18`: how many pieces the titles are now, and how many different ones.
- **The knob line:** `STEP  7  FIRE: GLUE`, or `RESET: AGAIN` once it is done.

## Controls

| Control | What it does |
|---|---|
| Fire | One step: count every pair, glue the commonest. Held, a step each time the last is shown |
| Reset | Letters again |
| Select | Back to the map |

## The model, and what the console does

- **Every piece has a number**: the letters 1 to 15 in alphabetical order, each new piece the next. A space is 0 and a title's end 255, and no pair crosses either, as real tokenizers keep pieces inside words.
- **Counting:** every pair of neighbours, overlapping ones too. The console counts a first piece at a time: one pass over the titles for each first piece, a count for each second. The commonest pair wins; a tie goes to the smaller first number, then the smaller second.
- **Gluing** goes from the left, and a glued pair is not looked at again.
- **It stops** when no pair is found twice: after eleven steps, 26 kinds of piece in all.
- **The stream** of piece numbers is kept in the rooms' RAM, 77 bytes, with each piece's place in the titles and its length, so its letters can be shown.

## How it fits

- **One slice**, with 179 bytes spare, its help page included. On the 256K cartridge.
- **Memory:** 77 of the 86 bytes a room has; the line of text is built in the counts' bytes, between steps.
- **Time:** a step takes about half a second, about 35 frames: 15 passes over the titles, counting, then gluing and underlining. With fire held, letters to the end in under seven seconds.

## Must reproduce

`tests/test_pieces.py` drives the room by joystick beside the model. After each push, once its work is done, every line of text, every underline, and the stream of piece numbers in the cartridge's RAM are the model's. It covers every step from letters to the end, a push after the end, RESET, and the whole run again with fire held. Every frame is 262 lines.

## Not yet

- **Other texts**: the 671 titles, or a sentence of the player's own, by joystick.
- **The pieces' numbers shown**, as a language model sees them: 23 7 0 26.
- **A room before Tiny GPT** in the course: the transformer's 27 pieces are letters only.
