# What is left, and a sibling: Hands-on Security Lab

**Status, 2026-11-29:** accepted in part (decision 26): security is a second cartridge, in `../hands-on-security-lab`, with Defence in Depth as its first room, and the framework is lifted out as `../atari-lab-kit`. The security half of this page was copied there as that project's starting point. The list of what is left for the AI lab still stands.

## What Michael asked

> What else do we have to add, decision tree? tinyGPT, others? Eliza? Simple crypto/hash? (Drifting a bit off AI, perhaps a different stack, cyber security.) ... Could we do a defence-in-depth game (simplified if needed, there were three levels, basic, budget, budget_risk)?

## Where the AI lab stands

Four rooms of about 35 are built: Iced or hot, Chaos game, K-Means Stepper, Flock. `03-lab-plan.md` and `06-more-rooms.md` list the rest.

**Owed to the framework before many more rooms:**

| What | Why |
|---|---|
| A menu with pages or themes | The menu is one screen of eight lines and holds four rooms. A fifth needs it |
| Room data in the cartridge's RAM | A room has 86 bytes of its own. Life's grid, MENACE's matchboxes, K-means with your own points and a bigger flock all need the 32K the cartridge has, and a way for a room to reach it |
| Sound | There is none yet |
| Room data in the cartridge's RAM | Done for this cartridge, 2026-11-29: `RamRd` and `RamWr` in `cart_fixed.inc` reach a second RAM bank a byte at a time, `FarRd` reads another slice, and `KmFar` lets one room run from two slices. They belong in the kit. The fixed slice has 101 bytes left |
| Paddles, SaveKey, AtariVox | Accepted in decision 13, not started |
| The data slice | 297 bytes left, after seven help pages: room for one more. The rooms' strings moved to a slice of their own. After that it needs a second data slice and a `HelpStep` that can find it |
| The three real cartridges | The ROM has only run in emulators. `tests/3e/HARDWARE.md` is still to do |

**A suggested order for the rooms:**

1. **Decision tree.** Built, in build 0.5: `rooms/decision-tree.md`.
2. **Dividing line**, planned as One neuron. Built, in build 0.5: `rooms/dividing-line.md`. The Perceptron's second mode is still to do.
3. **Life.** Built: `rooms/life.md`. It did not need the RAM work: it fetches and stores a row at a time.
4. **Mandelbrot with its shortcuts.**
5. **The quick AI Toys with a dial:** Threshold dial, Ball on a slope, Squares, Mean vs median, Datasaurus.
6. **Nearly English, then the Tiny transformer.** The transformer's arithmetic has to be written in whole numbers first, as the network's was.
7. **Matchboxes, Mouse in a maze, Langton's ant, One-line worlds,** and the rest.
8. **ELIZA last.** It needs a way to pick words with the joystick, which Good or bad and Real or fake would share.

## Crypto and hashing belong on a second cartridge

They are not AI, and Michael's Security Toys (`../../security/security-toys/`, securitytoys.borck.education) are a second set of the same kind as AI Toys: one misconception each, the same house rules. So: a sibling, **Hands-on Security Lab**, on the same framework.

That is the moment to lift the framework out of this repository into a shared one: the frame, the picture, text, cursor, help pages, the 6507 model and the test pattern. With four rooms it is cheap. With twenty it would not be.

### Which Security Toys fit a 2600

| Toy | What it breaks | On the 2600 | Fit |
|---|---|---|---|
| **Defence in Depth** | "we bought a firewall, we're fine" | A game. See below | Very good |
| **Crack Time** | "complexity is what matters" | The console really does brute-force a hashed password while you watch. Four letters fall in seconds; each letter more multiplies the wait, and the count of guesses a second is on screen. Then change how the password was stored and the same search slows a thousandfold. The toy's own lesson, felt as waiting | Very good |
| **The Cipher Bureau** | "hashing is encryption" | Encrypt a word with a key and turn it back. Hash it and there is no way back; change one letter and the whole fingerprint changes. A real published hash on a 6507 would be a good line for the box. Whether one runs in a second or a minute is not known: to be measured | Good |
| **Rule Order** | "a ruleset is a set" | Six firewall rules as a list. Reorder them with the stick; packets come down as dots and stop at the first rule that matches. Dead rules go dim | Good |
| **Detection Dial** | base-rate neglect | The same room as the AI lab's Threshold dial, with intrusions for faults | Good. Shared |
| **Query Builder** | injection as magic | The query assembling as you pick input. It is all text, and 24 characters a line is narrow for SQL | Possible |
| **EXIF Drop** | "a photo is a picture" | | No. It needs photographs |
| **Address spoofing** | | | Not looked at |

## Defence in Depth as a 2600 game

The toy (`security-toys/defence-in-depth/SPECIFICATION.md`) is three rings of controls round the assets, each ring with holes. An attacker comes through a hole and must search sideways for the next. That search is delay, and delay is what detection needs. Its three levels each add one decision: **L1 Analyst** (place controls, free), **L2 Security Manager** (a budget), **L3 CISO** (a risk matrix, a quarter's attacks, a board report).

It fits well, and it is the most game-like thing in either set of toys.

**The one big simplification: straight walls, not rings.** Three walls across the screen, one above another, each with gaps. The attacker starts at the top and has to travel sideways along each corridor to find the next gap. That is the swiss-cheese picture seen side on, and it loses nothing: the lesson is that gaps must not line up and that sideways travel is delay. Rings are hard to draw on a 2600 and straight walls are what it draws best.

**It can be in colour.** The lab's 96 by 80 picture is one colour. The 2600's block picture (40 across, the one B3/S23's fast Life uses) can change colour on every line, so each wall gets its own: the toy's teal, blue and violet. The attacker is a red sprite that moves smoothly. A bar shows the detection clock running down. It would look like a 2600 game, because it would be one.

| Level | In the toy | On the 2600 |
|---|---|---|
| **1 Analyst** | 16 controls, free. Plug gaps, launch an attack, watch how long the path is | The stick moves along a wall, fire plugs or unplugs a gap, RESET launches. Three bars for C, I and A. Fits as it is |
| **2 Manager** | A budget of $400k against $990k of controls; a button to seek funding that mostly says no | The same, with the cost on the text line as you choose a control and the money left always on show. Fits as it is |
| **3 CISO** | A 3 by 3 risk matrix with six threats, a quarter of 7 to 9 attempts, and a board report | The matrix as a small grid of blocks with a letter per threat. The quarter as it is. The report as four lines of text. Fits, cut down. Build it last |

Kept exactly: 14 gaps (5, 5, 4), the 16 controls with their costs and C, I, A values, the attacker choosing its shortest path, the detection time drawn at random, a sealed wall being probed with a 9% chance a control fails, so risk is never zero. Dropped or cut: the emoji (names in text), drag and drop (the stick), the scrolling SOC feed (one line of it), and four of the six narrated stories.

**It could stand alone.** As a game with three levels it does not need a lab round it. It could be the Security Lab's first room and also a cartridge of its own, the way Piton is one of The Deep Six.

## For Michael to decide

- A second cartridge for security, sharing the framework. Recommended.
- Whether Defence in Depth is its first room, a cartridge by itself, or both.
- Which comes first: more AI rooms, or the framework lifted out and Defence in Depth begun.
