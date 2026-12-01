# Real or fake: room specification

**Status, 2026-12-01:** built. Real or fake from `06-more-rooms.md`. The model is `sims/fake_model.py`. It is on the map's island Learning by trying.

## The one thing it teaches

**One model's output is another model's test.** Some of the titles are real Atari 2600 games; the rest Tiny GPT, the cartridge's own transformer, made up. You say which, then a small judge says: it knows only which pairs of letters turn up in real titles and which in made-up ones. Setting a judge against a writer is the idea behind generator-and-judge training.

## The "wait, what?" moment

> `KWIBBLE`? Made up, surely. It was sold. `STAR PHACK` looks like a game; Tiny GPT wrote it. Real titles are stranger than the fakes, and a judge that only counts letter pairs gets two in three right, about as many as people do.

## The screen

![A title](../../assets/fake-title.png) ![Answered](../../assets/fake-answered.png)

All text: `TITLE  7: REAL OR FAKE?`, the title in the middle, then once you answer `YOU: FAKE  MACHINE: REAL` and `IT WAS A REAL GAME.` or `TINY GPT MADE IT UP.`; the scores, `YOU  7/10  MACHINE  6/10`.

## Controls

| Control | What it does |
|---|---|
| Left | Real |
| Right | Made up |
| Fire | The next title, once answered |
| Reset | The first title, no scores |
| Select | Back to the map |

## The model, and what the console does

- **48 titles** in a fixed shuffled order: 24 real from `data/titles.txt`, among them TAX AVOIDERS, JOURNEY ESCAPE, KWIBBLE and MARINEFLIEGER, and 24 made up by `sims/gpt_model.py` at temperature 0.5, none of them real.
- **The judge:** each character is a class (the start or end, a space, a digit, or a letter: 29), and each pair of neighbours has a weight, a signed byte, 8 times the natural log of how much likelier the pair is in made-up titles than real ones. It counted 647 real titles and 600 made-up ones, none of the 48. The sum over a title, over 0, says made up. It is right on 32 of the 48, and on 82% of the titles it counted.
- **The scores** count to 99.

## How it fits

- **Two slices:** the room and its titles, 169 bytes spare; the judge's 841 weights and the help page, 967 spare. Zero page: 50 of 86 bytes. On the room template.
- **Time:** the judge does twelve pairs a unit, 33 ticks.

## Must reproduce

`tests/test_fake.py`: after every push all ten lines are the model's: all 48 titles answered, right and wrong, round to the first again; the judge's sum the model's for every title; pushes that should do nothing; RESET. Every frame is 262 lines.

## Not yet

- **The judge learning as you play**, from your answers.
- **New fakes on the console**, written by Tiny GPT as you play rather than kept.
