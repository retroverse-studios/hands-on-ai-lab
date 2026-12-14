# Hands-on AI Lab: the manual

Thirty-six ideas about machines that learn, each one a room you can play with in about ninety seconds, on an Atari 2600. Every number on the screen is worked out by the console itself, while you watch.

## What AI is

Artificial intelligence is the name for getting a machine to do things that seem to need thought: recognise a face, finish a sentence, win a game, find a route. The name dates from a summer meeting at Dartmouth College in 1956, and people have argued about what it covers ever since. A useful habit is to ask of any AI not "is it intelligent?" but "what is it actually doing?" Every room here is an answer small enough to watch.

Six ideas run through the rooms, an island each.

**Simple rules surprise.** Nobody has to design the clever thing. A few plain rules, followed by many small parts at once, can make patterns nobody wrote down. It is the oldest hint that a mind might be built from things that are not minds.

**A machine can learn.** The older way was to write the rules in by hand. The way that won is to show the machine examples and let it adjust thousands of small numbers, called weights, until its answers come out right. Nobody tells it the rule, and afterwards nobody can easily read the rule out of it.

**Words are numbers too.** A language model does one thing: given the words so far, it gives odds for the next one, and rolls. Everything a chat model says is made that way, one piece at a time. That is why it can be fluent and wrong in the same breath.

**Learning by trying.** Some things have no examples to learn from, only a reward at the end: the game won, the cheese found. A machine can learn from that alone, by trying, and by search.

**Numbers can fool you.** A model is judged by numbers, and numbers mislead: a 96% that ships most of the faults, a perfect mark on an exam the model set itself. Half of working with AI is knowing which numbers to distrust.

**Chance makes shapes.** Randomness is not the opposite of order. Used on purpose, dice draw triangles, measure pi and make a bell.

None of this needs a big computer to understand. The chat models of today differ from the rooms here in size, by a factor of billions, far more than in kind. That is the reason for doing it on a console from 1977.

## Where it came from

It began as one small idea: a 4K cartridge, the size of most 2600 games, with a single neural network learning which drinks you like. That room is still here, as Iced or hot. Then another idea needed a room, and another, and the cartridge grew to hold them: 128K, and now 256K.

No 2600 cartridge sold in the console's lifetime came close. Most games of 1977 to 1982 were 2K or 4K. Bank switching, from about 1981, made 8K and then 16K possible, and a handful of games at the very end reached 32K. This cartridge is eight times the biggest of them. A publisher in 1983 would have needed six or more cartridges to sell it, about one for each island of the map.

It fits on one because the 2600 kept going after its makers stopped. Homebrew programmers took Tigervision's bank switching of 1982, extended it into the format called 3E, and flash cartridges made a quarter of a megabyte cheap. AI is a modern idea, so it runs on the modern 2600.

What did not change is the rule that matters: there is no processor in the cartridge. The console's own 6507, running at 1.19 MHz with 128 bytes of memory of its own, does every sum: every weight of the neural networks, every step of the searches, every dice roll.

## Getting started

**What you need.** Any one of:

