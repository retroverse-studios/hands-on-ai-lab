# Hands-on AI Lab: every idea on one cartridge

The name matches Michael's Python package, Hands on AI. Accepted 2026-11-29.

**Status, 2026-12-01:** every room here built, 36 in all (decision 61). First written 2026-11-29, when nothing was built. This takes every idea in `01-ideas.md` and `02-neural-net-plan.md`, adds a few, and puts them behind one menu. The aim is that you play with each one rather than just watch it.

## What Michael asked for

> I want the complete set of all the AI ideas, so a menu system etc. Where possible some way to set parameters or weights, so not just sit and watch.

## The shape of it

**Update, 2026-12-01:** the menu is now a map of islands, one theme each: five at first (decision 52), six once the last eight rooms came (decision 61), `rooms/the-map.md`.

A title, a menu of rooms grouped by theme, and in each room the same three things:

1. **A picture**, the thing running.
2. **Knobs**, a line of text at the bottom showing one setting at a time: `SEPARATION  < 3 >`. Change it and the picture responds at once.
3. **A hand in it** where the room allows. A cursor that places dots, draws walls, moves corners, chases birds or asks the network a question.

Every room starts with a demo setting that does something good on its own, so nobody faces a blank screen.

Every room also follows four house rules taken from Michael's AI Toys (`05-ai-toys.md`): one idea per room, playable in 90 seconds, a named "wait, what?" moment written in its spec, and a spec per room.

## One way to drive every room

If every room uses the same controls, learning one teaches them all.

| Control | What it does in every room |
|---|---|
| Joystick, running | Moves the room's cursor, or the hawk, or the probe |
| Fire | Pause. While paused, left and right choose a knob and up and down change it. Fire again to run |
| Reset | Start the room again with the knobs as they are |
| Select | Back to the map |
| Left difficulty switch | Speed. B: show every step. A: turbo, the picture blanks between updates and the work goes about four times as fast |
| Right difficulty switch | Step mode. A: one step per push of fire, with the numbers shown. This is how you follow a neural network learning one sum at a time |

Setting weights by hand is one knob mode in the learning rooms. The network stops learning, the knobs become its weights, and the picture shows what your weights do. Then you hand it back and watch it fix them.

## The rooms

Five themes and a sixth for the machine itself. "Knobs" are numbers you set. "Hands on" is what the cursor does. Rooms marked new were not in the earlier lists.

### Machines that learn

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Dividing line** (planned as One neuron; a perceptron; built, `rooms/dividing-line.md`, without the second mode) | Two kinds of dot and a line that moves to split them. A second mode from AI Toys' Perceptron: three inputs, three weights, a threshold, and APPROVED or REJECTED | Learning rate. Its two weights and bias, by hand | Place your own dots of either kind, including a set it cannot split |
| **Iced or hot** (XOR network) | `02-neural-net-plan.md`. The map of answers lights up two corners as it learns | Hidden neurons 0 to 3, learning rate, the puzzle (AND, OR, iced or hot). All 9 weights by hand: can you solve XOR yourself? | Probe any mix on the map and read its answer |
| **The drink mixer** (built as one neuron, `rooms/drink-mixer.md`) | It offers drinks, you rate them, it learns your taste and starts guessing | Learning rate, hidden neurons, how many past ratings it remembers | Your thumbs up and down are the training data |
| **Matchboxes** (hexapawn, noughts and crosses; hexapawn built, `rooms/matchboxes.md`) | You play it. It starts out playing at random and strikes out the moves that lose. Gardner's hexapawn machine, Michie's MENACE | Reward and punishment sizes, which game. Let it play itself N games | You are its opponent. View and edit its bead counts |
| **Mouse in a maze** (Q-learning, new in this form; built, `rooms/mouse-in-a-maze.md`, without drawing walls) | A mouse learns a maze by trial and error, and arrows show its best move from each square | Exploration rate, learning rate, reward for cheese, penalty for traps | Draw the walls, place the cheese and traps, move the cheese and watch it relearn |
| **Memory that repairs** (Hopfield network; built, `rooms/memory-that-repairs.md`, with 16 pictures drawn in, not by you) | Teach it a few 8 by 8 pictures. Show it a damaged one and it settles to the nearest clean one | How many pictures it holds. Past about one per seven cells it breaks, and that is worth seeing | Draw the pictures, then draw the damage |
| **K-means stepper** (from AI Toys; built, and rebuilt with five sets and placing, `rooms/k-means-stepper.md`) | 60 points, k centres, and a mark for each point's group. Step: assign, then move. Two starts both converge, and disagree on 10 of 60 points | k, which start (A, B, C) | Place your own points and centres |
| **Decision tree** (new, `06-more-rooms.md`; built, `rooms/decision-tree.md`) | Two kinds of point, separated by yes or no questions, each a straight line across or down. It steps: a line sweeps, the best stays, each side repeats | Depth, what to do when no question helps, which of four sets | Place your own points. Read the finished tree as its questions |
| **Ball on a slope** (Gradient Descent, from AI Toys; built, `rooms/ball-on-a-slope.md`, with its curve, step sizes in eight steps) | A ball steps downhill on an error curve. Dropped in one place it settles in a shallow valley, in another the deep one | Where to drop it, step size | Drop it anywhere |
| **Best fit** (planned as Squares; from AI Toys; built, `rooms/best-fit.md`) | Each point's error drawn as a literal square. Your line against the machine's | None | Your line's two handles, one paddle each |
| **Twenty questions** (the Animal game, new; built with lists for your words, `rooms/twenty-questions.md`) | It guesses an animal by yes or no questions. When wrong, it learns your animal and a question that tells it apart | None | You answer. New animals and questions are picked from lists in ROM, since there is no keyboard |

