# ELIZA: room specification

**Status, 2026-12-01:** built. The plan's ELIZA (`03-lab-plan.md`), Joseph Weizenbaum's program of 1966, as its DOCTOR script. The model is `sims/eliza_model.py`. It is on the map's island Words.

## The one thing it teaches

**Answering is not understanding.** ELIZA finds how your sentence starts, takes the next answer kept for that start, and puts your own words into it, with MY made YOUR. People in 1966 told it their secrets. It never knew what a word meant.

## The "wait, what?" moment

> Say `I AM A BANANA`. It asks `HOW LONG HAVE YOU BEEN A BANANA?` Say `YOU ARE A ROBOT`: `WHAT MAKES YOU THINK I AM A ROBOT?` It sounds like it listens.

## The screen

![I am a banana](../../assets/eliza.png)

- **The log**, eight lines, newest at the bottom: your sentences after `>`, in blue, its answers in two lines, in orange.
- **Your sentence**, built with the stick, the cursor under the word the stick changes.
- **The knob line:** `STICK: WORDS  FIRE: SAY`.

## Controls

| Control | What it does |
|---|---|
| Left, right | Which word: the start or the ending |
| Up, down | The word before or after, round the list |
| Fire | Says it |
| Reset | The log wiped, every start's answers from the first |
| Select | Back to the map |

## The model, and what the console does

- **Six starts** (`I AM`, `I FEEL`, `I WANT`, `YOU ARE`, `MY MOTHER IS`, `I REMEMBER`) and **eight endings** (`SAD` to `A BANANA`, `A ROBOT`, `MY DOG`).
- **Each start has two or three answers**, taken in turn. An answer's second line is its words before, the ending made yours, and its words after, or fixed words only.
- **The log** is eight slots of 24 characters in the rooms' RAM, used round and round, so nothing is copied as it scrolls.

## How it fits

- **One slice**, 205 bytes spare. Zero page: 77 of 86 bytes. On the room template.
- No keyboard: building a sentence from two lists is quick enough, and decision 61 settles the open question.

## Must reproduce

`tests/test_eliza.py`: after every push, all ten lines of text are the model's: every start and ending said, each start's answers round more than once, the lists round both ways, the cursor, the log scrolling, RESET. Every frame is 262 lines.

## Not yet

- **More of the DOCTOR script:** keywords anywhere in a sentence, and its memory of earlier sentences.
