# Next word: room specification

**Status, 2026-11-30:** built, after early build 0.5, from AI Toys' Next Token (`../../ai-toys/next-token/`), with its tables and its dice. The model is `sims/nextword_model.py`.

## The one thing it teaches

**A language model gives odds for the next word and rolls dice over them.** It weighs; it does not know. A wrong answer is the same process as a right one, a roll that came up on a smaller bar.

## The "wait, what?" moment

> The capital of Australia is: fire, CANBERRA., 62%. Fire for the same prompt again, and fire: SYDNEY., the second bar, 24%. The chart never changed. Sydney sat there at 24% all along, and one roll in four comes up Sydney.

Then the other prompts. "2 + 2 =" is 4 at 97%: that is what knowing looks like from inside. "Last quarter our revenue grew by" spreads its odds over eight numbers, each as confident as the last, and none from anything. The first roll for "the opposite of up is", with the toy's own dice, is NORTH., at 1%.

## The screen

![The first roll: Canberra](../../assets/nextword-canberra.png) ![The same prompt again: Sydney](../../assets/nextword-sydney.png)

- **The sentence**, four lines at the top: the prompt, then the words picked, wrapped at spaces.
- **The chart:** the next word's first three choices and the rest together (`5 OTHERS`), or all of them if there are four. Each a label, a bar (32 dots for 100%) and its percent; `<1%` for a share that rounds to nothing.
- **The mark**, `>`, on the row picked, once the sentence has ended.
- **The status line:** `PICKED NO. 2 AT  24%`, the pick's place among the words and its odds; before a roll, `FIRE: THE NEXT WORD`.
- **The knob line:** `HEAT 1`, and what fire will do, `FIRE: SAMPLE` or `FIRE: AGAIN`.

## Controls

| Control | What it does |
|---|---|
| Fire | Roll for the next word; once the sentence has ended, the same prompt again |
| Up, down | Another prompt, of five |
| Left, right | HEAT down or up: 0, 0.5, 1, 2 |
| Reset | Every prompt's dice from the start, HEAT 1, the first prompt |
| Select | Back to the menu |

The room takes a push only when it has finished drawing, a fraction of a second.

## The model, and what the console does

- **The tables are the toy's**: five prompts, the words that can follow each with their weights, and a second table after the revenue figures and the languages. Weights are kept in thousandths, 620 for 62%. The words are uppercase, and a chart label is ten characters at most, taken from the word's text: CLOUD for ", driven by cloud demand.".
- **HEAT is the toy's temperature**, softmax(ln w / T), which is w to the power 1/T, scaled. The console works out each word's share itself: at 1 the weight; at 0.5 its square; at 2 the square root of 65,536 w, two bits at a time; at 0 the first word alone, which in every table is the largest. Each share's percent is 100 v / S, rounded, worked out a bit at a time.
- **The dice are the toy's**: mulberry32, one stream for each prompt, seeds 26, 40, 41, 42 and 43, each roll in 32 bits with two 32-bit multiplies. The word picked is the first whose running total of shares passes (u S) / 65,536, u the roll's top 16 bits: the toy's "u below the running total", to 16 bits of u. Going to another prompt and back leaves each prompt's dice where they were, as in the toy, so the Canberra, Sydney pair comes up on every console.

## How it fits

- **Two slices:** the room's (the sentence, the chart, the text) and its words' and sums' (the tables, the words' texts, the shares, the percents and the dice), called through `Far`.
- **Memory:** 77 of the 86 bytes a room has. In the cartridge's RAM: the sentence, each word's share, and the five prompts' dice.
- **Units**, measured with `make run`: ten characters copied into the sentence, 20 ticks; a line found, 6 (16 at most, by counting); a share, 28, the square root 22 of it; a chart row's percent and bar, 25; a piece of the picture, 29; a step of a roll, 19.

## Must reproduce

`tests/test_nextword.py` drives the room by joystick beside the model: at each push, the sentence, every label, percent and mark, every dot of the bars, the status and knob lines are the model's; the capital of Australia's first roll is Canberra and, the same prompt again, Sydney; three rolls on each prompt; two on each at every HEAT; the prompts wrapping round; RESET and Canberra again. Every frame 262 lines.

## Not yet

- **HEAT between the steps**, as the toy's slider allows: 1.5, 0.75.
- **The toy's verdict**, "a 24% chance lands about one time in four", which the status line only implies.
- Sound, and colour for the picked bar.
