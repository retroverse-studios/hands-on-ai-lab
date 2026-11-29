# Sources

Where each claim in this folder comes from, and how it was read. Most of `01-ideas.md` is unmeasured, and this file says so.

## 1. Measured, in the folder beside this one

| Claim | Where it comes from |
|---|---|
| A 2-2-1 network learns XOR from 100 of 100 random starts with integer-only sums, median 376 to 1,498 rounds depending on learning rate | `sims/xor_fixed.py`, run 2026-11-29. Lenient test: every answer on the right side of halfway |
| B3/S23's 16K is nearly full, with three programs and about 2K free across its slices | B3/S23's `games/04-b3s23-hires/SPEC.md`, section 4, as it stood on 2026-11-29 |
| About 5,000 cycles of a frame's 19,912 free with the 96 by 80 picture on, 2K of RAM, 16K of ROM, a 24-character text line, a joystick menu | B3/S23's `games/04-b3s23-hires/SPEC.md` and the checks it names, as they stood on 2026-11-29 |

| 3E runs at 32K to 480K in the checker's emulator, and at 32K to 128K in Gopher2600 0.57.2, which fails ROM slices 64 and up. All 32 RAM banks pass in both. B3/S23's 96 by 80 kernel draws exactly from a 3E RAM bank in both, at 262 lines a frame | `tests/3e/run.sh`, run 2026-11-29, with a must-fail control for each test |

| The network learns XOR from 500 of 500 random starts with 2 to 4 hidden neurons and never with one neuron. The 6507 matches the model to the bit. `MulQS` takes 119 cycles on average, `MulSA` 303. A training step with two hidden neurons takes about 5,500 cycles | `sims/nn_model.py stats 500`, `tests/maths/test_mul.py`, `tests/maths/test_net.py --full`, run 2026-11-29. `04-maths-spec.md` gives the figures |

| Early build 0.1: Iced or hot matches the model to the bit through 1,500 steps, reaches SURE at 375 and 197 epochs at rates 8 and 16, every frame 262 lines | `tests/test_lab.py` and `tools/run_lab.py`, run 2026-11-29. The checker's emulator (6502.ts) shows one 260-line frame, number 51 after power-on, whatever the program does; the cycle-exact model and Gopher2600 show 262 there. Treated as a quirk of 6502.ts |
| The browser player runs the 128K 3E ROM when told the type | `tools/check_page.py` in headless Chrome, 2026-11-29 |

## 2. Read on the web

| Claim | How it was read |
|---|---|
| What VectorFall is, and the rooms it has: Life and simulations, fractals with a chaos game for text, Monte Carlo simulation, a particle lab, a planner for rosters and routes, a text engine that continues text from counts, a reservoir lab, a lineage hall that sets the card's speed against supercomputers since the Cray-1, sound and photo labs | `https://github.com/ahtx/vectorfall`: its README, its list of files, and the one-line descriptions of its models in `app/models/`, read through GitHub's API on 2026-11-29. None of its code was run or copied. Its licence is PolyForm Noncommercial 1.0.0, and its author is Amir Husain |

| No neural network trained on a 2600 was found. XOR was trained on a BBC Micro in 16-bit fixed point, and on a Commodore 64 in about a minute | A web search on 2026-11-29. [James Randall, BBC Micro](https://www.jamesdrandall.com/posts/neural_network_bbc_micro/), [Gururise, C64](https://gururise.github.io/neural-network-on-a-c64). The search was quick |
| QuadTari is a four-joystick adaptor that games must support, takes no paddles, and is run by Stella | A web search on 2026-11-29: the [QuadTari thread on AtariAge](https://atariage.com/forums/topic/316858-quadtari/) and the [AtariAge store's QuadTari games](https://store.atariage.com/collections/quadtari-games). Forum reports |
| 3E as implemented: `$3F` selects a 2K ROM slice for the bottom window, `$3E` a 1K RAM bank, read at `$1000` and written at `$1400`, 32 RAM banks, top 2K fixed to the last slice | The checker's emulator, `6502.ts`, file `Cartridge3E.js`, read 2026-11-29. One emulator's reading, not a specification |
| UnoCart and PlusCart run 3E with 32K RAM and 3E+. The Harmony has had trouble with 3E over 32K ROM. E7 is the richest-RAM format all three run | AtariAge forum threads found by a web search on 2026-11-29, among them [which bankswitching should I use](https://forums.atariage.com/topic/353882-which-bankswitching-should-i-use/), [3E not working on Harmony Encore](https://forums.atariage.com/topic/294492-3e-bankswitching-is-not-working-on-harmony-encore/) and the [UnoCart-2600 README](https://github.com/robinhedwards/UnoCart-2600). Community reports, some years old |
| The Superchip is 128 bytes of RAM at the start of cartridge space, with a write half and a read half. E7 has 2K of RAM | `hardware/bankswitching.txt` in the atari-2600 reference library |

## 3. From the AI model's memory, not looked up

Every one of these should be checked before it is published.

- ELIZA dates from 1966.
- The three flocking rules are Craig Reynolds'.
- Martin Gardner described a hexapawn learning machine made of matchboxes, and it was his column that made Life known.
- The perceptron, the Hopfield network, Langton's ant, rule 30, rule 110, Brian's Brain and Wireworld are what the list says they are. Langton's ant builds its road after about ten thousand steps.
- Shannon generated near-English text from counts of which letter follows which.
- The chaos game on a triangle draws a Sierpinski triangle.
- The Cray-1 and the Atari 2600 arrived within a year or so of each other.
- Minsky and Papert showed in 1969 that one neuron cannot learn XOR, and their book helped stall neural network research for over a decade.
- A 2-2-1 network sometimes gets stuck on XOR when trained with real fractions.
- 3E+ is Thomas Jentzsch's, with four 1K windows each holding ROM or RAM.
- Thinking Machines Lab is an AI company founded in 2025. Thinking Machines Corporation made the Connection Machine in the 1980s.
- SaveKey keeps data in a memory chip plugged into a joystick port. AtariVox adds a speech chip. Reading paddles costs time on each line they are read.
- Dawkins' biomorphs are from *The Blind Watchmaker*, 1986. Michie's MENACE is from 1961 and needs about 300 matchboxes for noughts and crosses.
- A Hopfield network holds about 0.14 patterns per neuron.
- The Animal game is a 1970s program that learns a tree of yes or no questions.
- The 6507 has no multiply instruction, and runs at 1.19 MHz in the console.

## 4. Guesses

- That the full lab needs 50 to 60K of ROM.
- That a text screen of 13 lines of 24 characters can be drawn into the 96 by 80 picture and read comfortably with its 30 Hz flicker.

- That the lab will have about 5,000 cycles a frame for work with the 96 by 80 picture on, as B3/S23 does, and about 20,000 with it off. So that the network learns XOR in about 27 seconds on screen.

- Every "fit" in `01-ideas.md`: good, easy, possible. No routine has been written or timed for any of them.
- That a Mandelbrot picture would take minutes.
- That sixteen or so birds can be flocked at a watchable speed.
- That a learning table for hexapawn or noughts and crosses fits in 2K of RAM.
- That nobody's earlier work would be in the way. No search for prior art has been done.
