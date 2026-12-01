# The map: specification of room 0

**Status, 2026-12-01:** built, from decision 52. The model is `sims/map_model.py`; the test is `tests/test_map.py`.

## What it is for

**Finding the rooms.** A list of 23 shows its top and its bottom, and the rooms in its middle go unfound. The map puts the rooms on five islands, one theme each, so every room is on a short list that fits one screen, and the island says what kind of idea a room is before it is opened.

## The screen

![The map, the boat in the harbour](../../assets/map.png)

- **Five islands**, each with its name under it and a hut for each of its rooms. A hut is filled once its room has been visited.
- **The whirlpool**, top right: a room not yet seen.
- **The lighthouse**, on the quay: the picture, scanlines or flicker.
- **The harbour**, bottom right, where the boat starts: every room, A to Z.
- **The boat**: a hull of six dots and the cursor, white, for a sail.
- **The status line** says where the boat is: the island's name, `HARBOUR: EVERY ROOM`, `WHIRLPOOL`, `LIGHTHOUSE: THE PICTURE`, or on open sea `HANDS-ON AI LAB`.
- **The knob line** says what fire does there: `FIRE: LAND   SEEN 2 OF 5`, `FIRE: THE LIST, A TO Z`, `FIRE: SOMEWHERE NEW`, `SCANLINES. FIRE: FLICKER`. On open sea, `SEEN  9 OF 23 ROOMS`.

The islands, as Michael agreed them:

| Island | On screen | Rooms |
|---|---|---|
| Simple rules, big surprises | `SIMPLE RULES SURPRISE`, label RULES | Life, Langton's ant, One-line worlds, Flock, Chaos game |
| How a machine learns | `HOW A MACHINE LEARNS`, LEARNS | Dividing line, Iced or hot, Ball on a slope, Decision tree, Memory that repairs, Biased coin |
| Words | `WORDS` | Nearly English, Next word, Tiny GPT, Twelve steps, Good or bad, Word pieces |
| Learning by trying | `LEARNING BY TRYING`, TRYING | Matchboxes, Mouse in a maze, Every town, Mandelbrot, Breeding |
| Numbers that fool you | `NUMBERS THAT FOOL YOU`, NUMBERS | Datasaurus, Mean vs median, Best fit, K-means stepper, Threshold dial, Rigged exam |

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

- **The picture** is drawn in `sims/map_model.py` and kept in slice 0 as 64 rows of 12 bytes. The map copies it a row a unit through `FarRd` and `PutRow`, then fills the huts of the rooms visited, then draws the boat.
- **The boat** lights only the dots of its hull that were not lit, and remembers which, so sailing over an island leaves the island as it was. Where it is: the first of eight boxes holding it.
- **Kept from room to room**, in the cartridge's RAM bank 2: the boat, the rooms visited, and which screen to open next. `MapKeep`, in the fixed slice, copies the eight bytes there and back. The kit clears only bank 0, the picture. At power on the bytes are not yet marked as kept, so the boat starts in the harbour with nothing seen.
- **Landing** keeps the list's number and starts room 0 again, which then opens the list and clears the number. So SELECT from a list, or from a room, always comes back to the sea. The kit leaves SELECT to room 0 itself, so the lists check for it.
- **The whirlpool** takes the frame count, 0 to 31 folded into 0 to 22, and counts on from that room, round, to the first not yet seen. Once every room has been seen it goes to that first room anyway.
- **The lighthouse** flips the kit's `flicker` variable (`KIT_DISPLAY_SWITCH`), which every room then draws with until the console is switched off.

## Must reproduce

`tests/test_map.py` sails the map by joystick beside the model. After every push, once the map has finished drawing, every dot of the picture, both text lines, the cursor, the boat, the screen and the rooms visited are the model's. It lands on all five islands and goes through each list both ways round, goes into a room from each and comes back with SELECT, goes left and SELECT back to sea, uses the whirlpool three times, switches the picture at the lighthouse and back, goes down the harbour's list over its four pages and back round, visits every room, uses the whirlpool once more with every room seen, pushes the boat into two corners, and presses RESET. Every frame is 262 lines.

Every other room's test now goes in the way a teacher would: fire at the harbour, down the list to the room, fire.

## Not yet

- **Sound**: a splash on landing.
- **The other labs' maps.** Hands-on Security Lab and Hands-on Algorithms Lab are to open the same way, with islands of their own. The map comes into the kit when they do.
- **Remembering the visits** past switching off, with a SaveKey.
