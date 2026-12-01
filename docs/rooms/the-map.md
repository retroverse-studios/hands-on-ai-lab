# The map: specification of room 0

**Status, 2026-12-01:** built, from decision 52, and redrawn with a sixth island for the last eight rooms (decision 61). The model is `sims/lab_map.py` (it was `map_model.py` until the kit brought in a model of the same name); the test is `tests/test_map.py`.

## What it is for

**Finding the rooms.** A list of 36 shows its top and its bottom, and the rooms in its middle go unfound. The map puts the rooms on six islands, one theme each, so every room is on a short list that fits one screen, and the island says what kind of idea a room is before it is opened.

## The screen

![The map, the boat in the harbour](../../assets/map.png)

- **Six islands** in two rows of three, each with its name under it and a hut for each of its rooms. A hut is filled once its room has been visited.
- **The whirlpool**, bottom left: a room not yet seen.
- **The lighthouse**, bottom middle: the picture, scanlines or flicker.
- **The harbour**, bottom right, where the boat starts: every room, A to Z.
- **The boat**: a hull of six dots and the cursor, white, for a sail.
- **The status line** says where the boat is: the island's name, `HARBOUR: EVERY ROOM`, `WHIRLPOOL`, `LIGHTHOUSE: THE PICTURE`, or on open sea `HANDS-ON AI LAB`.
- **The knob line** says what fire does there: `FIRE: LAND   SEEN 2 OF 5`, `FIRE: THE LIST, A TO Z`, `FIRE: SOMEWHERE NEW`, `SCANLINES. FIRE: FLICKER`. On open sea, `SEEN  9 OF 36 ROOMS`.

The islands, as Michael agreed them:

| Island | On screen | Rooms |
|---|---|---|
| Simple rules, big surprises | `SIMPLE RULES SURPRISE`, label RULES | Life, Langton's ant, One-line worlds, Flock, Wires and brains |
| How a machine learns | `HOW A MACHINE LEARNS`, LEARNS | Dividing line, Iced or hot, Ball on a slope, Decision tree, Memory that repairs, Biased coin, The drink mixer |
| Words | `WORDS` | Nearly English, Next word, Tiny GPT, Twelve steps, Good or bad, Word pieces, ELIZA |
| Learning by trying | `LEARNING BY TRYING`, TRYING | Matchboxes, Mouse in a maze, Every town, Mandelbrot, Breeding, Twenty questions, Real or fake |
| Numbers that fool you | `NUMBERS THAT FOOL YOU`, NUMBERS | Datasaurus, Mean vs median, Best fit, K-means stepper, Threshold dial, Rigged exam |
| Chance makes shapes | `CHANCE MAKES SHAPES`, CHANCE | Chaos game, Darts for pi, Peg board, Random walkers |

The sixth island came with the last eight rooms: 36 rooms do not fit five islands of seven at most. The Chaos game moved to it from Simple rules, since its fractal comes out of random jumps.

"Simple rules, big surprises" is 27 characters and a line holds 24, so the screen says `SIMPLE RULES SURPRISE`.

**A list** has the island's name on top, its rooms below, seven a page, with a star by each room visited and the cursor by the one chosen. The status line says `SEEN 2 OF 5`, or on the harbour's list `PAGE 1 OF 4`.

## Controls

| Control | On the sea | On a list |
|---|---|---|
| Stick | Sails the boat: a dot a push, and every other frame while held | Up, down: the room chosen, round from the bottom to the top. Left: back to sea |
| Fire | Lands on an island or at the harbour; the whirlpool goes to a room not yet seen; the lighthouse switches the picture | Into the room chosen |
| Select | Nothing | Back to sea |
| Reset | A new voyage: nothing seen, the boat in the harbour | Nothing |

In a room, SELECT comes back to the sea, the boat where it was.

## How it works

- **The picture** is drawn in `sims/lab_map.py` and kept in slice 0 as 64 rows of 12 bytes, with the huts' places and where each room's name is, which the map reads through `FarRd`: the map's own slice was full. The map copies it a row a unit through `FarRd` and `PutRow`, then fills the huts of the rooms visited, then draws the boat.
- **The boat** lights only the dots of its hull that were not lit, and remembers which, so sailing over an island leaves the island as it was. Where it is: the first of nine boxes holding it: six islands, the harbour, the whirlpool and the lighthouse.
- **Kept from room to room**, in the cartridge's RAM bank 2: the boat, the rooms visited, and which screen to open next. `MapKeep`, in the fixed slice, copies the nine bytes there and back: five of them are the 36 rooms visited. The kit clears only bank 0, the picture. At power on the bytes are not yet marked as kept, so the boat starts in the harbour with nothing seen.
- **Landing** keeps the list's number and starts room 0 again, which then opens the list and clears the number. So SELECT from a list, or from a room, always comes back to the sea. The kit leaves SELECT to room 0 itself, so the lists check for it.
- **The whirlpool** takes the frame count, 0 to 31, and counts on from that room, round, to the first not yet seen. Once every room has been seen it goes to that first room anyway.
- **The lighthouse** flips the kit's `flicker` variable (`KIT_DISPLAY_SWITCH`), which every room then draws with until the console is switched off.

## Must reproduce

`tests/test_map.py` sails the map by joystick beside the model. After every push, once the map has finished drawing, every dot of the picture, both text lines, the cursor, the boat, the screen and the rooms visited are the model's. It lands on all six islands and goes through each list both ways round, goes into a room from each and comes back with SELECT, goes left and SELECT back to sea, uses the whirlpool three times, switches the picture at the lighthouse and back, goes down the harbour's list over its four pages and back round, visits every room, uses the whirlpool once more with every room seen, pushes the boat into two corners, and presses RESET. Every frame is 262 lines.

Every other room's test now goes in the way a teacher would: fire at the harbour, down the list to the room, fire.

## Not yet

- **Sound**: a splash on landing.
- **The other labs' maps.** Hands-on Security Lab and Hands-on Algorithms Lab are to open the same way, with islands of their own. The map comes into the kit when they do.
- **Remembering the visits** past switching off, with a SaveKey.
