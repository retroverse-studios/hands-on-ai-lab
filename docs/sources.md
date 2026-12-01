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

| Iced or hot matches the model to the bit through 1,500 steps, and reaches SURE at 375 and 197 epochs at rates 8 and 16, in 50 and 26 seconds. Every frame 262 lines at every setting | `tests/test_lab.py` and `tools/run_lab.py`, run 2026-11-29. The checker's emulator (6502.ts) shows one 260-line frame, number 51 after power-on, whatever the program does; the cycle-exact model and Gopher2600 show 262 there. Treated as a quirk of 6502.ts |
| The browser player runs the 128K 3E ROM when told the type | `tools/check_page.py` in headless Chrome, 2026-11-29 |

| A GPT of 4,688 weights scores 3.52 bits per letter on 67 unseen Atari titles, a two-letter table 3.51, 8-bit weights 3.52, ternary after training 4.44; none of 300 samples from either copies a real title | `notebooks/atari_titles_gpt.ipynb`, run 2026-11-29, seed 2600. One split of the data, so differences under about 0.1 mean little |
| 671 titles of 2600 games, 1977 to 1992 | `data/titles.txt`, made by `tools/make_titles.py` from the game database inside Stella 7.0c |

| The Chaos game's picture equals its model's dot for dot at five settings; 600 dots in 600 frames at SLOW, about 650 a second at FAST; a dot takes at most 809 cycles | `tests/test_chaos.py` and `tools/run_lab.py`, run 2026-11-29 |

| Decision tree: CLUMPS takes 1 question; ICED 0 questions and 16 of 32 right when told to stop, 3 questions and 32 right when told to ask; SLOPE 1 question for 27, 17 for 32; NOISY at depth 1 gets 27 right and 27 fresh, at depth 5 gets 32 right and 17 fresh. The cartridge's picture equals the model's after every question. Trying one question takes at most 2,467 cycles | `tests/test_tree.py`, `sims/tree_model.py`'s own checks and `make run`, run 2026-11-29 |

