# A small neural network: the plan

**Status, 2026-11-29:** steps 1 to 3 below are done. `04-maths-spec.md` is the exact arithmetic, and it runs on the 6507 in a test harness, matching the Python model to the bit. The cartridge parts of this page (4K, Superchip) are replaced by `03-lab-plan.md`.

## What Michael asked for

> Was even thinking of a simple small (very small neural networks) like the one I seen that show how it learns 'xor' but perhaps a more relatable idea, drink solutions or something, okay for any version of the 2600, 4k 8k, some clever bank switching solutions, perhaps even the superchip, and maybe the arm chip but that kinda feels like it cheating.

## Why XOR is the classic

XOR means "one or the other, but not both". A single artificial neuron can only draw one straight line to split yes from no, and XOR's yes answers sit in opposite corners, so no single line separates them. Minsky and Papert made this point in 1969, and it helped stall neural network research for over a decade. Add a hidden layer of two or three neurons and the network can draw two lines, and it learns XOR. That is the whole lesson, and it is a good one, because people can see it happen.

## Making it about drinks

Two puzzles have exactly XOR's shape, and anyone gets them without explanation.

**Iced or hot.** The weather is hot or cold. The drink is iced or hot. You enjoy an iced drink on a hot day and a hot drink on a cold day. The other two are wrong. With the inputs taken as "how hot is the day" and "how hot is the drink", this is exactly XOR (`04-maths-spec.md`).

**Milk or lemon in tea.** Milk is nice. Lemon is nice. Both curdles. Neither is bland.

I would use iced or hot. Nobody argues with it, and the inputs work as amounts as well as yes or no: "how hot is the day" and "how cold is the drink" become the two axes of the picture below.

Then a second, bigger cartridge in the same spirit, **the drink mixer**. It offers a drink built from five or so switches (hot day, morning, ice, sugar, coffee). You give it thumbs up or thumbs down. After each rating it trains on every rating so far, and soon it starts guessing your answer before you give it. The score is how often it guesses right. This is where it stops being a textbook example and starts being "it learned what I like".

## What the screen shows

- **The map.** A 16 by 16 grid. Across: how hot the day is. Down: how iced the drink is. Each square is shaded by what the network answers for that mix. At the start it is mush. As it learns, two opposite corners light up and the other two go dark, with a curved boundary between them. This is the picture that makes XOR click. It needs 32 bytes of RAM and draws with the playfield, so it fits a plain cartridge.
- **The four test drinks**, each with the network's current answer and a tick or a cross.
- **A count of training rounds** and a count of mistakes.
- **The network itself**, as two inputs, a hidden row and one output, with each weight shown as a bar. Optional. The map matters more.

Controls: fire starts and pauses training. The joystick moves a cursor on the map to ask about any one mix. Reset throws away what it learned and starts again from random weights. Game Select switches between **one neuron** and **with a hidden layer**, so the player can watch one neuron fail forever and then watch three succeed. A difficulty switch turns on a turbo mode that blanks the screen between updates, which gives about four times the computing time.

## The maths on a 6507

The 6507 cannot multiply and has no fractions. So:

- Fractions are whole numbers standing in for fractions. An activation is 0 to 255, meaning 0 to 1. A weight is a signed 16-bit number where 256 means 1.0.
- The squashing curve every neuron uses (the sigmoid) is a 256-byte table in ROM. No maths at run time.
- Multiplying is a routine of shifts and adds, or a faster one built on a table of squares if there is ROM to spare (roughly 1K of table).
- The network is tiny. Two inputs, two hidden neurons and one output is 9 weights, which is 18 bytes. It fits in the console's own 128 bytes with room left over.

The real risk was that this kind of coarse whole-number arithmetic stops the network learning. So I tested it. `sims/xor_fixed.py` trains the iced-or-hot network with exactly the integer sums a 6507 would do, from 100 different random starts:

