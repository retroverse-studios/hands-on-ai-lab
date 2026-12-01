# Good or bad: room specification

**Status, 2026-12-01:** built. Not from AI Toys; the plan's Good or bad (`06-more-rooms.md`). The model is `sims/words_model.py`. It is on the map's island Words.

## The one thing it teaches

**A model that adds up words cannot read.** Each word has a weight, and a phrase is good or bad by the sum. It has no idea of order, so NOT GOOD is NOT plus GOOD. Taught by thumbs up and down it learns, as the perceptron does, only from its mistakes, and some things it can never learn: no weights get GOOD, BAD, NOT GOOD and NOT BAD all right.

## The "wait, what?" moment

> Fire from the help page. Push up nine times to put NOT in the first place, right, then up once for GOOD: NOT GOOD. The needle swings right: `SAYS GOOD  +2`. NOT is worth 0, so NOT GOOD is just GOOD. Teach it: fire, then down, for BAD, twice. Now NOT is -2 and GOOD is 0, and NOT GOOD says BAD. But GOOD on its own now says ???. Teach it GOOD is good, and NOT BAD is good, and round again: it gets two or three of the four right, never all four. NOT would have to be worth less than nothing and more than nothing at once.

The same wall as Dividing line on the drinks: one neuron draws one straight line, and a sum of words is one neuron.

## The screen

![NOT GOOD says GOOD](../../assets/words-notgood.png) ![After two lessons](../../assets/words-taught.png)

- **The twelve words** and their weights, two to a line: GOOD +2, BAD -2, GREAT +3, AWFUL -3, FUN +2, DULL -2, LOVE +3, HATE -3, and NOT, VERY, GAME and MUSIC at 0. A `>` marks each word in the phrase.
- **The meter**, BAD at the left, GOOD at the right: a needle at the score, -10 to 10 shown.
- **The phrase**, four places of five letters, `.....` for an empty one, the cursor under the place being changed.
- **The verdict line:** `SAYS GOOD  +2  TAUGHT  0`, or, while it waits for yours, `UP: GOOD     DOWN: BAD`.

## Controls

| | Building the phrase | Asked for your verdict |
|---|---|---|
| Left, right | The place to change | |
| Up, down | Its word: the next or the last, round through empty | Up: GOOD. Down: BAD |
| Fire | Ask me | Never mind |
| Reset | The weights as they started; the phrase stays | The same |
| Select | Back to the map | Back to the map |

## The model, and what the console does

- **The score** is the sum of the phrase's words' weights, a word counted as often as it appears. Above 0 is GOOD, below 0 BAD, 0 is ???.
- **Teaching** is the perceptron's rule. If it said what you say, nothing changes. If it was wrong, or could not say, each word of the phrase moves one step your way. The weights stay within -9 and 9.
- **The four phrases** cannot all come out right: that needs GOOD above 0, BAD below, NOT + GOOD below and NOT + BAD above, so NOT below -GOOD, which is below 0, and above -BAD, which is above 0. The model checks it by teaching all four 50 times over.

## How it fits

- **Two slices**, the room, with 778 bytes spare, and its text. On the 256K cartridge.
- **Memory:** 53 of the 86 bytes a room has.
- **No sums worth the name**: an addition per word, and text. The room is about what the sum cannot do.

## Must reproduce

`tests/test_words.py` drives the room by joystick beside the model. After every push, once the room's work is done, every line of text, the meter and its needle, the cursor, the weights and the phrase are the model's. It covers NOT GOOD saying GOOD, the four phrases taught for three laps, asking and not, RESET, every word in a place both ways round the list, and two lessons that contradict each other until a weight stops at 9. Every frame is 262 lines.

## Not yet

- **A word you could not express**: BUT, which should matter more than a sum lets it.
- **More words**, and phrases from real reviews.
- **A model with pairs of words**, NOT GOOD as one feature, which can learn all four.