| Tiny GPT: in whole numbers, with every layer's inputs cut to bytes, 3.51 bits a letter on the notebook's 67 test titles (3.52 in floating point); half the width, 3.65 over three seeds; 3,240 multiplies a letter; about 2.1 seconds a letter on the cartridge | `sims/gpt_model.py`'s checks, a training run of the notebook's model at four sizes, and `tests/test_gpt.py`, 2026-11-29 |
| Every town: 12 towns have 19,958,400 routes and 16 have 653,837,184,000, (n − 1)! / 2; untangling the test's 12 towns, 541 to 229 in 203 tries, and cooling them to 234 in 2,358; over 60 sets of 16 towns cooling ends shorter in 27 and longer in 12, 276.2 against 281.1 on average; over 40 sets of 8, untangling stops short of the best (all 2,520 routes tried) in 14; no finished route crosses itself; the units' times; untangling 12 towns in about 7 seconds and cooling them in about 37 | `sims/route_model.py`'s checks, `tests/test_route.py` and `make run`, 2026-11-30 |
| `assets/route-tangle.png` and `assets/route-done.png`: the first 12 towns after entering the room, as dealt (length 541) and untangled (229, 203 tries) | The atari-2600 checker's emulator (6502.ts, `--cart 3E`), frames 330 and 1100, each laid over the next, 2026-11-30 |
| Matchboxes: 19 boxes, 47 beads, at most 4 a box, a position and its mirror image as one; white faces 33 positions; black wins with best play; against the best white the model's machine loses 12 games, the last at game 66; against white at random, over 200 runs, it loses 12.4 on average before it never loses again, the last loss by game 112 in half of them and by 292 in all; on the cartridge, after four games by joystick, it lost 7 more against the best, the last at game 49, and none in the 41 after; its steps up to 46.0 ticks | `sims/hexapawn_model.py`'s checks, `tests/test_hexapawn.py` and `make run`, 2026-11-30 |
| `assets/hexapawn-think.png` and `assets/hexapawn-trained.png`: the console's first move after yours (7 to 4), its beads as lines; and after 201 games, 1 by joystick and 200 against the best white at FAST, 12 lost | The atari-2600 checker's emulator (`--cart 3E`), frames 660 and 3500, each laid over the next, 2026-11-30 |
| Mouse in a maze: every cheese place reachable, 9 to 21 steps from the start; at EXPLORE 10% and RATE 1, the first run 620 steps and the thirtieth 18 against a shortest way of 16; after the cheese moves, 92 steps the next run; with no cost for a step the longest run after a move, over 160 moves in two mazes, 20,747 steps, with a cost of 4, 3,828; RATE 1/2 at SLOW 7.5 steps a second; the units' times | `sims/maze_model.py`'s checks, a sweep of costs in the model, `tests/test_maze.py` and `make run`, 2026-11-30 |
| `assets/maze-early.png` and `assets/maze-learned.png`: the first maze after the first run (620 steps) and after 40 (the last 16) | The atari-2600 checker's emulator (`--cart 3E`), frames 700 and 2200, each laid over the next, 2026-11-30 |
| Memory that repairs: at NOISE 10%, 40 tries a setting, mended 39 or 40 with up to 8 taught, 31 at 9, 16 at 10, 2 at 16; with 10 taught, 5 stay put shown undamaged; on the cartridge, the first picture with 8 cells damaged mended, six harmed cells mended, and with 16 taught none of six mended; a step 13.5 ticks with 4 taught, 36.5 with 16 | `sims/hopfield_model.py`'s checks, `tests/test_hopfield.py` and `make run`, 2026-11-30 |
| `assets/hopfield-damaged.png`, `hopfield-mended.png`, `hopfield-stuck.png`: the face damaged and mending (6 off), mended, and with 16 taught a picture shown damaged and settled on a blend (nearest 15, 7 off) | The atari-2600 checker's emulator (`--cart 3E`), frames 382, 560 and 1600, each laid over the next, 2026-11-30 |
| Langton's ant: one ant's highway begun by step 9,984 (the same 104 steps repeating); at 10,000 steps 720 dots in columns 29-77, rows 10-54; on the cartridge past 11,000 steps, and SLOW at a step a frame | `sims/ant_model.py`'s checks and `tests/test_ant.py`, 2026-11-30. Langton, 1986, and the highway after about 10,000 steps: remembered, and the model agrees |
| `assets/ant-mess.png` and `assets/ant-highway.png`: one ant at FAST, 8,188 and 20,088 steps | The atari-2600 checker's emulator (`--cart 3E`), frames 1000 and 1700, each laid over the next, 2026-11-30 |
| One-line worlds: rule 90's row 31 from one cell, 32 cells; rule 30's middle column 1101110011000101100100111010111001110101; on the cartridge 30 rows in 240 frames at SLOW | `sims/oneline_model.py`'s checks and `tests/test_oneline.py`, 2026-11-30. That rule 30 has been used for random numbers and rule 110 is universal: remembered (Wolfram; Cook) |
| `assets/oneline-30.png` and `assets/oneline-90.png`: rule 30 from one cell after 90 rows, and rule 90 after 89 | The atari-2600 checker's emulator (`--cart 3E`), frames 700 and 1150, each laid over the next, 2026-11-30 |
| Threshold dial: the toy's teaching numbers, 96.5% at 64 (21 of 50 caught, $11,630, lines 60% and 15%), 95.0% flagging nothing, 81.6% and $2,105 at 42, 56.4% and $2,180 at 31, all reproduced from its data; the tallest bar 37 at score 28; on the cartridge, its counts at all 101 thresholds and its presets 64, 31, 42 | `sims/threshold_model.py`'s checks against the toy's `SPEC.md`, and `tests/test_threshold.py`, 2026-11-30. The data and the generator: the toy's `index.html`, read 2026-11-30 |
| `assets/threshold-64.png` and `assets/threshold-42.png`: the presets highest accuracy and cheapest | The atari-2600 checker's emulator (`--cart 3E`), frames 680 and 880, each laid over the next, 2026-11-30 |
| Twelve steps: the toy's teaching numbers, 54 of 100 right at 95% with no reviews, 90 at 99%, 64 with a review after 12, 65 after 6, 100 after 3, 6, 9 and 12; on the cartridge, the same for every case tried | `sims/drift_model.py`'s checks against the toy's `SPEC.md`, and `tests/test_steps.py`, 2026-11-30. The dice (mulberry32, seed 7, a stream a reliability), the reliabilities and the review rule: the toy's `index.html`, read 2026-11-30 |
| `assets/steps-none.png` and `assets/steps-four.png`: 95% with no reviews, and with four | The atari-2600 checker's emulator (`--cart 3E`), frames 700 and 1600, each laid over the next, 2026-11-30 |
| Next word: the toy's moment, Canberra on the capital of Australia's first roll and Sydney on its second, at 62% and 24%; 4 at 97% for 2 + 2; the opposite of up's first roll NORTH., at 1%; on the cartridge, every roll and every number shown for every case tried | `sims/nextword_model.py`'s checks against the toy's `SPEC.md` (u1 0.511, u2 0.744 for seed 26), and `tests/test_nextword.py`, 2026-11-30. The tables, the seeds and the sampling: the toy's `index.html`, read 2026-11-30 |
| Ball on a slope: the toy's five runs, 8.8 to the shallow valley at 7.38 in 14 steps, 1.0 to the deep valley at 2.35 in 7, 0.5 off the edge in 1, 2.2 at 2.5 not settled in 200, 8.8 at 0.05 in 113; on the cartridge, every step and dot for every case tried | `sims/slope_model.py`'s checks against the toy's `SPEC.md`, and `tests/test_slope.py`, 2026-11-30. The curve's nine points, the Catmull-Rom pieces, the step rule and the verdicts: the toy's `index.html`, read 2026-11-30 |
| Rigged exam: the toy's table, train 81.8, 80.3, 86.4, 86.4, 89.4, 92.4, 100 and test 85.0, 85.0, 88.3, 91.7, 86.7, 80.0, 73.3 at k = 31, 21, 15, 9, 5, 3, 1, the test peaking at k = 9 alone; on the cartridge, every point's kind at every k and every cell of the map at every k tried | `sims/exam_model.py`'s checks against the toy's `SPEC.md`, its points remade from its `index.html` (mulberry32, seed 36), and `tests/test_exam.py`, 2026-12-01 |
| `assets/exam-9.png` and `assets/exam-1.png`: k = 9 on the training points, and k = 1 on the test points | The atari-2600 checker's emulator (`--cart 3E`), frames 2560 and 4075, scanlines, 2026-12-01 |
| Biased coin: at 0.70, 7 heads in the first 10 tosses and 140 in 200, from the register's start, 163; the guesses 0.67 and 0.53 after 10, 0.70 and 0.66 after 200; the lowest E found at one of three columns for all 63,001 counts the room can reach | `sims/coin_model.py`'s checks and `tests/test_coin.py`, 2026-12-01 |
| `assets/coin-10.png` and `assets/coin-200.png`: after 10 tosses, and after 200 with fire held | The atari-2600 checker's emulator (`--cart 3E`), frames 540 and 1410, scanlines, 2026-12-01 |
| Good or bad: NOT GOOD scores +2 and says GOOD; taught GOOD, BAD, NOT GOOD and NOT BAD 50 times over it never gets all four, at best 2; AWFUL x 3 taught BAD and AWFUL x 3 with GREAT taught GOOD, six times each, take GREAT to 9 | `sims/words_model.py`'s checks and `tests/test_words.py`, 2026-12-01 |
| `assets/words-notgood.png` and `assets/words-taught.png`: NOT GOOD before and after two lessons that it is bad | The atari-2600 checker's emulator (`--cart 3E`), frames 778 and 988, scanlines, 2026-12-01 |
| The manual's timeline: Pang, Lee and Vaithyanathan, "Thumbs up? Sentiment classification using machine learning techniques", 2002, for Good or bad | From memory, to check |
| Word pieces: on its six titles the pieces come in the order ER, SP, AC, DER, ST, SPAC, SPACE, AR, IDER, MA, STAR, and no pair is found twice after eleven steps; the titles are from `data/titles.txt` | `sims/pieces_model.py`'s checks and `tests/test_pieces.py`, 2026-12-01 |
| `assets/pieces-letters.png` and `assets/pieces-space.png`: the letters, and after seven steps | The atari-2600 checker's emulator (`--cart 3E`), frames 260 and 670, scanlines, 2026-12-01 |
| The manual's timeline: Philip Gage, "A New Algorithm for Data Compression", 1994, byte-pair encoding, for Word pieces | From memory, to check |
| Breeding: the biomorphs' nine genes, eight steps in eight directions and a depth, a line branching in two a step either side, the creature the same on both sides, and each child one gene changed | Richard Dawkins, *The Blind Watchmaker*, 1986, chapter 3, from memory, to check. The gene ranges, the box each creature must fit and the shift register are the lab's own |
| `assets/breeding-start.png` and `assets/breeding-14.png`: the first brood, and fourteen picks later | The atari-2600 checker's emulator (`--cart 3E`), frames 380 and 3259, scanlines, 2026-12-01 |
| The manual's timeline: Richard Dawkins, *The Blind Watchmaker*, 1986, biomorphs, for Breeding | From memory, to check |
| `assets/nextword-canberra.png` and `assets/nextword-sydney.png`: the capital of Australia's first and second rolls | The atari-2600 checker's emulator (`--cart 3E`), frames 640 and 820, each laid over the next, 2026-11-30 |
| Mandelbrot: the whole set at 48 by 32 blocks and LIMIT 16 takes 31,634 multiplies plain, 19,426 with KNOWN and 9,712 with MIRROR too; at 96 by 64, 126,308, 77,144 and 38,567. KNOWN changes no dot in any view at any LIMIT. On the cartridge: 59 seconds plain, 18 with both, 72 for the high-detail picture with both; about 530 multiplies a second | `tests/test_mandel.py`, `sims/mandel_model.py`'s own checks, and three timed runs in the emulator, 2026-11-29 |
| Mandelbrot's zoom: eight taps on the model's path into the seahorse valley give the model's eight views, steps across 64 to 1 and down 74 to 1, the eighth only moving; the picture after each is the model's, dot for dot and multiply for multiply; fire held pauses without zooming; RESET and VIEW go back out. Every zoomed view's corners fit in 16 bits. The zoom itself takes 23 ticks at most | `tests/test_mandel.py`, `sims/mandel_model.py`'s checks, and `make run`, 2026-11-30 |
| `assets/mandel-zoom.png`: one tap of fire on the neck of the whole set (column 48, row 29), 58,098 multiplies in 110 seconds at LIMIT 16, which is the model's count for that view | The atari-2600 checker's emulator (6502.ts, `--cart 3E`), frames 10650 and 10651 laid over each other, 2026-11-30 |

