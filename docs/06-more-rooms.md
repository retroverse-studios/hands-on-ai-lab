# More rooms: Mandelbrot's shortcuts, a decision tree, a tiny language model, and more words

**Status, 2026-11-29:** proposed, from Michael's questions. The language model has had its desktop experiment (`notebooks/atari_titles_gpt.ipynb`); nothing else here is built or measured. Every speed is an estimate from the measured multiply (119 cycles) and frame budget (about 5,000 cycles a frame with the picture on, about four times that with it off).

## Mandelbrot, with shortcuts as a knob

**Built, with Known shapes and Mirror.** `rooms/mandelbrot.md` is what was built. The speeds below were estimates; measured, a multiply with its bookkeeping is about 600 cycles and the console does 530 a second.

No floating point is needed. Numbers are 16-bit whole numbers with 12 bits after the point. An iteration is three squarings, because x times y comes from (x+y)² − x² − y², and squares come from the table the lab already has.

Done the plain way, every dot costs up to the iteration limit. The shortcuts, each a setting so the player can see what it saves:

| Shortcut | What it does | What it saves |
|---|---|---|
| **Known shapes** | Two quick tests say whether a dot is inside the big heart shape or the circle to its left. Those dots are in the set, with no iterating | The inside dots are the costly ones: each runs to the limit. In the opening view they are about a fifth of the picture and most of the work |
| **Mirror** | The set is the same above and below the middle line. Work out one half and copy it | Half, when the view straddles the line |
| **Coarse first** | Draw one dot in every 8 by 8 square, then 4 by 4, then 2 by 2, then all | Nothing in total. But a rough picture appears in seconds and sharpens while you watch |
| **Boxes** | Work out only the edge of a box. If the whole edge agrees, fill the box without working out its middle. If not, split it in four and try again (Mariani and Silver's method) | Most of the picture, where it is plain inside or plain outside |
| **Stuck in a loop** | A dot inside the set falls into a repeating cycle. Notice the repeat and stop early | Inside dots the known shapes miss, deep in zooms |
| **Draft** | 8-bit numbers in place of 16 | Several times faster, and rough. For finding a place to zoom |

The room shows a count of multiplies done, so the lesson is on screen: the same picture for a fraction of the work, because the search was smarter, not the machine faster. That is why it sits in Search and shape.

**Its moment:** draw the opening view with every shortcut off, and note the count. Turn Boxes and Known shapes on and draw it again: the same picture, dot for dot, for a small part of the count.

Boxes can be wrong: a thin thread of the set can cross a box without touching its edge. That is worth showing too, as a second beat, if a view that does it can be found.

## Decision tree: a new room

**Built, in early build 0.5.** `rooms/decision-tree.md` is what was built and where it differs from this plan: 32 points a set, a STUCK knob in place of "fewest points", no page of questions yet, and no staircase on the slanted set.

Two kinds of point on the map, and a machine that separates them by asking yes or no questions about one measurement at a time: "is the day hotter than 40?" Each question is a straight line across or down the picture, which suits the 96 by 80 screen exactly.

**It steps.** A decision tree is built by a search, and every stage of the search can be shown:

1. **Try.** A line sweeps across the region, then down it. At each place the machine counts how many points would be on the wrong side. A bar shows the score.
2. **Choose.** The best line stays.
3. **Recurse.** Each side becomes its own region, and the same happens there.

Fire does one split. The step switch shows the sweep itself. Auto-run does the lot. The sums are counts and comparisons, with no multiplying, so it is quick: about 60 points, tried at about 60 places on 2 axes, is some 7,000 small steps a split.

After it is built, a text page prints the tree as its questions, which is the point of trees: you can read the machine's reasoning.

**Four built-in sets, each with its own lesson, plus placing your own points:**

| Set | What happens |
|---|---|
| **Two clumps** | One question does it |
| **Diagonal** | The classes divide along a slope. The tree can only cut straight across or down, so it builds a staircase: many questions for what one neuron does with one line |
| **Iced or hot** | The XOR pattern again. The first question looks useless, because no single cut improves the count, so a tree that stops when nothing helps gives up. A tree that asks anyway solves it with its second question. One neuron never could |
| **Noisy** | Turn DEPTH up and every stray point gets its own little box: 100% on the points it was built from, worse on fresh ones. The Rigged exam room's lesson, in boxes |

Knobs: DEPTH, the fewest points a region may hold, and which set.

**Its moment:** the diagonal set. The staircase needs a dozen questions and is still rough, where Dividing line (then called One neuron) draws the line at once. Then Iced or hot, where the tree wins and the neuron loses. No method is best everywhere, which is Technique Picker's lesson without the reading.

## K-means: yes, it steps

As the toy does: fire alternates **assign** (each point joins its nearest centre, shown by spokes) and **move** (each centre goes to the middle of its points). A count of points that changed sides, and CONVERGED when none did. Auto-run is a setting. Already in `03-lab-plan.md`.

## A tiny language model

**Built, as Tiny GPT.** `rooms/tiny-gpt.md` is what was built. Steps 2 and 3 below are done; it runs at about 2.1 seconds a letter, not 1.

Michael asked whether a small language model is pushing the 6507 too far. It is not, if the model is small and the console only runs it.

**What exists.** Andrej Karpathy's microgpt is a complete GPT in 200 lines of Python, trained on 32,000 names, letter by letter, with 27 tokens. It invents plausible names. A 260,000-parameter story model has been run on a Commodore 64 with a 2 MB memory expansion (llama2.c64, Maciej Witkowiak, 2025), very slowly. Microsoft's BitNet b1.58 uses weights of only −1, 0 and +1, so its matrix sums need almost no multiplying, only adding and subtracting. That last one matters here: the 6507 cannot multiply.

**The honest line.** The console **runs** the model. A desktop **trains** it, and the weights go in the ROM like the font does. That is the opposite of Iced or hot, which learns on the console, and the room must say so on screen. Training a transformer on the console is out of reach.

**What fits.** A model's cost is about one multiply-and-add per weight for each letter it writes.

| Model | Weights | Time per letter, picture on | What it could write |
|---|---|---|---|
| microgpt-sized, letters | about 4,000 | about 1 second | Made-up names: new Atari game titles, in the style of the real ones |
| Larger, letters | about 50,000 | about 10 seconds, 3 with ternary weights | Short lines from a small vocabulary |
| Larger, whole words | about 50,000 | about 10 seconds a word | The same, five times quicker per line |

ROM is not the limit: 100K holds 100,000 8-bit weights or 400,000 ternary ones. Time is. It types like a slow teletype, and as with Mandelbrot that is part of the show.

**What to make it write.**

- **Atari game titles.** Trained on the list of real 2600 titles, it invents new ones. Small, on theme, and the right size for a microgpt. First choice.
- **Poetry.** The forgiving kind of writing: nobody expects a poem to be exactly right. A few hundred words of vocabulary and short lines. Second, and needs the larger model.
- **Atari history or facts.** It will state wrong things with confidence. That is not a fault to hide: it is the Next Token toy's lesson, running on the console.
- **6502 code.** No. Code has to be exactly right and a tiny model is roughly right. It would produce things that look like code and do not assemble.

**The catch, to be faced before building.** At 4,000 weights a table of which letters follow which two letters (Shannon's method, already a planned room) may write names just as well, far faster. So the room cannot claim the transformer is better. What it can show is that it is the same kind of machine as the large ones, small enough to watch: its attention drawn as lines from the letter being written back to the letters it is looking at.

**Its moment, proposed:** the same opening letters given to the counting table and to the tiny transformer, side by side. Then a prompt longer than the table can remember, where only the transformer still uses the start of the line. Whether a model this small shows that is not known, and is the first thing to find out.

**How it is being done, as the network was:**

1. On a desktop: train small models on the titles and compare them honestly with the counting table. **Done, below.**
2. Write the model's arithmetic in whole numbers as a specification, the way `04-maths-spec.md` does.
3. Then the 6507 code, checked against the model letter for letter.

It belongs last in the Words theme, after Nearly English and Next word, as the room they lead up to.

### The desktop experiment, 2026-11-29

`notebooks/atari_titles_gpt.ipynb` trains the model and runs in about 12 seconds on a laptop. Michael chose Atari game titles. The data is `data/titles.txt`: 671 names of 2600 games from 1977 to 1992, taken from the Stella emulator's game database by `tools/make_titles.py`.

| Model | Bits per letter on 67 unseen titles (lower is better) |
|---|---|
| Pure guessing | 5.25 |
| Letter table, looking back 1 letter | 3.78 |
| Letter table, looking back 2 | **3.51** |
| Letter table, looking back 3 | 3.59 |
| Tiny GPT, 4,688 weights | **3.52** |
| The same with 8-bit weights | 3.52 |
| The same with ternary weights, converted after training | 4.44 |

What that says:

- **The GPT and the counting table tie.** The catch above was right. With 600 titles, counting is as good as a transformer, and the test set is too small for a gap of 0.05 to mean anything. A model four times the size (15,520 weights) scored the same.
- **8-bit weights cost nothing.** The whole model is 4,688 bytes of cartridge.
- **Ternary weights, converted bluntly, wreck it.** A good ternary model has to be trained as one. Not needed at this size: 4,688 multiplies a letter is affordable.
- **No normalisation layers are needed.** That removes the square roots and divisions the 6507 would have struggled with.
- **Neither copies.** Of 300 titles from each, none was a real one.
- **What they write** is nonsense with the right flavour. The GPT at a low temperature: SKY HOOW, SPACE PACK, MANG QUEST, STAR SEERS. The table: SPACE RAZZAX MANGLE, MARIN FENNIA DIVER, QUELORD SUPED RIDER.

So the room is honest only as a pair, which is what Michael asked for: **the Shannon table and the GPT side by side, given the same start**, with the score shown. The lesson is not that the new machine wins. It is that at this size it does not, and that the difference between this and the large models is scale: 4,688 weights against hundreds of billions, and 600 titles against much of the internet.

More titles would help the GPT more than the table. Adding the 2600's later homebrew games, or arcade and other consoles' titles of the same years, could give several thousand. To try.

## More rooms about words

Michael asked for other language ideas, knowing it risks growing the list. Each of these is small, and most reuse one mechanism, picking words from lists with the joystick, which ELIZA needs anyway.

| Room | What it is | Its moment | Cost |
|---|---|---|---|
| **Good or bad** (sentiment; built, `rooms/good-or-bad.md`) | Every word in a list has a weight. Build a phrase; a needle swings by the sum. It is the Perceptron room with words for inputs | Build NOT GOOD. The needle says positive: the model adds up words and has no idea of order. Then let it learn from your thumbs up and down, on the console, and watch which words it blames | Small. No desktop training needed if it learns on the console |
| **Real or fake** (the game classifier; built, `rooms/real-or-fake.md`) | A title appears. Was it a real Atari game, or did the Tiny transformer make it up? You guess, then a small classifier guesses, and the scores are kept | Real titles are stranger than the fakes: TAX AVOIDERS, CHASE THE CHUCK WAGON and JOURNEY ESCAPE were all sold. And one room's output is another room's test, which is the idea behind generator-and-judge training | Small. The labels are free: the real list, and whatever the generator writes |
| **Tokens** (byte-pair merging, stepped; built as Word pieces, `rooms/word-pieces.md`) | The titles as letters. Each step finds the commonest pair of neighbours and glues it into one new token: S+P, then SP+A, until SPACE is one piece | Language models do not read letters or words. They read pieces like these, which nobody designed | Small: counting only. A good room before the Tiny transformer |
| **Word map** | A hundred words as points on the screen, placed by a desktop-trained model so that similar words sit together. Pick one and its neighbours light up | Nobody told it that KING and QUEEN are related, or which way "bigger" points | Medium. Needs word vectors from an open set, squashed to two dimensions, and squashing loses much of the effect. To test on a desktop first |

A classifier of titles by kind of game (space, sports, maze) would need each title labelled by hand, and the Stella list has no such labels. Real or fake gets the same idea across with labels that cost nothing.

**On size.** These, the Shannon rooms, ELIZA and the transformer with their word lists are a cartridge's worth by themselves. If the lab passes 128K, the clean split is a second cartridge, *Hands-on AI Lab: Words*, rather than a bigger one that Gopher2600 cannot check. Not decided.

## The Atari as a terminal

Michael asked whether an ethernet adapter exists, to use the console as a dumb terminal. There is something better, and he owns it.

- **PlusCart.** It has WiFi, and a set of calls named PlusROM that a cartridge program can use: write bytes to a send buffer at `$1FF0`, send with `$1FF1`, then read the reply from `$1FF2`, with its length at `$1FF3`. The cartridge's own processor does the networking and sends the bytes as a web request to an address named in the ROM. It was made for online high-score tables. Gopher2600 and Javatari emulate it. The browser player here (Stellerator) does not, as far as I know.
- **History is on its side.** In 1983 the GameLine cartridge put a modem in a 2600 to download games by telephone. The company behind it later became America Online.
- **Getting text in.** The joystick word-picker, Atari's keyboard controllers, or Michael's own Speech to Atari 2600 project, which is at the planning stage.
- **Reading it.** 24 characters by 13 lines is enough for a short chat.

So a proof of concept is: type or pick a line on the Atari, the PlusCart sends it to a small web service, the reply scrolls up the screen. The service could be anything, a language model included.

**Where it sits.** This is the opposite of the lab's rule. In the lab the console does every sum. Here it does none: it is a screen and a keyboard for a machine elsewhere, and the PlusCart's ARM does the networking. That is not a reason to skip it, but it should be its own small project and say plainly what it is, not a room of the lab. It also makes a strong ending to a talk: the same console running a 4,688-weight model of its own, then talking to one millions of times larger.

To check before building: whether PlusROM works together with 3E on the PlusCart, the exact request format, and the limits on message size. The details above are from forum posts and Gopher2600's documentation.
