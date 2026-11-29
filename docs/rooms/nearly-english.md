# Nearly English: room specification

**Status, 2026-11-29:** built, after early build 0.5. Claude Shannon's experiment of 1948, on the titles of Atari 2600 games. The first room of the Words theme, and the one the tiny transformer will be set beside. The model is `sims/nearly_model.py`.

## The one thing it teaches

**Writing that looks like language can come from counting and dice.** Count, in some text, which letter follows which. Then write by rolling dice against the counts. Nothing in the machine knows a word, a rule of spelling or what a game is. The further back it looks, the more its writing looks like the text it counted, and at the end it starts handing that text back.

## The "wait, what?" moment

> Set LOOK BACK to 0. The page fills with alphabet soup: `OJKUULMBLSIKLDIUE`. Set it to 1 and the soup can be said aloud: `FITBLEYONGER`. At 2: `COOTBALLONEFOX`, `THINGMANG`, `FROOD`. At 3 the page could be a shelf in a shop in 1982: `COSMIC SWAR WORLD`, `ELEVATORM`, `HARATE UNIVAL II`. And among them, `PHOENIX` and `FROGGER`, which are real. Each step is the same machine remembering one more letter. The step from "making things up" to "copying what it was shown" is one more.

Of 300 titles written at each setting, the number that are real titles from the list: 0, 0, 1 and 12.

The status line shows the machine's whole thought for each letter: `AFTER ROG COMES G`.

## The screen

![Looking back 2](../../assets/nearly-2.png) ![Looking back 3](../../assets/nearly-3.png)
![Looking back 0](../../assets/nearly-0.png)

- **The page**, ten lines of 24 letters. Each title is written a letter at a time on its own line. A full page stays for two and a half seconds and is cleared.
- **The status line:** `AFTER ROG COMES G`: the letters it looked back at, as many as LOOK BACK says, and the letter the dice chose. A title's start shows as `-` and its end as a full stop.
- **The knob line:** `< LOOK BACK    2 > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | Write, or pause. The room starts writing |
| Left, right | Choose a knob |
| Up, down | Change it. The next letter starts a new title |
| Reset | The dice as they started, and an empty page |
| Select | Back to the menu |

Knobs: **LOOK BACK** 0, 1, 2 or 3 letters, starting at 2. **FIRST** ANY, or a letter A to Z that every title then starts with. **SPEED** SLOW, a letter every eight frames, or FAST, every two.

The dice are a shift register that always starts the same, so RESET writes the same titles again. That is what lets the test check every letter.

## What was counted, and where

`data/titles.txt`: 671 titles of games for the 2600, from 1977 to 1992, 7,811 characters in an alphabet of 37: space, the ten digits and the letters. `tools/make_titles.py` made the list from the game database inside Stella.

**The counting is done on a desktop**, by `sims/nearly_model.py`, and the tables go into the cartridge. The console rolls the dice and reads the tables. This is the one room so far where the console does not do every sum, and the help page says so: 671 TITLES WERE COUNTED.

| Looking back | Contexts seen | Letters that follow them |
|---|---|---|
| 0 | 1 | 38 |
| 1 | 38 | 505 |
| 2 | 477 | 2,493 |
| 3 | 2,337 | 4,539 |

The last row is the lesson in numbers: 2,337 contexts have only 4,539 followers between them, fewer than two each. Looking back three letters, there is usually only one thing the machine has ever seen come next.

## The arithmetic

- **A symbol** is 0 for a title's start or end, then 1 to 37.
- **A list** is the symbols that followed a context, each with a share. The shares are the counts scaled to add up to 256 exactly, each at least 1, the largest taking up the slack. A share of all 256 is kept as 0.
- **A letter:** find the list for the last LOOK BACK symbols; roll a byte; go down the list taking each share off the roll until the roll is less than a share. That symbol is chosen.
- **A title ends** when the symbol is 0, or it has 24 letters. An empty title is not written.
- **FIRST** puts its letter down without a roll, and the title goes on from there.

## The tables in the cartridge

28,510 bytes over fourteen slices, read a byte at a time through `FarRd` in the fixed slice. A place in them is a 16-bit offset: its top five bits the slice, the rest the place in it. Nothing straddles a slice. An index is 38 two-byte offsets, one a symbol. Looking back 3 goes through two indexes and then a short list of third symbols.

## Work in a frame

Choosing a letter can take a while: the list for looking back 0 has 38 entries. So it looks at the timer before each step along a list, and if there is no time it stops and goes on in the next unit. The longest single stretch measured was 3,476 cycles, of a spell that had the room for it. Drawing a letter is a unit of its own: letters are drawn two at a time, so an odd-placed letter redraws the one before it.

## How it fits

- **Memory:** 39 of the 86 bytes a room has.
- **The room's slice** has about 980 bytes left, and its tables have fourteen slices of their own.

## Must reproduce

`tests/test_nearly.py` drives the room by joystick and, whenever it is between letters, compares the ten lines on the screen, the dice, the last three symbols and the place on the page with the model: 4,004 looks, through 1,015 letters.

- looking back 2, slow; then fast, through four full pages and their clearing;
- looking back 3, 0 and 1; FIRST at S; RESET, which writes the same first title again;
- the status line and the knob line; every frame 262 lines, no read or write out of bounds.

## Not yet

- **A count of the real ones**: how many of the titles written are on the list. At looking back 3 it is one in 25. It needs the 671 titles in the cartridge and a search.
- **Another text to count.** The plan had a knob for it.
- **Whole words** in place of letters, which is the Next word room.
- **FIRST at looking back 1** often writes a bare S, since S so often ends a title. That is the table being honest, and it reads oddly.
- Sound, and the AtariVox saying them.