- An Atari 2600 or 7800 with a flash cartridge that runs the 3E format, such as an UnoCart or a PlusCart. Copy `hands-on-ai-lab.bin` to it and choose it.
- Stella, the emulator, with the cartridge type set to 3E.
- A web browser: [hands-on-ai.retroverse.studio](https://hands-on-ai.retroverse.studio/).

A joystick in the left port is all it needs.

**The map.** The cartridge opens on a map of six islands. You are the boat, starting in the harbour.

| | On the sea | On an island's list |
|---|---|---|
| Joystick | Sail | Up, down: choose a room. Left: back to sea |
| Fire | Land on an island, and see its rooms | Go into the room chosen |
| Select | | Back to sea |
| Reset | A new voyage: the boat home, nothing seen | |

The bottom two lines say where you are and what fire does there. Three places are not islands:

- **The harbour** lists every room, A to Z. Teachers: this is the quick way to send a class to one room.
- **The whirlpool** takes you to a room you have not been into yet, chosen at random.
- **The lighthouse** changes how the picture is drawn: scanlines, steady but with a fine dark line between rows, or flicker, solid but shimmering. Choose whichever looks better on your screen or projector.

Each room you visit fills in a hut on its island and gets a star on its island's list, so you can see what you have explored.

**In every room.** Each room opens on a help page saying what it is and how to drive it. Fire starts it. Select always comes back to the map, with the boat where you left it. Reset starts the room's experiment again.

Most rooms have knobs, settings you can turn, shown on the bottom line. The common pattern: fire runs and pauses; while paused, left and right choose a knob and up and down change it. Where a room does something different, its help page says so.

## The islands

The islands came about as a way to organise the rooms: a map to explore instead of a long list, with the rooms on each island sharing a theme, which also makes a good order for a demonstration.

| Island | What its rooms have in common | Rooms |
|---|---|---|
| **Simple rules surprise** | A rule you can write in one line, and a result nobody wrote | Life, Langton's ant, One-line worlds, Flock, Wires and brains |
| **How a machine learns** | Machines that change themselves from examples | Dividing line, Iced or hot, Ball on a slope, Decision tree, Memory that repairs, Biased coin, The drink mixer |
| **Words** | Machines that write and read, and how much they understand of it | Nearly English, Next word, Tiny GPT, Twelve steps, Good or bad, Word pieces, ELIZA |
| **Learning by trying** | Machines that find answers by search, by reward and by being told | Matchboxes, Mouse in a maze, Every town, Mandelbrot, Breeding, Twenty questions, Real or fake |
| **Numbers that fool you** | Figures that are true and still mislead | Datasaurus, Mean vs median, Best fit, K-means stepper, Threshold dial, Rigged exam |
| **Chance makes shapes** | Dice, and the patterns that come out of them anyway | Chaos game, Darts for pi, Peg board, Random walkers |

## A walk through the history of AI

The rooms were not chosen as a history, but taken in order of when their idea first appeared, they make one. It starts with a clergyman's essay on chance in 1763 and ends with the chat models of the 2020s.

| Year | Who | The idea | Room |
|---|---|---|---|
| 1763 | Thomas Bayes | How to change a belief when evidence comes in | Biased coin |
| 1805 | Adrien-Marie Legendre | Least squares: the line whose squared misses are smallest | Best fit |
| 1835 | Adolphe Quetelet | The "average man", and what an average hides | Mean vs median |
| 1847 | Augustin-Louis Cauchy | Gradient descent: step downhill by the slope | Ball on a slope |
| 1889 | Francis Galton | The bean machine: many random bounces make a bell | Peg board |
| 1905 | Albert Einstein, Karl Pearson | The random walk: it spreads as the square root of time | Random walkers |
| 1940s | Radar operators | Setting a threshold: which mistakes cost more | Threshold dial |
| 1946 | Stanislaw Ulam, John von Neumann | The Monte Carlo method: an exact number from dice | Darts for pi |
| 1948 | Claude Shannon | Writing by counting which letter follows which | Nearly English |
| 1951 | Evelyn Fix and Joseph Hodges | Nearest neighbours | Rigged exam |
| 1957 | Stuart Lloyd | K-means: groups that the method makes up | K-means stepper |
| 1958 | Frank Rosenblatt | The perceptron: one neuron, nudged | Dividing line |
| 1962 | Martin Gardner, after Donald Michie | A machine of matchboxes that learns a game | Matchboxes |
| 1966 | Joseph Weizenbaum | ELIZA: a therapist that turns your words round | ELIZA |
| 1970 | John Conway | Life | Life |
| 1973 | David Ahl's *101 BASIC Computer Games* | Animal: a program that learns by being told when it is wrong | Twenty questions |
| 1977 | | **The Atari 2600 goes on sale** | |
| 1980 | Benoit Mandelbrot | The Mandelbrot set, and the cost of asking every dot | Mandelbrot |
| 1982 | John Hopfield | A memory that is a shape the network falls into | Memory that repairs |
| 1983 | Stephen Wolfram | Rules of eight bits, from order to chaos | One-line worlds |
| 1983 | Scott Kirkpatrick and others | Simulated annealing: sometimes make it worse on purpose | Every town |
| 1986 | Richard Dawkins | Biomorphs: creatures bred by picking, from nine genes | Breeding |
| 1986 | Chris Langton | An ant that builds a highway after ten thousand steps | Langton's ant |
| 1986 | Ross Quinlan | Decision trees, learned from examples | Decision tree |
| 1986 | David Rumelhart, Geoffrey Hinton, Ronald Williams | Training hidden layers, the answer to the perceptron's limits of 1969 | Iced or hot |
| 1987 | Craig Reynolds | A flock with no leader | Flock |
| 1987 | Brian Silverman | Wireworld: electrons, diodes and gates from one rule | Wires and brains |
| 1988 | Michael Barnsley | The chaos game: order out of dice | Chaos game |
| 1989 | Chris Watkins | Q-learning: from reward alone | Mouse in a maze |
| 1992 | | **Atari stops making the 2600** | |
| 1992 | David Goldberg and others | Machines that learn your taste from what you rate | The drink mixer |
| 1994 | Philip Gage | Byte-pair encoding: glue the commonest pair, again; now how language models cut text into tokens | Word pieces |
| 2002 | Bo Pang, Lillian Lee, Shivakumar Vaithyanathan | "Thumbs up?": learning whether a review is good or bad from its words | Good or bad |
| 2014 | Ian Goodfellow and others | A generator and a judge, each trained against the other | Real or fake |
| 2017 | Justin Matejka and George Fitzmaurice | The Datasaurus: thirteen sets with the same summary | Datasaurus |
| 2017 | Ashish Vaswani and others | The transformer, the design inside chat models | Tiny GPT |
| 2020s | | Chat models: odds for the next word, and a roll | Next word |
| 2020s | | AI agents: many steps, and errors that compound | Twelve steps |

Twenty of the thirty-six ideas are younger than the console they run on here. Several are from the years it was in the shops: when Hopfield published his memory and Wolfram his rules, you could buy a 2600 new.

**As a course.** Following the table from the top is one way to use the cartridge over several lessons: chance and averages, then the first learning machines, then search and emergence, then language. Each idea leans on the ones before. The perceptron of 1958 (Dividing line) cannot learn the drinks pattern; Iced or hot shows the hidden layer of 1986 that can. Shannon's letter counting of 1948 (Nearly English) and the transformer of 2017 (Tiny GPT) are fed the same 671 game titles, and at this size write about as well as each other.

## The rooms

Each room below has the one thing it shows, and something to try first. Its help page on the screen has its controls.

### Simple rules surprise

Four of this island's rules have a cartridge of their own: [Hands-on CA Lab](https://hands-on-ca.retroverse.studio/), which adds a sandpile, a forest fire, a maze that grows and Life played as music, and whose manual tells where each rule came from.

**Life.** Nobody wrote what you are watching: the whole program is one rule about a cell and its eight neighbours. *Try:* press Reset until the screen is empty, draw three cells in a row, and run. They blink for ever. Add two more to make five and they fill the screen.

**Langton's ant.** An ant turns right on an empty dot, left on a lit one, and flips it. *Try:* set SPEED to FAST. A ragged blob grows for about 10,000 steps, then a straight highway breaks out and marches off for ever. The rule never changed.

**One-line worlds.** Each row is made from the one above by a rule of eight bits, drawn at the top so you can flip any bit. *Try:* rule 30 makes chaos; turn it to 90 for Sierpinski's triangle; rule 110 can compute anything a computer can.

**Flock.** Twelve birds, three small rules each, no leader. *Try:* watch them gather and turn as one, then pause, set ALIGN to 0, and run again: they mill about like midges. Steer the hawk into them.

**Wires and brains.** One rule about neighbours carries signals: electrons run along wire, and a small knot of wire lets them through one way only. *Try:* watch the electrons stop at the lower diode, then put the cursor in its gap and press fire to fill it: they get through. Reset for Brian's Brain, which never settles.

### How a machine learns

**Dividing line.** One neuron is a straight line that parts two kinds of point, nudged each time it gets one wrong. *Try:* the SLOPE points: learned in ten nudges. Then the ICED points: it swings for ever and never settles.

**Iced or hot.** You like an iced drink on a hot day and a hot drink on a cold one. No single straight line can learn that. *Try:* run it with HIDDEN 0 and it stops at 3 of 4 right. Set HIDDEN to 2: in about 200 rounds it says SURE.

**Ball on a slope.** Training is stepping downhill by the slope under your feet. *Try:* drop the ball at 8.8 and it settles in the shallow valley. Drop it at 1.0 and it finds the deep one, at less than half the error. It never knew the other valley was there.

**Decision tree.** A tree learns by asking yes-or-no questions, each a straight cut. *Try:* the ICED points. It gives up at once, 16 of 32. Set STUCK to ASK and three questions get all 32.

**Memory that repairs.** A Hopfield network is taught some pictures; show it a damaged one and the damage heals, cell by cell. *Try:* harm the face yourself and watch it mend. Teach it more than about nine pictures and they blur into each other.

**The drink mixer.** One neuron learns which drinks you like from your yes and no. *Try:* say yes only to drinks with ice and no sugar; in about twenty answers the filled glasses are the ones you would pick. Then like ice or lemon but not both: it never gets there.

**Biased coin.** A belief is a curve, and every toss bends it. *Try:* toss ten times: 7 heads. OPEN, who started with no idea, now guesses 0.67; SURE, who started sure the coin was fair, still says 0.53. Hold fire to 200 tosses and they agree.

### Words

**Nearly English.** Count which letter follows which in 671 Atari game titles, then write by rolling dice. *Try:* turn LOOK BACK from 0 to 3, from alphabet soup to COSMIC SWAR WORLD, and then to real titles copied whole.

**Next word.** A language model gives odds for the next word and rolls. *Try:* the capital of Australia: CANBERRA, 62%. Ask again: SYDNEY, the second bar at 24%, which was there all along.

**Tiny GPT.** The design inside the chat models, a transformer, with 4,688 weights instead of hundreds of billions. *Try:* watch the odds for each letter come up before it is chosen. The model never chooses; it only gives odds.

**Good or bad.** A model that adds up words cannot read. *Try:* build NOT GOOD: it says GOOD, because NOT is worth 0. Teach it otherwise with fire and down, then teach it GOOD, BAD and NOT BAD too: it never gets all four right.

**Word pieces.** Language models read pieces, not letters or words, and nobody designed the pieces. *Try:* press fire seven times and watch SPACE become one piece in all three titles; keep going for IDER, a piece no dictionary has.

**ELIZA.** The famous therapist of 1966 answers with your own words turned round. *Try:* say I AM A BANANA. It asks how long you have been one.

**Twelve steps.** Small errors compound, and a wrong answer does not look wrong. *Try:* twelve steps each 95% right: only 54 of 100 runs come out right, and the 46 wrong ones finish as tidily as the rest. One review at the end catches ten more; four spread through catch them all.

### Learning by trying

**Matchboxes.** A machine of matchboxes and beads learns hexapawn with nobody telling it how to play. *Try:* set WHITE to BEST and SPEED to FAST. It loses 12 games to a perfect player, then never again.

**Mouse in a maze.** Learning from reward alone. *Try:* the first run takes 620 steps. Watch the glow spread back from the cheese, run after run, until it goes straight there in 16.

**Every town.** Twelve towns have 20 million routes. *Try:* watch the console comb out the crossings, two roads at a time, and stop after about 200 tries. Move a town and it untangles again.

**Breeding.** Selection alone can build a shape nobody drew. *Try:* pick whichever child has the most going on, a dozen times or so. A tiny Y becomes a many-legged thing, the same on both sides, and the line under it shows the nine numbers that are all it is.

**Twenty questions.** It guesses your animal down a tree of questions, and when it is wrong you teach it. *Try:* teach it a few animals, one question each. Soon it finds any of them in a handful of questions, every one of which you chose.

**Real or fake.** Is it a real Atari game, or did Tiny GPT make it up? *Try:* guess ten. KWIBBLE was sold; STAR PHACK was not. A judge that only counts letter pairs does about as well as you.

**Mandelbrot.** A smarter search beats a faster machine. *Try:* let it draw: 31,634 multiplies, a minute. Turn on KNOWN and MIRROR and it draws the same picture, dot for dot, in 9,712.

### Numbers that fool you

**Datasaurus.** A summary does not tell you the shape of the data. *Try:* push right through the sets: a dinosaur, a star, a circle, every one with the same means, spreads and correlation.

**Mean vs median.** One extreme value can drag the mean past everyone. *Try:* hold right to raise the owner's pay. The mean walks past every wage in the building; the median does not move.

**Best fit.** "Best fit" has an exact meaning: the smallest total of squared misses. *Try:* move the line's ends until your number matches the machine's 108, then press fire to see its line on top of yours.

**K-means stepper.** The groups are not in the data. *Try:* step it to the end, then change only where it starts. Two starts, two different and equally confident answers.

**Threshold dial.** Overall accuracy is not evidence that a model works. *Try:* the best headline, 96.5%, ships 29 of 50 faults; a detector that flags nothing at all scores 95.0%.

**Rigged exam.** Never mark a model on the exam it set itself. *Try:* push right to k = 1: 100% on the points it learnt from. Press fire for fresh points: 73.3%, and the ones it gets wrong blink.

### Chance makes shapes

**Chaos game.** A dot jumps half way to a corner picked by dice, again and again. *Try:* set SPEED to FAST and wait. A triangle made of triangles appears, with a middle no dot ever lands in.

**Darts for pi.** Darts at random in a square measure pi. *Try:* let it stop at 10, 100, 1000 and 10000 darts and watch OFF BY: each right digit costs a hundred times the darts.

**Peg board.** Eight random bounces each, and the bins make a bell. *Try:* run to 500, then push up to lean it: the bell slides over, still a bell.

**Random walkers.** Sixteen walkers, each step any way at random. *Try:* compare how far they get at 16, 64 and 256 steps with the square roots beside it: 4, 8 and 16.

## For teachers

- **Ninety seconds a room** is the aim: the help page, one push, and the moment above.
- **The harbour** is the fastest way to a room by name. The whirlpool is a good way to end a lesson.
- **Stars and huts** last until the console is switched off, or Reset on the map clears them for the next class.
- **Projectors:** if the picture shimmers or looks striped, sail to the lighthouse and switch.
- **Every number is the console's.** Nothing on the screen is a stored answer. Each room was checked against a Python model of the same idea, dot for dot, and the models are in the repository's `sims/` folder for students who want to look inside.

## Credits

Made by Michael Borck at RetroVerse Studios. Several rooms are the 2600 versions of his [AI Toys](https://aitoys.borck.education/), made for his students, and keep their data: Best fit, Datasaurus, K-means stepper, Mean vs median, Threshold dial, Twelve steps (Drift Compounds), Next word (Next Token), Ball on a slope (Gradient Descent) and Rigged exam (Overfit). `docs/sources.md` lists where every number and picture came from. The code, the tools that check it, the documents and the paintings were made with generative AI under his direction.