| Hidden neurons | Learning rate | Learned XOR | Median rounds (all four drinks each) |
|---|---|---|---|
| 2 | 2 | 100 of 100 | 1,498 |
| 2 | 4 | 100 of 100 | 740 |
| 2 | 8 | 100 of 100 | 376 |
| 3 | 8 | 100 of 100 | 369 |

Two cautions. "Learned" here means every answer was on the right side of halfway, which is a lenient test. And a 2-2-1 network is known to get stuck sometimes with real fractions, so 100 of 100 is better than I expected and worth a second look with a stricter test.

**Speed, estimated, not measured.** One training step on one drink takes about 23 multiplies. At something like 250 cycles a multiply, plus bookkeeping, that is about 6,000 cycles. A frame has about 5,000 cycles spare while a picture is on screen. So roughly one step a frame, 60 a second, and the median 1,500 steps takes about half a minute. Turbo mode would cut that to under ten seconds. Half a minute is a good length to watch. If the multiply turns out slower, the show is just longer.

## Which cartridge

| Cartridge | What it adds | What it would carry |
|---|---|---|
| **4K**, no extra RAM | Nothing. The console's 128 bytes and 4K of ROM | The iced-or-hot network, one neuron versus a hidden layer, the map. This is the one to build first |
| **8K, F8** bank switching | A second 4K of ROM | Room for the faster multiply table, a title screen, sound |
| **8K + Superchip, F8SC** | 128 more bytes of RAM, read and written at separate addresses because the cartridge cannot tell a read from a write | The drink mixer. A 5-input network is about 30 weights, 60 bytes, and 32 stored ratings and the map take another 64. That does not fit in 128 bytes alongside everything else. With the Superchip it does |
| **16K + 2K RAM, E7** | What B3/S23 is built on, with the 96 by 80 picture | A later "AI lab" cartridge with the network beside flocking, Mandelbrot and hexapawn from `01-ideas.md` |
| **ARM in the cartridge** (CDFJ, DPC+) | A processor dozens of times faster than the console's | Not this project. Michael is right that it feels like cheating. The point is that a 1977 console can learn XOR, and with an ARM the console only draws the picture |

All three non-ARM formats were made in the early 1980s. Atari sold Superchip cartridges, and M-Network sold E7 ones. So "this could have run in 1983" stays true for everything in the plan.

The 4K version is also the best story: the whole learning machine lives in the console's own 128 bytes of RAM, and uses 18 of them for what it knows.

## Order of work

Each step ends with something that can be checked.

1. **Desktop model.** Done in part. Tighten `sims/xor_fixed.py` into the exact recipe the 6507 code must follow, down to the rounding, and make it print the weights after each step. That becomes the answer key.
2. **Multiply routine.** Write it, time it with the atari-2600 checker, and replace the speed guess above with a number.
3. **Training on the 2600 with no picture.** Run the training loop and use the checker's `--watch` to read the weights out of RAM. They must match the desktop model step for step.
4. **The map and the test drinks.** The playfield picture and the 4 answers.
5. **Controls and modes.** One neuron versus a hidden layer, the cursor, Reset, turbo.
6. **Title, sound, polish.** A blip for each mistake perhaps, and a chord when it gets all four right.
7. **The drink mixer** on F8SC, as its own cartridge.

Steps 1 and 2 can be done while B3/S23 is being finished, since neither touches it.

## What others have done

A search on 2026-11-29 found no neural network trained on a 2600. On other 6502 machines, James Randall trained an XOR network in 16-bit whole-number arithmetic on a BBC Micro, and Gururise trained one on a Commodore 64 in about a minute. Both had far more RAM than 128 bytes. `sources.md` has the links. The search was quick, so a more careful one belongs before anything is published.

## For Michael to decide

- Iced or hot, or milk and lemon.
- Whether this joins or replaces the first three in `01-ideas.md`. I would put it first: it is the most "AI" of all of them, and the 4K version is small.
- Its own 4K cartridge, or a room in a later lab cartridge. I would do both: the 4K one first as its own thing, and the lab later.
- No ARM. I have written it as proposed in `decisions.md`.
