# Ideas

A list, not a plan. Each idea says what it is, what a 2600 version could be, and a guess at how well it fits. Nothing here has been measured. `sources.md` says where each claim comes from.

## What there is to work with

From B3/S23's 16K cartridge, as built and checked:

- A 6507 at 1.19 MHz, with about 5,000 cycles of each frame free while a full picture is on screen, and about four times that with the picture off.
- 2K of RAM and 16K of ROM, with no processor in the cartridge.
- A picture of 96 by 80 single pixels, in one colour, with a 30 Hz flicker.
- A line of 24 characters of text.
- A menu worked with the joystick.

So anything that can be shown as dots, lines or a few words, and worked out a little at a time, is a candidate. Anything that needs fast arithmetic on fractions is slow, because the 6507 cannot multiply. Anything that needs typing is awkward, because the console has a joystick.

## The ideas Michael named

| Idea | What a 2600 version could be | Fit |
|---|---|---|
| Mandelbrot set | The set at 96 by 80, drawn a point at a time as you watch. The joystick moves a box and fire zooms in | Good. A picture would take minutes, not seconds, and that is part of the show |
| Monte Carlo simulation | Darts thrown at a square with a circle in it, and an estimate of pi that settles as they land. Or balls falling through a board of pegs until a bell curve builds up | Good, and easy |
| Bayesian statistics | A coin of unknown bias is tossed, and a curve of belief about the bias narrows with each toss | The sums are easy. Making it worth watching is the hard part |
| ELIZA | The 1966 program that answers like a therapist. Its script would fit in the ROM and its words on the text line | Possible, and the one people would talk about. Typing letters with a joystick is slow, so it wants a keyboard controller or a clever way to pick words |
| Flocking birds | Reynolds' three rules: keep apart, line up, stay together. Sixteen or so birds as dots | Good. Each bird looks at every other, which is the cost |

## More in the same spirit

Each of these is a simple rule that does something that looks like thought or like nature.

| Idea | What it is | Fit |
|---|---|---|
| A machine that learns a game | Hexapawn, or noughts and crosses, played by a table of moves that starts ignorant. Losing moves are struck out, so it gets better as you beat it. Martin Gardner described a hexapawn machine made of matchboxes. He is also how the world heard of Life | Good. The table fits in the RAM, and the player can see it learn |
| Perceptron | Two kinds of dots on the screen and a line between them. Each mistake nudges the line until it splits them | Good. Small, and it shows learning as movement |
| A memory that repairs a picture | A Hopfield network: a small grid is taught a few letters, then shown a damaged one, and settles back to the clean one | Fits on a grid of about 8 by 8 |
| Langton's ant | An ant turns left or right by the colour of its square and flips it. After about ten thousand steps of mess it builds a road | Very easy. Nearly free beside Life |
| Other cellular automata | Rule 30 and rule 110 scrolling down the screen, Brian's Brain, Wireworld | Easy. The Life engine is most of the way there |
| A mouse in a maze | A maze is drawn, a mouse explores it, and on the second run it goes straight through | Good |
| Evolution | A population of simple shapes or walkers, bred from the best of each generation | Fits if a creature is a handful of bytes |

## What VectorFall suggests

Michael's second message points at VectorFall, a lab of algorithms that runs on a graphics card, described by its author as personal supercomputing. None of it runs on a 2600 as it is. But most of its rooms have a small ancestor that would.

| VectorFall has | A small version for the 2600 |
|---|---|
| Life and other live simulations | B3/S23, and the other automata above |
| A fractal room: escape-time sets, and text drawn by the chaos game | The Mandelbrot set above. And the chaos game itself: pick a corner of a triangle at random, move half way to it, plot a dot, repeat. A Sierpinski triangle appears out of noise. Almost free to compute |
| A simulation room: Monte Carlo runs over many possible futures | The darts and the peg board above. Or a random walk: a hundred walkers leave the middle and the screen shows how far chance takes them |
| A particle room: bodies that attract, merge and die | Two or three bodies in orbit under gravity, leaving trails. Or the flocking birds |
| A planner: rosters and routes, found by search and checked against a simple method | The travelling salesman: twelve or so towns, a route drawn through them, and the tangles coming out as the search improves it |
| A text engine that continues a text from counts of what follows what | Shannon's experiment: letters chosen by how often each follows the last. The screen fills with words that are nearly English. It needs no typing, which ELIZA does |
| A reservoir room: a fixed random network with a small trained readout | The perceptron above is the honest small version |
| A lineage hall: the card's speed set against every leading supercomputer since the Cray-1 | The console timing itself on a small sum and placing itself in that history. The Cray-1 and the Atari 2600 arrived within a year or so of each other, which is a good line for a title screen |
| Sound and photo rooms | Nothing worth doing. The 2600's two voices and one-bit picture are too far away |

## A first three

If this is built, start with three that show different things and share one screen of dots:

1. **Flocking birds.** Movement, and the most alive to look at.
2. **The Mandelbrot set.** The one everybody knows, and the proof that the console can do real arithmetic if you wait.
3. **A machine that learns hexapawn.** The only one of the three you play against, and the nearest to what "AI" meant in the 1960s.

Then the chaos game and Langton's ant, which cost almost nothing once the screen exists.

ELIZA goes last. It is the best story and the hardest to make pleasant to use.

## What would have to be found out first

- How long a Mandelbrot picture takes. It needs a multiply routine written and timed. Everything said above about minutes is a guess.
- How many birds can be updated at a speed that looks like flight.
- Whether a line can be drawn into the 96 by 80 picture fast enough for the travelling salesman.
- Whether text can be more than one line. ELIZA and Shannon's experiment both want several.
- What others have already done. Nobody has looked for Mandelbrot, ELIZA or flocking programs for the 2600, and there are likely to be some.