### Simple rules, lifelike results

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Life** (Conway, from B3/S23; built at 96 by 64 with seven seeds and drawing, `rooms/life.md`) | Conway's Game of Life, at 96 by 80 dots or at 40 by 38 blocks, B3/S23's two engines | Speed. Edges that wrap or walls. A library of patterns. The rule's 18 bits (which counts of neighbours give birth, which let a cell survive): B3/S23 is Conway's, B36/S23 is HighLife, B2/S0 is Seeds. To check: B3/S23's engines are built for the one rule, so the rule knob needs a second, slower engine that takes any rule | Seed it: draw your own cells with the cursor, in both sizes, as B3/S23 already lets you |
| **Flock** (Reynolds' birds) | Sixteen or so birds that keep apart, line up and stay together | The strength of each of the three rules, how far a bird sees, top speed, flock size | You are a hawk and they scatter from you |
| **Langton's ant** (built, `rooms/langtons-ant.md`, two colours only) | An ant that turns by the colour it stands on, and after a long mess builds a road | The rule as a string of L and R (LLRR, RLR...), number of ants | Place ants, paint cells |
| **One-line worlds** (rule 30, rule 110; built, `rooms/one-line-worlds.md`) | A row of cells scrolls down the screen, each row made from the one above | The rule's 8 bits, each shown as a little picture of three cells and the cell they make. Flip any one. These are the rule's weights in all but name | Set the first row by hand |
| **Wires and brains** (Wireworld, Brian's Brain; built, three worlds, `rooms/wires-and-brains.md`) | Electrons flowing through drawn circuits, or Brian's Brain's restless patterns | Which rule, speed | Draw wires, diodes and gates |
| **Breeding** (Dawkins' biomorphs, new; built, `rooms/breeding.md`, without the mutation size knob) | Nine little creatures on screen. Pick the one you like. It has eight children, each a little different. Repeat | Mutation size | You are the selection. This is the most hands-on room of all |

### Chance and belief

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Darts for pi** (built, `rooms/darts-for-pi.md`) | Darts land in a square with a circle in it, and the estimate of pi settles | Darts per frame | Bet a number before it settles |
| **Peg board** (Galton; built, without the rows knob, `rooms/peg-board.md`) | Balls fall through pegs and build a bell curve | Rows of pegs, the chance of bouncing left, so you can lean the curve | None |
| **Random walkers** (built, sixteen walkers, `rooms/random-walkers.md`) | Walkers leave the middle and spread | Number, lean in each direction | None |
| **Twelve steps** (built, `rooms/twelve-steps.md`, Drift Compounds from AI Toys, with its runs) | A hundred beads down a 12-step track. At 95% a step, 54 arrive right and 46 silently wrong | Reliability per step, reviews | Place the reviews |
| **Biased coin** (Bayes; built, `rooms/biased-coin.md`) | A coin of hidden bias is tossed, and a curve of belief about its bias narrows | How sure you are before the first toss, and what you believe | Toss it with fire. In two-player mode one player sets the hidden bias |

### Data and doubt (from AI Toys)

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Threshold dial** (built, `rooms/threshold-dial.md`, with the toy's data) | Two histograms, good units and faulty ones, and a threshold. The best headline accuracy ships 29 of 50 faults, and flagging nothing scores 95% | The threshold | None |
| **Datasaurus** (built, `rooms/datasaurus.md`) | Thirteen shapes with the same means, spreads and correlation | Which shape | None |
| **Mean vs median** (built, `rooms/mean-vs-median.md`) | Twenty-one salaries. Raise the owner's: the mean runs off, the median stays | The owner's pay | None |
| **Rigged exam** (Overfit, from AI Toys; built, `rooms/rigged-exam.md`, with its points) | Nearest neighbours. At k = 1, 100% on the training data, islands round every noisy point, and the test score falls | k, show the test data | None |

### Search and shape

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Mandelbrot and Julia** (Mandelbrot built, with two shortcuts and zooming on a dot, `rooms/mandelbrot.md`) | The set drawn a point at a time | Most iterations per point. Each shortcut on or off (`06-more-rooms.md`), with a count of multiplies done | Zoom on a dot. In Julia mode the cursor chooses the Julia set's number and the picture redraws |
| **Chaos game** | Dots jump part way to random corners and a fractal appears out of noise | Number of corners, how far each jump goes, whether the same corner can be picked twice | Move the corners |
| **Every town** (travelling salesman; planned as Shortest route; built, `rooms/every-town.md`, without nearest town first) | A route through towns untangles itself | Method: nearest town first, swap two towns, or cooling (simulated annealing) with its temperature | Place and move the towns |

### Words

| Room | What happens | Knobs | Hands on |
|---|---|---|---|
| **Nearly English** (Shannon; built, `rooms/nearly-english.md`) | Letters chosen by which letter tends to follow which. The screen fills with almost-words | Look back one letter or two, which text it counted | Choose the first letter |
| **Next word** (built, `rooms/next-word.md`, Next Token from AI Toys, with its tables and dice) | Five prompts, each a bar chart of next words. Sample one: Canberra, then Sydney, which sat at 24% all along | Temperature | Sample with fire |
| **ELIZA** (built from two word lists, `rooms/eliza.md`) | The 1966 therapist | None | Build a sentence from word lists with the joystick. Last to be built |
| **Tiny transformer** (new, `06-more-rooms.md`; built as Tiny GPT, `rooms/tiny-gpt.md`) | A GPT of 4,688 weights, trained on a desktop and run on the console, inventing Atari game titles about a letter a second, beside a Shannon letter table given the same start | Temperature | Give both the first letters. Watch what the GPT attends to |

### The machine itself

| Room | What happens |
|---|---|
| **Lineage** | The console times itself on a small sum and places itself beside the Cray-1 and what came after |
| **About** | Credits and sources |

That is 35 rooms, with the eight from AI Toys (`05-ai-toys.md`) and two from `06-more-rooms.md`. Life is in, because it is artificial life and it is the reason this project exists. B3/S23's two-player Red v Blue is not.

## The cartridge

**The rule, from Michael on 2026-11-29:** no ARM, and otherwise whatever gives the best experience. "Let's give this the best experience... so long as not using ARM." So the answer is one cartridge with everything on it, not four volumes.

The full set does not fit the 16K cartridge B3/S23 uses. B3/S23 fills its 16K with three programs and has about 2K left (its `SPEC.md`, section 4). Thirty-three rooms is a guess of about 90K of ROM.

### 3E, tested

The format is 3E, at 128K. It is Tigervision's 3F format of 1982, extended with RAM by homebrew makers:

- The top 2K of the cartridge is always the last 2K of ROM.
- The bottom 2K is a window. Writing a number to address `$3F` puts that 2K slice of ROM in it. Writing a number to `$3E` puts that 1K bank of RAM in it instead, read at `$1000` and written at `$1400`. That is the other way round from E7.
- Up to 32 banks of RAM, so 32K.

Nothing in it computes. The 6507 does every sum, and the cartridge only holds more and remembers more.

**What was tested, 2026-11-29.** `kit/tests/3e/` has a self-test and a picture test, and `sh kit/tests/3e/run.sh` builds and runs them all:

| | 32K | 64K | 128K | 256K | 480K | 96 by 80 picture from a RAM bank |
|---|---|---|---|---|---|---|
| The checker's emulator (6502.ts) | pass | pass | pass | pass | pass | pass, all 7,680 cells, 262 lines |
| Gopher2600 0.57.2 | pass | pass | pass | fail | fail | pass, all 7,680 cells, 262 lines |

The self-test runs code in every ROM slice, reads three bytes of each, and fills and checks all 32 RAM banks. A copy built wrong on purpose shows red, so a pass means something. Gopher2600 fails only ROM slices 64 and up, so it handles 128K at most.

**So: 128K.** Settled 2026-11-29. (**Update, 2026-12-01:** 256K, once the 128K was full: decision 53.) That is twice the guess of what the lab needs, and both emulators run it. More would buy little: the rooms are small programs, and the largest things that might grow (ELIZA's script, Shannon's texts, the AtariVox's words) are a few K each. Past 128K Gopher2600 stops working, and so would B3/S23's picture checks.

**B3/S23's 96 by 80 picture moves across almost unchanged.** Its kernel reads twelve column arrays by address. On 3E they are read at `$F000` instead of `$F400`, and the RAM is switched in by a write to `$3E` instead of a read of `$FFE7`. `tests/3e/gridtest.asm` is that kernel with those two changes, and it draws a test picture exactly.

What does not move as it is: E7 has 256 bytes of RAM that are always in reach, and 3E has none beyond the console's own 128. B3/S23's Life engine keeps its working space there. When a RAM bank is in the window, no ROM slice is, so code that works on RAM has to sit in the fixed top 2K. B3/S23's grid already lives with that rule, so this is a matter of laying things out, not a wall.

**Real cartridges.** Michael has an UnoCart, a PlusCart and a Harmony. `tests/3e/HARDWARE.md` says which files to load and what to look for, with a table for the results. By forum reports the UnoCart and PlusCart run 3E and the Harmony has had trouble with it over 32K. If the Harmony fails at 128K, the plan is to build for 3E anyway and work out a Harmony version later. One way that stays open is to keep rooms reaching RAM and the picture only through the shared parts, so that a build for another format changes the shared parts and not the rooms.

**3E+**, a later version by Thomas Jentzsch, has four 1K windows that can each hold ROM or RAM, which is easier to write for. The checker's emulator does not have it. It stays in reserve.

## Extra controllers

Accepted 2026-11-29. This is about AI, not about what could have been sold in 1983, so the extras made since then are in. The joystick does everything, and each extra is used if it is plugged in.

| Controller | What it adds |
|---|---|
| **Paddles** | Real knobs for the knobs. Turn one to set a weight or a rule's strength and watch the picture follow. A pair plugs into one port, so a pair in the first port and an AtariVox in the second is the full setup: two dials, two buttons, and speech. One paddle sets the chosen knob's value, the other chooses the knob or moves the cursor's second direction. Things to check: the 2600 reads a paddle by timing a charging capacitor, which means looking at it on many scanlines, and B3/S23's 96 by 80 kernel has only a few spare cycles a line. Old paddles also jitter, so a reading needs smoothing |
| **SaveKey** | A memory chip in the second port that keeps its contents with the power off. Trained networks, MENACE's matchboxes, the Animal game's tree and your settings survive to the next day |
| **AtariVox** | A SaveKey with a speech chip. ELIZA talks, the Animal game asks its questions out loud, and every room can say its name on the menu. Every word the cartridge says comes from lists in ROM, even the words you pick for ELIZA, so each can be stored ready as the sounds the chip speaks. No spelling rules are needed at run time |
| **Keyboard controller** | Atari's 12-key pad. ELIZA by keypad, the way old phones did text |
| **QuadTari** | An adaptor for four joysticks. It takes both ports, so no SaveKey or AtariVox at the same time, and it does not take paddles. Uses here are few: four hawks in the flock, or four players betting on the darts. Low on the list. Paddles give four players without an adaptor |

There is no speech input. The AtariVox only speaks: it has no microphone, and no 2600 add-on I know of listens.

**Two ports, so not everything at once.** The AtariVox or SaveKey takes the second port, leaving the first for a joystick or a pair of paddles. So every screen, the menu included, should work with paddles alone (turn to choose, button to press) as well as with a joystick alone.

## How it is built

**Shared parts, written once:**

- The kernels. B3/S23's 96 by 80 dot picture, its 40 by 38 block picture, and a text screen.
- The text screen is new. It draws letters into the 96 by 80 picture. With letters 4 dots wide and 6 tall that is 13 lines of 24 characters. It answers the open question in `01-ideas.md` about more than one line of text, and the menu, ELIZA, Shannon's room and every room's help page use it.
- The knob line, the cursor, the controls above, and sound effects.
- A maths library: multiply, divide, random numbers, the sigmoid table, a table of squares.
- B3/S23's way of splitting work into units that each fit the time left in a frame, so no room can make the picture roll.

**Each room is its own program.** Only one runs at a time, and it has the whole machine while it does: all the RAM, all the time in each frame. Its variables in the console's 128 bytes start at `ROOMZP`, after the framework's and the multiply's 29, and are laid over every other room's (`src/rooms/*_zp.inc`); each must end by $F4, leaving 12 bytes for the stack. Choosing another room from the menu throws the first away, as B3/S23 moves between its three programs. Nothing is kept from one room to the next except what is saved to a SaveKey. So rooms can be built, tested and changed one at a time without touching the others.

Rooms share code, not state. The kernels, the font, the knob line, the multiply and the rest above are written once and called by any room that wants them. A room that needs something different, such as its own picture, writes its own.

**The handover, the one thing every room must do the same way:**

- an entry in the menu's table: its name, a line or two of help, and where it starts;
- its list of knobs (name, lowest, highest, start), if it uses the shared knob line;
- on Select, hand back to the menu.

Accepted 2026-11-29, as Michael put it: "treat each interactive exercise as independent... only running one simulation or demo at a time."

**The menu:** title, then themes, then rooms, each with a line or two saying what it is. Left alone, it cycles through the rooms' demos, as B3/S23's title brings its logo to life.

## Order of work

1. **Check 3E.** Done in both emulators, 2026-11-29. On the three real cartridges, Michael's to do with `tests/3e/HARDWARE.md`.
2. **The XOR maths proof.** Done 2026-11-29: `04-maths-spec.md`. The 6507 trains the network bit for bit as the Python model does, about 5,500 cycles a step with two hidden neurons.
3. **The framework.** Started 2026-11-29 with Iced or hot: the menu, starting rooms, the 96 by 80 picture, text in half lines, map squares, units of work. The Chaos game followed in build 0.3 and brought the cursor, dot plotting and a shared help page (`rooms/chaos-game.md`). The K-Means Stepper and the Flock followed in build 0.4 (`rooms/k-means-stepper.md`, `rooms/flock.md`), with help pages and the network's tables moved to a shared data slice, which freed 400 bytes of the fixed 2K. Built from B3/S23's parts: the 96 by 80 and 40 by 38 kernels, the six-character strip, the menu, the units of work that keep every frame 262 lines, and the checking tools. Then three rooms that test different parts of it: Iced or hot (knobs, setting weights by hand, the probe), the Chaos game (a cheap picture, moving corners) and the Flock (a moving cursor, many objects). If the controls feel wrong, this is the cheap time to find out. The Decision tree followed in build 0.5 (`rooms/decision-tree.md`), on the kit's paged menu, with its strings in the shared data slice, and Dividing line (`rooms/dividing-line.md`) on the tree's points. Then Life (`rooms/life.md`), with two routines in the fixed slice that fetch and store a row of the picture. Then K-means rebuilt with the cartridge's RAM behind it, and Datasaurus (`rooms/datasaurus.md`), the first room from Data and doubt. Then Best fit (`rooms/best-fit.md`), planned as Squares, and Mean vs median (`rooms/mean-vs-median.md`). Then Nearly English (`rooms/nearly-english.md`), the first of the Words rooms, with fourteen slices of letter tables. Then Mandelbrot (`rooms/mandelbrot.md`), and Tiny GPT (`rooms/tiny-gpt.md`), the Words theme's last room, built before Next word.
4. **Life**, early, since its engines exist and it proves the framework can carry a B3/S23 program. Built 2026-11-29 as the seventh room, with an engine written for the kit: `rooms/life.md`.
5. **The rest, a theme at a time.** Simple rules, then chance, then the rest of the learning machines, then search and shape.
6. **Words last**, ELIZA after Shannon.
7. **AtariVox, SaveKey and paddles**, room by room, once the rooms work with the joystick.
8. **The menu's attract mode, the help pages, Lineage and About.**

The 4K Iced-or-hot cartridge from `02-neural-net-plan.md` is dropped as a release. Michael, 2026-11-29: "let's ignore the 4K limit". Its maths, step 2 above, is still the first job.

## What is new and unchecked

- The Animal game, k-means, biomorphs and the form of Q-learning are additions here, from memory. Dawkins' biomorphs are from *The Blind Watchmaker*, 1986. Michie's MENACE is from 1961. Both dates need checking.
- MENACE for noughts and crosses needs about 300 matchboxes. In 4-bit counts that is about 1.4K of RAM.
- The Hopfield limit of about one picture per seven cells is the textbook figure of 0.14 per neuron, from memory.
- Every size, speed and count of K in this document is an estimate.