| Nearly English: counted from the 671 titles, there are 1, 38, 477 and 2,337 contexts looking back 0 to 3 letters, with 38, 505, 2,493 and 4,539 followers. Of 300 titles written at each, 0, 0, 1 and 12 are real ones. The tables are 28,510 bytes. On the cartridge the page equals the model's at 4,004 looks through 1,015 letters | `tests/test_nearly.py` and `sims/nearly_model.py`'s own checks, 2026-11-29 |

| Mean vs median: the toy's table reproduced (owner 40, 260, 500, 1,000, 2,000: mean 73, 83, 95, 118, 166; median 62, 65, 65, 65, 65; above the mean 7, 7, 5, 3, 1); from 1,875 only the owner is above the mean. On the cartridge the held stick goes from 260 to 2,000 in about 4 seconds | `tests/test_meanmedian.py` and `sims/meanmedian_model.py`'s own checks, 2026-11-29 |

| Flock, with rounding towards nought: together 0.92, and the fullest quarter of the picture has 26% of the birds' time, where rounding down gave 94% in the top left. ALIGN 0: 0.45. COHERE 0: 6.6 dots to the nearest neighbour against 3.4. With two posts a bird is on one 0.1% of the time. The cartridge equals the model through some 5,000 turns | `tests/test_flock.py`, `sims/flock_model.py`'s own checks, and a count of where the birds were in the model before the change, 2026-11-29 |

