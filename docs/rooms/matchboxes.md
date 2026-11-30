# Matchboxes: room specification

**Status, 2026-11-30:** built, after early build 0.5. The model is `sims/hexapawn_model.py`. The plan (`03-lab-plan.md`) had Matchboxes for hexapawn and noughts and crosses; this is hexapawn.

## The one thing it teaches

**A machine can learn a game with nobody telling it how to play.** In 1962 Martin Gardner described a machine made of matchboxes that learns hexapawn. A box for every position it can face; in each, a bead for every move it can make there. It draws a bead at random and makes that move. When it loses, the bead it played last is thrown away. That is all. It starts out playing at random and losing, and ends unbeatable.

The rule it learns by is the simplest form of reinforcement learning: a move that led to a loss is made less likely, here impossible. Donald Michie's MENACE, a year earlier, played noughts and crosses the same way with 304 boxes.

## The "wait, what?" moment

> Set WHITE to BEST, the strongest player there is, and SPEED to FAST, and let them play. The lost count climbs: 3, 7, 10, 12. Then it stops. Game after game the console wins, against a player who never makes a mistake. On the right, the boxes it learned in are missing beads; the moves that are left are the ones that win.

With the model's dice and the console starting fresh, it loses 12 games against the best white, the last at game 66, and never again. In the test, after four games against you first, it loses 7, the last at game 49. Hexapawn is a win for black with best play, so never losing is possible, and the boxes find it.

Against white at random it learns more slowly, because a random player seldom shows it the positions that lose: over 200 runs it lost about 12 games before it never lost again, but the last loss came anywhere up to game 292.

## The screen

![The console's move: the beads in its box, drawn as lines](../../assets/hexapawn-think.png) ![After 201 games against the best white](../../assets/hexapawn-trained.png)

- **The board**, three by three squares with gaps. Your pawns, white, are checked; the console's, black, are solid; an empty square is faint dots. White moves up, black down.
- **On the console's turn**, every move still in its box is drawn as a short line across the gap that move crosses, and its box is underlined on the wall. A bead is drawn; the other lines go; the move is made.
- **The wall**, on the right: the 19 boxes, each a square outline with up to four beads, two by two dots each. A bead thrown away is a hole.
- **The status line:** `YOUR MOVE  LOST  12/66`: whose move, or who won; and how many games the console has lost, of how many played.
- **The knob line:** `< WHITE      YOU > FIRE`.

## Controls

| | Playing | Paused |
|---|---|---|
| Stick | Move the dot a square a push, when you play white | Left, right: choose a knob. Up, down: change it, and a new game starts |
| Fire, a tap | On your pawn: choose it (it shows denser). Then on a square it can move to: move. Anywhere else: put it back. At a game's end: the next game now | Go on |
| Fire, held two thirds of a second | Pause | |
| Reset | Forget: every box full again, the counts at nought. The knobs stay | The same |
| Select | Back to the menu | Back to the menu |

| Knob | Values | Starts at |
|---|---|---|
| WHITE | YOU; RANDOM, the console plays white at random; BEST, it plays white's best moves, one chosen by the dice | YOU |
| SPEED | SLOW: the beads shown as lines, a pause to read them, a pause at a game's end. FAST: none of that, about a game a frame or two | SLOW |

## The rules, and the boxes

- A pawn moves one square forward into an empty square, or one square forward and across to take. A side wins by reaching the far row, by taking every pawn, or when the other side cannot move. You move first.
- **A box** is kept for each position the console can face, a position and its mirror image as one, as Gardner's were: 19 boxes, 47 beads, at most 4 in a box. The box is kept for whichever of the two is smaller, read square by square from the top left.
- **A bead** stands for one of the console's moves in that box's position, in a fixed order: by the square moved from, then straight on, then taking to the left, then to the right. When the box keeps the mirror image, the move is mirrored back onto the board.
- **The dice** are Nearly English's: a roll times the number of beads, over 256, chooses which. White at random and white's best are chosen the same way.
- **When the console loses**, the bead of its last move is thrown away. When it comes to an empty box it resigns, which is a loss, and the bead before is thrown away.
- **White's best moves** are worked out by the model, which plays every game to its end, and kept in the ROM: for each of the 33 positions white can face, a bit for each move that does best.

## How it fits

- **Two slices.** The room's own (the game's steps, the drawing, the controls) and its rules' (the moves, who has won, the mirror image, the boxes, the dice, white's choice, and the text, which `DrawStr` reads from that slice). `Far`, 16 bytes in the fixed slice, calls the rules and comes back to the room's slice by the kit's own table of rooms, so it keeps nothing on the stack: an earlier version that kept the caller's slice there took the stack one byte past its 12. Every town's search is called the same way.
- **Memory:** 79 of the 86 bytes a room has. The 19 boxes are 19 bytes of it.
- **Its steps** take up to 46 ticks: the box looked up, white's best move found, a box's beads drawn. Each is started only when 48 are left, so one a spell at most.

## Must reproduce

`tests/test_hexapawn.py` drives the room by joystick and plays the model beside it with the same dice. At every turn of yours the board, the beads in all 19 boxes and the counts are the model's, and so is the picture: every square's shading and every box with its beads. At every game's end the beads and counts again.

- four games by joystick, white making the first move on its list, a pawn chosen and its square; the text;
- pause; SPEED to FAST, WHITE to BEST: 90 games, after which it has lost its last and wins every one after; the boxes on the screen;
- RESET, every box full; WHITE at RANDOM, 30 games;
- every frame 262 lines, no read or write out of bounds, the stack inside its 12 bytes;
- the model's own checks: the boxes and beads, that black wins with best play, and how fast it learns against white at random and at its best.

## Not yet

- **Noughts and crosses**, MENACE: 304 boxes in Michie's version, about a byte each, in the cartridge's RAM.
- **Rewards**: MENACE also added beads when it won. Here, as in Gardner's, only losses teach.
- **A curve** of the losses, game by game.
- Sound.
