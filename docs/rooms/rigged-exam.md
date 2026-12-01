# Rigged exam: room specification

**Status, 2026-12-01:** built, after early build 0.5, from AI Toys' Overfit (`../../ai-toys/overfit/`), with its points. The model is `sims/exam_model.py`. It is on the map's island Numbers that fool you.

## The one thing it teaches

**Training accuracy is a rigged exam.** Turn up how closely a model fits its data and its score on the points it learnt from climbs to 100%, while its score on fresh points falls. It has stopped learning the pattern and started remembering the noise. Never mark a model on the exam it set itself.

## The "wait, what?" moment

> Fire from the help page: k = 9, TRAIN 86.4%, TEST 91.7%, `SWEET SPOT: BEST ON TEST`. Push right three times to k = 1: TRAIN 100.0%. Every training point is right, and little dotted islands have grown round the stray points in the wrong ground. Fire for the test points: TEST 73.3%, and 16 of them blink. The islands are remembered noise, and every fresh point that lands in one is called wrong.

The toy's table, all reproduced, the console finding every point's nearest neighbours itself:

| k | 31 | 21 | 15 | 9 | 5 | 3 | 1 |
|---|---|---|---|---|---|---|---|
| Train | 81.8 | 80.3 | 86.4 | 86.4 | 89.4 | 92.4 | 100.0 |
| Test | 85.0 | 85.0 | 88.3 | **91.7** | 86.7 | 80.0 | 73.3 |

The training score alone says turn k all the way down; the test score says stop at 9.

## The screen

![k = 9, the training points](../../assets/exam-9.png) ![k = 1, the test points](../../assets/exam-1.png)

- **The map**, 32 cells across and 18 down: a dot in every cell the machine calls a box, none where it says plus. A cell's dot is left out where a point stands, so each point stands clear.
- **The points**, the training points or the test points: a plus or a box, 3 dots each. The ones the machine gets wrong blink.
- **The scores line:** `TRAIN  86.4% TEST  91.7%`, at the k shown. Until every point is scored at every k: `SCORING  40 OF 126`.
- **The verdict:** `UNDERFIT: TOO SIMPLE` left of the best test score, `SWEET SPOT: BEST ON TEST` at it, `OVERFIT: MEMORISED NOISE` right of it. The best is worked out from the scores, not written in. Until then: `CHECKING THE OTHER KS`.
- **The knob line:** `K  9  TRAIN  9 WRONG`, or `TEST`.

## Controls

| Control | What it does |
|---|---|
| Left, right | k: 31, 21, 15, 9, 5, 3, 1, simpler to the left |
| Fire | The training points or the test points |
| Reset | k = 9, the training points |
| Select | Back to the map |

## The model, and what the console does

- **The points are the toy's**, made by its seeded generator (mulberry32, seed 36): 60 training and 60 test points, a satellite of pluses deep in the boxes' ground, and 6 training points of label noise. Each coordinate is the toy's times 219, rounded down, so 10 to 193.
- **The distance** of two points is (dx² + dy²) >> 1, which fits 16 bits. These whole numbers give the toy's table exactly; scales near 128 or 256 do not.
- **The k nearest** are the k smallest distances; at the same distance the earlier point counts first, as the toy's sort keeps them. A spot is a box if most of its k nearest are boxes (k is odd).
- **How the console finds them without sorting.** It counts the 66 training points into 16 buckets by a hex digit of their distance, nearest first, and walks the buckets to the one holding the k-th point. If the vote is settled whatever that bucket holds, that is the answer. Otherwise it counts only that bucket again by the next digit, and at the last, by order. The first count, of the near points, is the same for every k, so a point is scored at all seven from it, and few need a second.
- **The map** at each k is worked out cell by cell and kept in the rooms' RAM, so a k already seen comes back at once.

## How it fits

- **Two slices**, the room's and its data slice (the test points, where each point is drawn, which cells a point covers, and the code that draws), with its text, about 430 bytes, in Memory that repairs' text slice. This fills the cartridge's 128K: the next room needs the 256K build.
- **Memory:** 74 of the 86 bytes a room has; the line of text is built in the search's counting bytes, between searches.
- **Time:** scoring all 126 points at every k takes about 15 seconds (880 frames), from the help page on; the map at a new k about 19 more (1,120 frames), filling in from the top as it goes. A cell costs about 11,000 cycles: one count of the near points, a walk, and for one cell in three a second count.

## Must reproduce

`tests/test_exam.py` drives the room by joystick beside the model. At each push, once its work is done, every dot of the map and the points, the three text lines and the blinking points are the model's. It covers the toy's moment: k = 9 the sweet spot, then k = 1, 100% on the training points and 73.3% on the test points, every k both ways, each set, the maps from memory, and RESET. Every frame is 262 lines.

## Not yet

- **The curves**, train and test against k, side by side, as the toy draws them.
- **Both sets at once**, which the toy shows with hollow marks.
- **Paddles** for the dial.