| Best fit: from the toy's 18 points the machine's line runs from 38 to 78 with an area of 108; a level line at 59 has 2,014; of the 3,721 lines the ends can make, one reaches 108. The true optimum is 38.28 to 77.95 with 107.6. On the cartridge the held stick moves the line 20 points in 120 frames | `tests/test_bestfit.py`, `sims/bestfit_model.py`'s own checks, and a timing run, 2026-11-29 |

| Datasaurus: worked out in whole numbers from the toy's figures, all thirteen sets show mean 54.3 and 47.8, spread 16.8 and 26.9, correlation -0.1; on the cartridge the sums equal the model's to the last bit, and a set takes 68 to 82 frames. With one byte a coordinate the spreads differ between sets in the last digit | `tests/test_datasaurus.py`, `sims/datasaurus_model.py`'s own checks, and a trial on the toy's figures, 2026-11-29 |

| Life: the grid equals the model's on each of 2,011 frames checked, for every seed and for cells drawn by joystick. Generations a second: glider 9.8, acorn 8.7, R-pentomino 7.0, gun 6.5, a quarter-full grid 1.3. A byte of new cells takes 210 cycles. In the model: the glider is back where it began after 768 generations; DIEHARD has 2 cells at generation 129 and none at 130; the R-pentomino has 121 cells after 100; the gun has made one glider after 30 | `tests/test_life.py`, `sims/life_model.py`'s own checks and `make run`, run 2026-11-29 |

