# Decision tree: room specification

**Status, 2026-11-29:** built, in early build 0.5. A new room, designed in `06-more-rooms.md`, not from AI Toys. The model is `sims/tree_model.py`.

## The one thing it teaches

**A tree learns by asking yes or no questions, one measurement at a time, and each question is a straight cut.** That makes it easy to read and good at some shapes, clumsy at others, and able to learn its examples by heart if you let it.

## The "wait, what?" moment

> Set SET to ICED: the drinks pattern from Iced or hot, plus signs in two opposite corners and boxes in the other two. The machine looks at every question it could ask and says NO MORE without asking any. RIGHT 16/32: a coin would do as well. No single cut puts more points on the right side, so a machine that only asks when it helps gives up. Now set STUCK to ASK. It cuts the points in half anyway, and its second and third questions finish the job: RIGHT 32/32 with three lines. One neuron never gets this pattern. A tree does, if it is willing to ask a question that looks useless.

A second beat: SLOPE, where the two kinds divide along a slanted line. One question gets 27 of 32. Getting all 32 takes 17, since a tree can only cut straight across or down. The neuron in Iced or hot does it with one line.

A third: NOISY, at DEPTH 5 with STUCK at ASK. Fourteen questions, RIGHT 32/32, FRESH 17/32. At DEPTH 1 it asked one question and got 27 of each. The deep tree learned its examples by heart, strays and all, and does worse on points it has not seen.

## The screen

![Waiting to ask its first question](../../assets/tree-wait.png) ![ICED, told to ask anyway](../../assets/tree-iced.png)
![NOISY at depth 5](../../assets/tree-noisy.png) ![SLOPE at depth 5](../../assets/tree-slope.png)

- **The picture**, rows 0 to 53. A plus for one kind of point and a small box for the other, 16 of each. A question is a dotted line across its region, or down it.
- **The cursor**, a white dot. While the machine is thinking it sweeps the places it is trying. When a question is ready it sits where the line would go.
- **Line 1:** `ASKED  3`, and what the machine is doing: `THINKING`, `FIRE: ASK IT`, or `NO MORE`.
- **Line 2**, once the tree is built: `RIGHT 32/32 FRESH 17/32`. RIGHT counts the points on screen. FRESH counts 32 others, made the same way and never shown, that the tree was not built from.
- **The knob line:** `< DEPTH        3 > FIRE`.

## Controls

| Control | What it does |
|---|---|
| Fire | Ask the question that is ready. Nothing once it says NO MORE |
| Left, right | Choose a knob |
| Up, down | Change it. SET, DEPTH and STUCK begin again |
| Reset | Begin again with these settings |
| Select | Back to the menu |

Knobs: **SET** CLUMPS, SLOPE, ICED or NOISY. **DEPTH** 1 to 5, starting at 3: how many questions deep a point may be asked. **STUCK** STOP or ASK: what to do when no question helps. **AUTO** no or yes: with yes it asks each question as soon as it is ready.

Like K-Means Stepper, this room has no run and pause. Fire steps it.

## The four sets

Each is 32 points on even columns and rows, made by `sims/tree_model.py` from a fixed seed. The seeds were picked from a few hundred as ones that show the set's lesson cleanly. The fresh points come from the same recipe and another seed.

| Set | What it is | What happens |
|---|---|---|
| **CLUMPS** | Two clumps, side by side | One question: 32 right, 32 fresh |
| **SLOPE** | Divided along a slanted line, with a gap | One question gets 27. At DEPTH 5 and ASK, 17 questions get 32, and 26 fresh |
| **ICED** | The XOR pattern, 8 points in each quarter | STOP: no questions, 16 right. ASK: 3 questions, 32 right, 32 fresh |
| **NOISY** | Two clumps that overlap, with strays | DEPTH 1: 27 right, 27 fresh. DEPTH 5 and ASK: 14 questions, 32 right, 17 fresh |

## The rule

All of it is counting. Nothing is multiplied.

- The machine keeps a pile of regions still to look at, starting with the whole picture. It takes the last one put on.
- A region with one kind of point only, or one already DEPTH questions deep, is finished. It answers with its larger kind, and kind one on a tie.
- Otherwise every question the points allow is tried: for each point in the region, a cut just past its column, then just past its row. A question's **score** is how many points it leaves on the wrong side, each side answering with its larger kind. Its **evenness** is the size of its smaller side.
- **The sharpest question** has the lowest score, and the higher evenness on a tie. If it puts at least 3 more points right than the region gets by itself, it is asked.
- If not, STOP finishes the region. ASK asks **the most even question** instead, the lower score on a tie, and the search goes on in the two halves.
- A question turns its region into two. The side below or left of the line is looked at first.

Three is the smallest gain that separates a real pattern from luck on these sets: with a gain of 1, ICED finds a sliver that puts one more point right by chance and never sees the quarters.

## Work in a frame

The work is jobs cut into units, each started only if the timer shows it will finish. The longest measured, in cycles: clearing a column 912; drawing a point 1,201; finding which of 16 points are in a region 1,608; trying one question 2,467 with 32 points in the region; scoring 16 fresh points in a finished region 1,362; eight dots of a line 1,094. Trying a question is allowed 33 timer ticks and a quarter of one for each point in the region.

The first question on a full picture is ready 39 frames after the room opens, about two thirds of a second.

## How it fits

- **Memory:** 76 of the 86 bytes a room has. The pile is six regions of five bytes; five is the most that are ever waiting, at any setting. Which points are in the region is 32 bits.
- **The points:** 128 bytes a set, in ROM. A point's kind is bit 0 of its column, since columns are even.
- **The strings** are in the shared data slice, drawn by `DataStr` in the fixed slice. The room's own 2K slice has 56 bytes left.

## Must reproduce

`tests/test_tree.py` asks each question by joystick, and after every one compares the count of questions and every dot of the picture with the model, and at the end both scores:

- CLUMPS; ICED with STOP and with ASK; SLOPE at DEPTH 5 both ways; NOISY at DEPTH 1;
- NOISY at DEPTH 5 with ASK, by AUTO; the three lines of text; RESET;
- every frame 262 lines, no read or write out of bounds.

## Not yet

- **Reading the tree as its questions**, a text page, which `06-more-rooms.md` called the point of trees. The picture shows where the cuts are and not their order.
- **Placing your own points.** As in K-Means Stepper, it needs a way for a room to keep data in the cartridge's RAM.
- **A staircase on SLOPE.** The plan promised one. Cutting in halves gives a comb of lines, mostly upright. The count of questions makes the point; the picture does not.
- Sound.
