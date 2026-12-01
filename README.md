# Hands-on AI Lab

Early AI ideas, each cut down until it runs on an Atari 2600 and given knobs to turn. No processor in the cartridge: the console's own 6507 does every sum.

**▶ [Play it in the browser](https://hands-on-ai.retroverse.studio/)** · [Download the ROM](downloads/hands-on-ai-lab.bin) (256K, cartridge type 3E)

**Status, 2026-12-01: build 1.0, every room the plan had.** It opens on a map. Sail the boat to one of six islands, each a theme, and fire to land and see its rooms: Simple rules, big surprises; How a machine learns; Words; Learning by trying; Numbers that fool you; Chance makes shapes. The harbour lists every room A to Z, the whirlpool goes to one you have not seen yet, and the lighthouse switches the picture between scanlines and flicker. Each room you visit fills a hut on its island.

![The map](assets/map.png) ![The harbour's list](assets/map-harbour.png)

Thirty-six rooms, each checked against a Python model of itself:

- **Iced or hot.** A neural network learns which drinks you enjoy, on the console. One neuron never gets all four right; a hidden layer does.
- **Chaos game.** A dot jumps half way to a corner picked by dice, and a triangle of triangles appears. Move the corners with the stick.
- **K-Means Stepper.** Sixty points sorted into groups a step at a time, from the [AI Toys](https://aitoys.borck.education/) toy of the same name. Two starts, two confident answers. Five sets of points, or place your own points and centres with the stick.
- **Flock.** Twelve birds, three rules each, no leader. Steer the hawk into them, or put posts in their way.
- **Decision tree.** Two kinds of point, parted by yes or no questions, each a straight line. On the drinks pattern it gives up, until it is told to ask a question that looks useless.
- **Dividing line.** One straight line between two kinds of point, nudged by each point it has wrong: a perceptron, one neuron by itself. On the tree's own points: ten nudges for the slant that took the tree 17 questions, and never an answer for the drinks pattern the tree solved in three.
- **Life.** Conway's Game of Life on 96 by 64 cells that wrap at the edges, after [B3/S23](https://retroverse-studios.github.io/b3s23/). Seven seeds, and a cursor to draw your own.
- **Datasaurus.** Thirteen sets of points with the same mean, spread and correlation: a dinosaur, a star, a bullseye. The console adds each one up itself. From the [AI Toys](https://aitoys.borck.education/) toy, with its figures.
- **Best fit.** A line through eighteen points and a square on every point it misses. Move the line's ends until the squares are as small as the machine's. From the [AI Toys](https://aitoys.borck.education/) toy, with its points.
- **Mean vs median.** Twenty wages and the owner's. Raise the owner's pay and the mean walks past every wage in the building while the median stays put. From the [AI Toys](https://aitoys.borck.education/) toy, with its wages.
- **Nearly English.** Shannon's experiment of 1948 on 671 Atari game titles: dice write new ones from counts of which letter follows which, looking back up to three letters. ELEVATORM. COSMIC SWAR WORLD.
- **Mandelbrot.** The set in 16-bit whole numbers, with a count of multiplies. Two shortcuts draw the same picture, dot for dot, for a third of the work. Move a dot and tap fire to zoom in on it, seven times deep.
- **Tiny GPT.** A transformer of 4,688 weights, the same design as the big chat models, trained on the same 671 titles and run here a letter at a time. It shows its odds for each letter, and bars for where it looked. At this size it is no better than Nearly English's counting.
- **Every town.** The travelling salesman. Twelve towns have 20 million routes; the console untangles one, two roads at a time, in about 200 tries. Or it cools: makes the route worse now and then on purpose, which helps, usually. Move a town and it untangles again.
- **Matchboxes.** Hexapawn against Martin Gardner's matchbox machine of 1962: a box for each position, a bead for each move, and a bead thrown away when it loses. Against the best player there is it loses 12 games, then never again. Nobody tells it how to play.
- **Mouse in a maze.** Q-learning. The mouse knows nothing and wanders 620 steps to the cheese; each square glows by how good it has learned its moves are, the glow spreads back from the cheese, and by the fortieth run it goes straight there. Move the cheese and watch it relearn.
- **Memory that repairs.** A Hopfield network of 64 cells, taught some pictures. Show it a damaged one and the cells turn back one at a time until it is mended. Teach it more than about nine and pictures it was taught turn into blends.
- **Langton's ant.** Turn right on an empty dot, left on a lit one, flip it, step. Ten thousand steps of mess, then a highway, for ever.
- **One-line worlds.** Each row made from the one above by a rule of eight bits, drawn at the top so you can flip any of them. Rule 30 makes chaos, rule 90 Sierpinski's triangle, rule 110 a computer.
- **Threshold dial.** From the AI Toys toy, with its data: the threshold with the best headline, 96.5% right, ships 29 of 50 faults, and flagging nothing scores 95.0%. The console counts every threshold itself.
- **Twelve steps.** From the AI Toys toy Drift Compounds, with its runs: a job of twelve steps, each right 95% of the time, comes out right only 54 times in 100, and the 46 wrong ones finish as tidily as the rest. A review at the end catches 10 more; four spread through the job catch them all.
- **Next word.** From the AI Toys toy Next Token, with its tables and dice: a language model's odds for the next word, and a roll. The capital of Australia is Canberra; the same prompt again, Sydney, which sat at 24% all along. HEAT flattens or sharpens the odds, and the console works out every share and every roll itself.
- **Ball on a slope.** From the AI Toys toy Gradient Descent, with its curve: a ball steps downhill by the slope under it. Dropped at 8.8 it settles in the shallow valley; dropped at 1.0, in the deep one, at less than half the error. Too big a step throws it off the edge or keeps it bouncing. The console works out the curve, the slope and every step itself.

- **Rigged exam.** From the AI Toys toy Overfit, with its points: nearest neighbours, k from 31 down to 1. At k = 1 it scores 100% on the points it learnt from, grows islands round the stray ones, and gets 73.3% of fresh points right, where k = 9 gets 91.7%. The console finds every point's nearest neighbours itself, and the toy's whole table comes out.
- **Biased coin.** Two believers watch the same tosses: OPEN starts with no idea, SURE starts as sure the coin is fair as if it had seen 50 tosses. Their beliefs are curves, and each toss bends both by Bayes' rule. After 10 tosses they disagree, 0.67 and 0.53; after 200, both are thin spikes near the coin's 0.70.
- **Good or bad.** Every word has a weight and a phrase is good or bad by their sum. NOT GOOD comes out good: it adds, it does not read. Teach it with thumbs up and down and it learns from its mistakes, but no weights get GOOD, BAD, NOT GOOD and NOT BAD all right.
- **Word pieces.** How a language model's tokens are made: six Atari titles start as letters, and each push glues the commonest pair of neighbours into one piece. E+R, S+P, A+C, and at the seventh push SPACE is one piece. Then IDER, which SPIDER and RAIDERS share and no dictionary has.
- **Breeding.** Richard Dawkins' biomorphs: nine numbers draw a creature, and its eight children each have one changed by one. Pick one and it has eight of its own. From a tiny Y, a dozen picks breed a many-legged thing nobody drew.
- **Darts for pi.** Darts at random in a square, and four times the share inside the quarter circle. Ten darts say 2.8, ten thousand 3.1488: each right digit costs a hundred times the darts.
- **Peg board.** Galton's board: balls bounce left or right at random at eight pegs, and the bins make a bell. Lean the board and the bell slides over.
- **Random walkers.** Sixteen walkers, a dot a step any way at random. At 16, 64 and 256 steps they are about 4, 8 and 15 dots out: the square root of the steps.
- **Wires and brains.** Wireworld: electrons run along wire, and a knot of wire lets them through one way only. Draw your own wire with the stick. Then Brian's Brain, which never settles.
- **The drink mixer.** One neuron learns which drinks you like from your yes and no, and sixteen glasses show its idea of your taste. Like ice or lemon but not both, and it never learns it.
- **ELIZA.** Weizenbaum's therapist of 1966, answering with your own words turned round. I AM A BANANA. HOW LONG HAVE YOU BEEN A BANANA?
- **Twenty questions.** The Animal game: it starts knowing only the cat and grows a tree of questions each time it guesses wrong and you teach it.
- **Real or fake.** A real Atari title, or one Tiny GPT made up? You say, then a judge that knows only which letter pairs are common. KWIBBLE was sold.

That is every room the plan had (decision 61). The cartridge is 256K since it filled 128K.

![Iced or hot after training](assets/sure.png) ![The Chaos game](assets/chaos.png)
![K-Means Stepper](assets/kmeans-converged.png) ![The Flock](assets/flock.png)
![Decision tree](assets/tree-iced.png) ![Dividing line](assets/neuron-slope.png)
![Life](assets/life-soup.png) ![Life, paused](assets/life-paused.png)
![Datasaurus](assets/datasaurus-dino.png) ![Datasaurus: the star](assets/datasaurus-star.png)
![Best fit: the level line](assets/bestfit-flat.png) ![Best fit: matched](assets/bestfit-matched.png)
![Mean vs median](assets/meanmedian-top.png) ![Nearly English](assets/nearly-3.png)
![Mandelbrot](assets/mandel-fine.png) ![Mandelbrot, in bands](assets/mandel-bands.png) ![Mandelbrot, zoomed in once](assets/mandel-zoom.png)
![Tiny GPT](assets/gpt-start.png) ![Tiny GPT, two minutes in](assets/gpt-room.png)
![Every town: the towns as dealt](assets/route-tangle.png) ![Every town: untangled](assets/route-done.png)
![Matchboxes: its move, the beads as lines](assets/hexapawn-think.png) ![Matchboxes: after 201 games](assets/hexapawn-trained.png)
![Mouse in a maze: after the first run](assets/maze-early.png) ![Mouse in a maze: forty runs on](assets/maze-learned.png)
![Memory that repairs: damaged](assets/hopfield-damaged.png) ![Memory that repairs: mended](assets/hopfield-mended.png)
![Langton's ant: the mess](assets/ant-mess.png) ![Langton's ant: the highway](assets/ant-highway.png)
![One-line worlds: rule 30](assets/oneline-30.png) ![One-line worlds: rule 90](assets/oneline-90.png)
![Threshold dial at 64](assets/threshold-64.png) ![Threshold dial at 42](assets/threshold-42.png)
![Twelve steps: no reviews](assets/steps-none.png) ![Twelve steps: four reviews](assets/steps-four.png)
![Next word: Canberra](assets/nextword-canberra.png) ![Next word: Sydney](assets/nextword-sydney.png)
![Ball on a slope: the shallow valley](assets/slope-shallow.png) ![Ball on a slope: the deep valley](assets/slope-deep.png)
![Rigged exam at k = 9](assets/exam-9.png) ![Rigged exam at k = 1, the test points](assets/exam-1.png)
![Biased coin after 10 tosses](assets/coin-10.png) ![Biased coin after 200 tosses](assets/coin-200.png)
![Good or bad: NOT GOOD says GOOD](assets/words-notgood.png) ![Good or bad: after two lessons](assets/words-taught.png)
![Word pieces: letters only](assets/pieces-letters.png) ![Word pieces: SPACE in one piece](assets/pieces-space.png)
![Breeding: the first brood](assets/breeding-start.png) ![Breeding: fourteen picks later](assets/breeding-14.png)
![Darts for pi: ten darts](assets/darts-10.png) ![Darts for pi: ten thousand](assets/darts-10000.png)
![Peg board: a ball falling](assets/pegs-falling.png) ![Peg board: 500 balls](assets/pegs-500.png)
![Random walkers: 16 steps](assets/walkers-16.png) ![Random walkers: 256 steps](assets/walkers-256.png)
![Wires and brains: the clock and two diodes](assets/wires-diodes.png) ![Wires and brains: Brian's Brain](assets/wires-brain.png)
![The drink mixer: the start](assets/drinks-start.png) ![The drink mixer: learning](assets/drinks-learning.png)
![ELIZA](assets/eliza.png) ![Twenty questions: is it a cat?](assets/animals-cat.png) ![Twenty questions: it gives up](assets/animals-giveup.png)
![Real or fake: a title](assets/fake-title.png) ![Real or fake: answered](assets/fake-answered.png)

## What is checked

`make test` runs these. The arithmetic and format checks each include a control that must fail, so a pass means something:

- **The arithmetic.** Both multiply routines against Python on 56,832 products each. The network's training on the 6507 against `sims/nn_model.py`, every weight after every step, for 0 to 4 hidden neurons (`tests/maths/`).
- **The map.** Sailed by joystick beside `sims/lab_map.py`: every dot, both lines of text, the boat and the rooms visited are the model's after every push, over all six islands and their lists, rooms entered and left with SELECT, the whirlpool, the lighthouse, the harbour's four pages, and RESET (`tests/test_map.py`). Every other room's test goes in through the harbour's list.
- **The cartridge.** Driven with the joystick in a cycle-exact 6507: Iced or hot's weights equal the model's through 1,500 training steps, it reaches SURE at the epoch the model says, one neuron never does, every HIDDEN and RATE setting trains, every frame is 262 lines, and no read or write strays (`tests/test_lab.py`).
- **The Chaos game.** Driven with the joystick, its picture equals `sims/chaos_model.py`'s dot for dot at five settings, and after a corner is moved and after RESET (`tests/test_chaos.py`).
- **K-Means Stepper and the Flock.** The same way: after every step, and after every frame, the cartridge's state and picture equal the model's (`tests/test_kmeans.py`, `tests/test_flock.py`).
- **Decision tree.** Each question asked by joystick: after every one the picture equals `sims/tree_model.py`'s dot for dot, and at the end so do both scores, on all four sets (`tests/test_tree.py`).
- **Dividing line.** Each nudge by joystick: after every one the weights, the counts and the picture equal `sims/neuron_model.py`'s, with the line learned, placed by hand, and never learned on the drinks pattern (`tests/test_neuron.py`).
- **Life.** Its grid equals `sims/life_model.py`'s after every frame, part way through a generation included, for every seed and for patterns drawn with the stick (`tests/test_life.py`).
- **Datasaurus.** For all thirteen sets the five sums equal `sims/datasaurus_model.py`'s to the last bit, and so do the numbers shown and the picture (`tests/test_datasaurus.py`).
- **Best fit.** The machine's line as the cartridge works it out equals `sims/bestfit_model.py`'s, and for every line set by joystick so do the area and the picture (`tests/test_bestfit.py`).
- **Mean vs median.** For every pay set by joystick, the sum, the mean, the median, the count above the mean, the text and the picture equal `sims/meanmedian_model.py`'s (`tests/test_meanmedian.py`).
- **Nearly English.** Through a thousand letters at every setting, the page on the cartridge is the one `sims/nearly_model.py` writes from the same dice (`tests/test_nearly.py`).
- **Mandelbrot.** On every frame the picture so far, and between dots the count of multiplies, equal `sims/mandel_model.py`'s; with both shortcuts the finished picture is the plain one's; eight zooms give the model's eight views (`tests/test_mandel.py`).
- **Tiny GPT.** After every letter, the dice, the title, the finished titles, the odds and the attention bars equal `sims/gpt_model.py`'s, which scores 3.51 bits a letter in whole numbers against the notebook's 3.52 (`tests/test_gpt.py`).
- **Every town.** On every frame the route, its length and the tries equal `sims/route_model.py`'s with the same dice, untangling and cooling, after a town is moved and after RESET; whenever the drawing has caught up the picture is the model's roads and towns dot for dot (`tests/test_route.py`).
- **Matchboxes.** At every turn the board, the beads in all 19 boxes and the counts equal `sims/hexapawn_model.py`'s with the same dice, played by joystick and against white at random and at its best, and so does the picture; against the best it loses its last game and wins every one after (`tests/test_hexapawn.py`).
- **Mouse in a maze.** On every frame the mouse, all 384 of its numbers, the runs and the dice equal `sims/maze_model.py`'s, and the picture dot for dot, through 30 runs, the cheese moved, SLOW, RESET and the second maze (`tests/test_maze.py`).
- **Memory that repairs.** On every frame every cell and overlap equal `sims/hopfield_model.py`'s with the same dice, and the picture dot for dot when settled: damaged pictures mended, cells harmed by the cursor mended, and with 16 taught, stuck (`tests/test_hopfield.py`).
- **Langton's ant.** On every frame every dot and ant equal `sims/ant_model.py`'s, past 11,000 steps into the highway, with dots flipped by the cursor and three ants (`tests/test_ant.py`).
- **One-line worlds.** On every frame every dot equals `sims/oneline_model.py`'s: the rule's patterns and the world, for rules flipped by the cursor and chosen by the knob, from one cell and at random (`tests/test_oneline.py`).
- **Threshold dial.** Its counts at all 101 thresholds, the presets it works out and every number and dot it shows equal `sims/threshold_model.py`'s, which reproduces the toy's 96.5%, 95.0%, $2,105 and $11,630 (`tests/test_threshold.py`).
- **Twelve steps.** At each reliability and set of reviews tried, the runs right, both lines of text and every dot (boxes, flags, brackets, solid and hollow beads) equal `sims/drift_model.py`'s, which reproduces the toy's 54, 64, 65, 90 and 100 (`tests/test_steps.py`).
- **Next word.** At every push the sentence, the chart (labels, percents, the mark and every dot of the bars) and both lines equal `sims/nextword_model.py`'s, rolled with the toy's dice, at every HEAT and on every prompt; the capital of Australia comes out Canberra, then Sydney, as in the toy (`tests/test_nextword.py`).
- **Ball on a slope.** At every push every dot of the curve, the ball and the footprints, every line of text and where the ball is equal `sims/slope_model.py`'s, which reproduces the toy's five runs with their step counts: 14, 7, 1, 200 and 113 (`tests/test_slope.py`).
- **Rigged exam.** At every push every dot of the map and the points, every line of text and which points blink equal `sims/exam_model.py`'s, which reproduces the toy's table of train and test accuracy at all seven k, with its sweet spot at k = 9 (`tests/test_exam.py`).
- **Biased coin.** At every push every dot of both curves, the axis and the coin's mark, every line of text and the tosses equal `sims/coin_model.py`'s, which checks that the lowest point of each curve is always found where the console looks for it (`tests/test_coin.py`).
- **Good or bad.** At every push every line of text, the meter and its needle, the cursor, the weights and the phrase equal `sims/words_model.py`'s, which checks that the four phrases can never all be learned (`tests/test_words.py`).
- **Word pieces.** At every push every line of text, every underline and the stream of piece numbers in the cartridge's RAM equal `sims/pieces_model.py`'s, from letters to the end (`tests/test_pieces.py`).
- **Breeding.** At every push the top 64 rows dot for dot, both lines of text, the stick's cell and all nine creatures' genes in the cartridge's RAM equal `sims/breed_model.py`'s, over 49 picks to depth 6 (`tests/test_breed.py`).
- **Darts for pi, Peg board, Random walkers.** At each of their stops, and paused part way, the picture dot for dot and both lines equal the models', `sims/darts_model.py`, `pegs_model.py` and `walkers_model.py`, with the same dice (`tests/test_darts.py`, `test_pegs.py`, `test_walkers.py`).
- **Wires and brains.** At the start of each generation every cell in RAM, the picture dot for dot, both lines and the cursor equal `sims/wires_model.py`'s, in all three worlds, with cells changed by fire (`tests/test_wires.py`).
- **The drink mixer.** After every answer the weights, the drink offered, both lines and every glass equal `sims/drinks_model.py`'s, for a taste it learns and one it cannot (`tests/test_drinks.py`).
- **ELIZA, Twenty questions, Real or fake.** After every push all ten lines of text equal the models'; Twenty questions' whole tree in RAM too, taught all sixteen animals; Real or fake's judge's sum on all 48 titles (`tests/test_eliza.py`, `test_animals.py`, `test_fake.py`).
- **The format.** 3E at 32K to 480K, and B3/S23's 96 by 80 picture from a 3E RAM bank, in two emulators (`sh kit/tests/3e/run.sh`). `tests/3e/HARDWARE.md` is for real cartridges.

`python3 kit/tools/check_page.py` checks the browser player in headless Chrome.

## Build

Needs dasm, Python 3 with Pillow, and for the tests that use it, Node with the atari-2600 checker and Gopher2600.

```
make            # build/hands-on-ai-lab.bin, exactly 262,144 bytes
make test       # the checks above
make release    # copy the ROM to downloads/ for the web player
make run ARGS="--frames 1500 fire@60 fire@120 fire@200"   # frame by frame, with a profiler
```

## Read these

- `MANUAL.md`: the manual. How to play, the islands, a walk through the history of AI from 1763 to now, and every room.

1. `docs/00-original-concept.md`: the idea, in Michael's words.
2. `docs/01-ideas.md`: the first list of ideas.
3. `docs/02-neural-net-plan.md`: the neural network worked through.
4. `docs/03-lab-plan.md`: the plan. Every idea on one cartridge, with a map of themes to find them and knobs in each room.
5. `docs/04-maths-spec.md`: the network's exact arithmetic, measured on the 6507.
6. `docs/05-ai-toys.md`: which of Michael's [AI Toys](https://aitoys.borck.education/) become rooms, and the house rules taken from them.
7. `docs/06-more-rooms.md`: Mandelbrot's shortcuts, a decision tree, a tiny language model, more word rooms, and the Atari as a terminal.
8. `docs/07-security-lab.md`: what is left to build, and a sibling cartridge for security.
9. `docs/rooms/`: a specification for each room, with its "wait, what?" moment.
10. `docs/decisions.md`: what is settled and what is open.
11. `docs/sources.md`: where each claim came from, and which are measured.

## Layout

| Path | What |
|---|---|
| `kit/` | The lab kit, the framework this cartridge shares with others: the frame, the 96 by 80 picture with its cursor, input, text, dots, help pages, the multiply, a cycle-exact 6507 and the test tools. A copy of [atari-lab-kit](https://github.com/retroverse-studios/atari-lab-kit); `kit/KIT.md` is its manual. Not edited here |
| `src/main.asm` | The cartridge: its slices, its rooms and their variables. `cart_rooms.inc`, `cart_menu.inc` (the rooms' names) and `cart_fixed.inc` are what it hands the kit; `rooms/map.inc` is room 0, the map |
| `src/rooms/` | One file per room. Each room is its own program in its own slice. The last eight share `room_base.tpl`, their help page, scheduler and text |
| `src/maths/` | The multiply and the network |
| `sims/` | The Python models, the answer keys |
| `notebooks/` | `atari_titles_gpt.ipynb` trains the tiny language model on `data/titles.txt` and compares it with Shannon's letter tables |
| `tools/` | This cartridge's table generators; `make_more.py` for the last eight rooms |
| `play/`, `index.html`, `assets/`, `downloads/` | The web page and the browser player |

## Credits

The 96 by 80 picture and the 6507 model come from [B3/S23](https://github.com/retroverse-studios/b3s23), Conway's Game of Life for the 2600. The browser player is [Stellerator](https://github.com/6502ts/6502.ts) by Christian Speckner (`play/LICENSE-stellerator.md`). The companion Python package is [Hands on AI](https://github.com/michael-borck/hands-on-ai).

## How this is made

Michael Borck sets the direction and decides. The code, the tools that check it and the documents were written with Claude, an AI model made by Anthropic, working in Claude Code, and are checked by the scripts kept beside them.

Source code and ROMs: MIT licence (`LICENSE`). Documents: CC BY-NC-SA 4.0 (`LICENSE-DOCS`). Atari is a trademark of its owner, which has no connection with this project.