| Dividing line: CLUMPS is learned in 3 nudges and SLOPE in 10; ICED is never learned, best 10 wrong of 32 after 2,000 nudges, and the best of the 1,056 lines the knobs can make has 8 wrong; the largest sum met is under 11,197. On the cartridge every nudge equals the model's, at about 3.2 nudges a second | `tests/test_neuron.py`, `sims/neuron_model.py`'s own checks and `make run`, run 2026-11-29 |

| K-Means Stepper, rebuilt: THREE at K 3 is found from starts A and B and not C; FOUR at K 4 from B only; BANDS at K 2 is cut across from every start, 26 to 28 points in the wrong band, and kept when a centre is placed in each band. An assign takes 65 to 69 frames and a move 27 to 31 | `tests/test_kmeans.py`, `sims/kmeans_model.py`'s own checks and a timing run, 2026-11-29 |

| K-Means Stepper: from the toy's 60 points and starts, the cartridge converges to groups of 28, 20, 12 from start A and 18, 30, 12 from B, 10 points apart, with distances 6.15 and 6.27 (the toy: 6.18 and 6.26). Flock: bird for bird equal to the model through 2,300 turns; each bird moves 9 times a second | `tests/test_kmeans.py`, `tests/test_flock.py`, and the two models' own checks, run 2026-11-29 |

## 2. Read on the web

