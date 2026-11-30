# Mouse in a maze: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/maze_model.py`.

## The one thing it teaches

**Learning from reward alone.** The mouse is told nothing: not where the cheese is, not where the walls are, not which way is good. All it gets is the cheese when it finds it. From that it works out, square by square, how good each move is, and in a few dozen runs it goes straight to the cheese by the shortest way. This is Q-learning, the method behind a great deal of game-playing AI.

## The "wait, what?" moment

> The first run, the mouse wanders for 620 steps, bumping into walls, and when it finally finds the cheese only the square beside it lights up. The next run, the light has crept one square further back. Run after run the glow spreads back from the cheese along the way it came, and at the fortieth run it goes straight there in 16 steps, the shortest way. Nobody showed it the way.

Then tap fire: the cheese moves. The mouse runs to where the cheese was, finds nothing, and the glow there fades; 92 steps later it has found the new place, and the glow starts to spread from there.

## The screen

![After the first run](../../assets/maze-early.png) ![Forty runs on](../../assets/maze-learned.png)

- **The maze**, the kit's 12 by 8 squares: the walls solid; every other square shaded by the best of its four numbers, darkest at none, densest near the cheese.
- **The cheese**, a hollow square.
- **The mouse**, the kit's white cursor.
- **The status line:** `RUN 40  NOW 3   LAST  16`: runs to the cheese so far, the steps in this one, the steps the last one took.
- **The knob line:** `< EXPLORE    10% > FIRE`.

## Controls

| | Running | Paused |
|---|---|---|
| Fire, a tap | Move the cheese to the next of its three places. What the mouse has learned stays | Go on |
| Fire, held two thirds of a second | Pause | |
| Stick | | Left, right: choose a knob. Up, down: change it |
| Reset | The mouse forgets: every number to nought, back to the start | The same |
| Select | Back to the menu | Back to the menu |

| Knob | Values | Starts at | Takes effect |
|---|---|---|---|
| EXPLORE | 0%, 10%, 30%: how often it moves at random rather than by its numbers | 10% | at once |
| RATE | 1, 1/2, 1/4: how far a number moves towards what the move was worth | 1 | at once |
| SPEED | SLOW, a step every 8 frames; FAST, as many as fit, about three a frame | FAST | at once |
| MAZE | 1, 2 | 1 | a new maze, and the mouse forgets |

## The model

- **Numbers.** Each square has four, one for each move, 0 to 255, all nought at the start, in the cartridge's RAM: 384 bytes, a page a move.
- **A move.** A roll under EXPLORE's 0, 26 or 77 out of 256, and the move is a second roll's two lowest bits. Otherwise the move with the highest number; if several share it, the dice choose among them, so a mouse that knows nothing wanders rather than pushing at one wall. A move into a wall leaves the mouse where it was.
- **What a move was worth.** Into the cheese: 255. Otherwise 15/16 of the best number where it landed, less 4 for the step, not below nought.
- **Learning.** The number moves towards that by the difference shifted right by 0, 1 or 2 (RATE 1, 1/2, 1/4): rounded down going up, up going down, so it always gets there.
- **The cheese.** Reaching it ends a run: the mouse goes back to the start. A tap moves it to the next of three places in the maze.
- **The shade.** A square's best number over 16, at most 13; a wall is 16.

## Two choices made in building it, by the model's numbers

- **RATE starts at 1**, replacing a number with what the move was worth. The maze never surprises: a move always goes where it says. At 1/2 the mouse learned more slowly, and after the cheese moved it could circle the old place for over 20,000 steps.
- **A step costs 4.** Without it, squares near where the cheese used to be keep vouching for each other and fade by only 1/16 a visit. Over 160 moves of the cheese in the model, the longest run after one fell from 20,747 steps to 3,828, half of them under 1,284. The glow still reaches the start in the longest maze.

## Work in a frame

| Unit | Longest, ticks |
|---|---|
| 24 numbers to nought | 27.6 |
| Three squares drawn | 27.7 |
| Half the cheese's mark | 23.8 |
| A step, with its square drawn again if its shade changed | 30.1 |
| The cheese moved | 9.2 |

Measured with `make run`. At FAST about three steps a frame.

## Must reproduce

`tests/test_maze.py` drives the room by joystick and runs the model beside it with the same dice. On every frame, once the model has taken as many steps, where the mouse is, all 384 numbers in RAM, the runs, the last run and the dice are the model's; whenever the mouse is moving, every dot of the picture is too.

- the first maze at FAST: 620 steps the first run, 18 by the thirtieth, against a shortest way of 16;
- a tap, the cheese moved: 92 steps the first run after, and 25 runs on;
- pause, the status line, RATE 1/2 and SLOW: 7.5 steps a second;
- RESET; SPEED FAST; MAZE 2, 15 runs;
- every frame 262 lines, no read or write out of bounds;
- the model's own checks: every cheese reachable, and how fast it learns at each EXPLORE and RATE.

## Not yet

- **Drawing walls and placing the cheese** with the cursor, and traps that cost.
- **Arrows** for each square's best move.
- Sound.