| Claim | How it was read |
|---|---|
| What VectorFall is, and the rooms it has: Life and simulations, fractals with a chaos game for text, Monte Carlo simulation, a particle lab, a planner for rosters and routes, a text engine that continues text from counts, a reservoir lab, a lineage hall that sets the card's speed against supercomputers since the Cray-1, sound and photo labs | `https://github.com/ahtx/vectorfall`: its README, its list of files, and the one-line descriptions of its models in `app/models/`, read through GitHub's API on 2026-11-29. None of its code was run or copied. Its licence is PolyForm Noncommercial 1.0.0, and its author is Amir Husain |

| No neural network trained on a 2600 was found. XOR was trained on a BBC Micro in 16-bit fixed point, and on a Commodore 64 in about a minute | A web search on 2026-11-29. [James Randall, BBC Micro](https://www.jamesdrandall.com/posts/neural_network_bbc_micro/), [Gururise, C64](https://gururise.github.io/neural-network-on-a-c64). The search was quick |
| microgpt is a GPT in 200 lines of dependency-free Python, trained on 32,000 names with 27 letter tokens. llama2.c64 runs a 260K-parameter story model on a Commodore 64 with a 2 MB REU, slowly. BitNet b1.58 uses weights of -1, 0 and 1 and needs almost no multiplying in its matrix sums | A web search on 2026-11-29: [Karpathy's microgpt gist](https://gist.github.com/karpathy/8627fe009c40f57531cb18360106ce95), [llama2.c64](https://github.com/ytmytm/llama2.c64), [the BitNet b1.58 paper](https://arxiv.org/abs/2402.17764). microgpt's parameter count, about 4,000, is from the AI model's memory and was not confirmed by the search |
| PlusROM: `$1FF0` write to the send buffer, `$1FF1` send, `$1FF2` read the reply, `$1FF3` its size, on all the bank switching the PlusCart supports. Emulated by Gopher2600 and Javatari | A web search on 2026-11-29: [PlusROM functions for batari Basic, AtariAge](https://forums.atariage.com/topic/314343-plusrom-function-online-gaming-support-for-batari-basic) and [Gopher2600's plusrom package](https://pkg.go.dev/github.com/jetsetilly/gopher2600/hardware/memory/cartridge/plusrom). The official page, pluscart.firmaplus.de, was not read |
| QuadTari is a four-joystick adaptor that games must support, takes no paddles, and is run by Stella | A web search on 2026-11-29: the [QuadTari thread on AtariAge](https://atariage.com/forums/topic/316858-quadtari/) and the [AtariAge store's QuadTari games](https://store.atariage.com/collections/quadtari-games). Forum reports |
| 3E as implemented: `$3F` selects a 2K ROM slice for the bottom window, `$3E` a 1K RAM bank, read at `$1000` and written at `$1400`, 32 RAM banks, top 2K fixed to the last slice | The checker's emulator, `6502.ts`, file `Cartridge3E.js`, read 2026-11-29. One emulator's reading, not a specification |
| UnoCart and PlusCart run 3E with 32K RAM and 3E+. The Harmony has had trouble with 3E over 32K ROM. E7 is the richest-RAM format all three run | AtariAge forum threads found by a web search on 2026-11-29, among them [which bankswitching should I use](https://forums.atariage.com/topic/353882-which-bankswitching-should-i-use/), [3E not working on Harmony Encore](https://forums.atariage.com/topic/294492-3e-bankswitching-is-not-working-on-harmony-encore/) and the [UnoCart-2600 README](https://github.com/robinhedwards/UnoCart-2600). Community reports, some years old |
| The Superchip is 128 bytes of RAM at the start of cartridge space, with a write half and a read half. E7 has 2K of RAM | `hardware/bankswitching.txt` in the atari-2600 reference library |

## 3. From the AI model's memory, not looked up

Every one of these should be checked before it is published.

- ELIZA dates from 1966.
- The three flocking rules are Craig Reynolds'.
- Martin Gardner described a hexapawn learning machine made of matchboxes, and it was his column that made Life known. The Matchboxes room adds: his column was in 1962, his machine threw away the losing bead and resigned at an empty box, and it shared a box between a position and its mirror image. Donald Michie's MENACE, for noughts and crosses, was a year earlier and had 304 boxes. Also from memory; the room's own numbers (19 boxes, 12 losses) are the model's, not Gardner's.
- John Hopfield described his network in 1982 and shared the 2024 Nobel prize in physics, with Geoffrey Hinton. A network of N cells holds about 0.14 N random pictures before it breaks; for 64 that is about 9, which `sims/hopfield_model.py` agrees with for its own pictures. Remembered, not looked up.
- The perceptron, the Hopfield network, Langton's ant, rule 30, rule 110, Brian's Brain and Wireworld are what the list says they are. Langton's ant builds its road after about ten thousand steps.
- Shannon generated near-English text from counts of which letter follows which.
- The chaos game on a triangle draws a Sierpinski triangle.
- The Cray-1 and the Atari 2600 arrived within a year or so of each other.
- The Datasaurus Dozen is by Justin Matejka and George Fitzmaurice of Autodesk Research, 2017, after Alberto Cairo. The figures here are copied from AI Toys, which says it embeds the published set. **Not checked:** the terms Autodesk offers the set under.
- That the R-pentomino takes 1,103 generations to settle on an open plane, that Gosper's gun makes a glider every 30, and that DIEHARD dies at 130. The last two are also checked by `sims/life_model.py`; the first is not, since this grid wraps.
- Rosenblatt's perceptron and its learning rule date from 1958. That the rule always finishes when a line can part the points, and that the weights stay bounded when none can, are theorems recalled and not checked here; `sims/neuron_model.py` checks the sizes for these four sets only.
- Minsky and Papert showed in 1969 that one neuron cannot learn XOR, and their book helped stall neural network research for over a decade.
- A 2-2-1 network sometimes gets stuck on XOR when trained with real fractions.
- 3E+ is Thomas Jentzsch's, with four 1K windows each holding ROM or RAM.
- Thinking Machines Lab is an AI company founded in 2025. Thinking Machines Corporation made the Connection Machine in the 1980s.
- SaveKey keeps data in a memory chip plugged into a joystick port. AtariVox adds a speech chip. Reading paddles costs time on each line they are read.
- The Mandelbrot shortcuts in `06-more-rooms.md`: the cardioid and period-2 bulb tests, symmetry, Mariani and Silver's box method, periodicity checking. That a decision tree's greedy first split gains nothing on XOR.
- GameLine was a 1983 modem cartridge for the 2600, and its maker became America Online. Chase the Chuck Wagon was a real 2600 game (Tax Avoiders and Journey Escape are in `data/titles.txt`; it is not).
- Dawkins' biomorphs are from *The Blind Watchmaker*, 1986. Michie's MENACE is from 1961 and needs about 300 matchboxes for noughts and crosses.
- A Hopfield network holds about 0.14 patterns per neuron.
- The Animal game is a 1970s program that learns a tree of yes or no questions.
- The 6507 has no multiply instruction, and runs at 1.19 MHz in the console.

## 4. Guesses

- Every time per letter in `06-more-rooms.md`, and that a transformer of about 4,000 weights writes passable game titles. That about a fifth of Mandelbrot's opening view is inside the set.

- That the full lab needs 50 to 60K of ROM.
- That a text screen of 13 lines of 24 characters can be drawn into the 96 by 80 picture and read comfortably with its 30 Hz flicker.


- Every "fit" in `01-ideas.md`: good, easy, possible. No routine has been written or timed for any of them.
- That a Mandelbrot picture would take minutes.
- That sixteen or so birds can be flocked at a watchable speed.
- That a learning table for hexapawn or noughts and crosses fits in 2K of RAM.
- That nobody's earlier work would be in the way. No search for prior art has been done.
