# Decision log

The live record of what is settled and what is not. Add to it. Do not rewrite history in it.

"Accepted" means Michael chose it. "Proposed" means the docs assume it and he has not yet said yes. "Open" means nobody has chosen.

## 1. Ideas are recorded here, and nothing is built yet

**Status:** Accepted, 2026-11-29. "Can you open a sibling folder and record the ideas... Then we get back to this game."

B3/S23 is finished first.

## 2. No processor in the cartridge

**Status:** Proposed, 2026-11-29. Michael asked whether these would need the ARM version, "which feels a bit like cheating".

Every idea in `01-ideas.md` is judged for the 6507 alone, with the RAM a cartridge of the early 1980s could carry. None of them needs more. Several are slow, and for those the slowness is part of the show.

**Update, 2026-11-29:** accepted as decision 8.

## 3. Its own cartridge, not more lines on B3/S23's menu

**Status:** Proposed, 2026-11-29.

B3/S23 is about Life. This is a second title on the same hardware and tools.

## 4. A small neural network that learns XOR as a drinks puzzle, 4K first

**Status:** Proposed, 2026-11-29. Michael asked for a very small network "like the one that learns XOR" but more relatable, "drink solutions or something".

`02-neural-net-plan.md` has the plan: iced or hot drinks as the XOR puzzle, on a plain 4K cartridge with no extra RAM, then a drink mixer that learns the player's taste on 8K with a Superchip.

## 5. No ARM, and only cartridge hardware sold in the early 1980s

**Status:** Proposed, 2026-11-29. This narrows decision 2. Plain 4K, F8, F8 with a Superchip, and E7 are all allowed. CDFJ, DPC+ and other cartridges with their own processor are not.

**Update, 2026-11-29:** dropped. Decision 8 allows any cartridge without a processor.

## 6. One cartridge with every idea, a menu, and knobs in every room

**Status:** Proposed, 2026-11-29. Michael: "I want the complete set of all the AI ideas, so a menu system etc. Where possible some way to set parameters or weights, so not just sit and watch."

`03-lab-plan.md` has the plan: 24 rooms, one set of controls for all of them, settings changed while paused, weights set by hand in the learning rooms.

This replaces decision 3's single-idea cartridge for the main release. The 4K Iced-or-hot cartridge stays as an optional small release.

**Update, 2026-11-29:** Michael dropped the 4K cartridge ("let's ignore the 4K limit") and asked for the opening menu and the rooms. This is now accepted as part of decision 8.

## 7. The cartridge: 3E, about 64K of ROM, at most 4K of RAM

**Status:** Proposed, 2026-11-29. Not accepted. If accepted, it replaces the proposal in decision 5.

The full set needs about 50 to 60K, and E7's 16K is the most a cartridge sold in the early 1980s held with enough RAM for the 96 by 80 picture. The other choice is four E7 cartridges, one per theme. `03-lab-plan.md` sets out both. 3E has no processor, so decision 2 still holds.

**Update, 2026-11-29:** replaced by decisions 8 and 9. Michael chose one cartridge, and lifted the 4K RAM limit.

## 8. One cartridge, every room, no ARM, the best experience otherwise

**Status:** Accepted, 2026-11-29. Michael: "Let's ignore the 4K limit, that's a weird thing I have, so long as not using ARM, let's give this the best experience. So an opening menu, the bank switching or whatever is needed to demo, interact with the concept."

The rule is that nothing in the cartridge computes. Any bank switching scheme and any amount of RAM is allowed. This is option B in `03-lab-plan.md`, not the four E7 volumes of option A.

## 9. The format: 3E, with as much RAM as helps

**Status:** Proposed, 2026-11-29. Not accepted.

3E gives up to 32K of RAM and hundreds of K of ROM, and the checker's emulator runs it. The risks are the Harmony cartridge's support for it and moving B3/S23's kernel over. `03-lab-plan.md` has the detail, and 3E+ as the other choice.

**Update, 2026-11-29:** accepted as decision 11.

## 10. The name: Hands-on AI Lab

**Status:** Proposed, 2026-11-29. Michael said "AI Toolbox" was the wrong idea and that "Hands-on AI Lab" or "Thinking Machines Lab" work better.

Not Thinking Machines Lab. It is the name of an AI company founded in 2025, and Thinking Machines was also the 1980s maker of the Connection Machine. A cartridge with either name would look like it came from them.

**Update, 2026-11-29:** accepted. Michael: "Hands On AI Lab, also works as I wrote a Python library package called Hands on AI, so there is some synergy."


## 11. 3E at 128K, built for the UnoCart and PlusCart first

**Status:** Accepted, 2026-11-29, on the emulator results. Michael: "do 3E game over 32 and work out a strategy for the Harmony cart later... Run the 3E checks, if it works we solve all the problems."

The checks in `kit/tests/3e/` pass in both emulators at 128K, including B3/S23's 96 by 80 picture drawn from a 3E RAM bank. Gopher2600 0.57.2 stops at 128K, so that is the limit. Michael will run the same files on his UnoCart, PlusCart and Harmony. A Harmony version is for later.

## 12. Life is in, Red v Blue is out

**Status:** Accepted, 2026-11-29. Michael: "be good to include Game of Life simulation, either low or high res or both, but drop the Red v Blue, but good to allow to seed one version."

`03-lab-plan.md` proposes both sizes, seeding in both, and a rule knob that needs a second engine.

## 13. Paddles, SaveKey, AtariVox, and the QuadTari if it helps

**Status:** Accepted, 2026-11-29. Michael: "Given this is AI and we're not trying to show what could have been done at release in 1983, let's allow paddles, SaveKey and AtariVox (if somehow the 4 joysticks adaptor helps, use that as well)."

The joystick does everything. The extras are used when plugged in. The QuadTari is low on the list: it takes both ports and paddles do most of what it would. There is no speech input; the AtariVox only speaks.

## 14. The network's arithmetic is `sims/nn_model.py`, and the 6507 must match it to the bit

**Status:** Proposed, 2026-11-29.

`04-maths-spec.md` describes it: 8-bit activations, 16-bit weights, one exact multiply rounded down, two 256-byte tables, a learning rate of 1 to 16 as a shift. The quarter-squares multiply (2K of tables, 119 cycles) over shift and add (303 cycles). Measured, it learns XOR every time with a hidden layer and never without, and the 6507 code matches the model exactly.

## 15. 128K is the size, and rooms are independent programs

**Status:** Accepted, 2026-11-29. Michael asked whether going past 128K gains much, and if not to settle on 128K. It does not, so 128K. On rooms: "treat each interactive exercise as independent... only running one simulation or demo at a time." Rooms share routines where they can.

The real-cartridge test now needs only `selftest-128k.bin`, `gridtest.bin` and `broken-64k.bin`. It decides whether the Harmony is served at launch, and does not block the specification.

## 16. Paddles in port 1 and an AtariVox in port 2 is the full setup

**Status:** Accepted, 2026-11-29. Michael: paddles add "the dialling in effect" and leave the other port for the AtariVox.

So every screen, the menu included, has to work with a pair of paddles alone, as well as with a joystick alone.

## 17. Rooms from AI Toys, and its house rules

**Status:** Accepted, 2026-11-29. Michael: "Yes to all." Rooms taken from a toy keep the toy's name, so a class can play the web toy and then the 2600 one. Michael offered his AI Toys for adapting.

`05-ai-toys.md`: eight toys become rooms and two merge into planned ones, a new theme "Data and doubt", and four house rules for every room, the "wait, what?" moment above all. The toys' frozen data goes into ROM so the console reaches the same moments.

## 18. The joystick does everything; paddles where something slides

**Status:** Accepted, 2026-11-29. Michael asked whether paddles cause problems and whether some rooms should be joystick rooms.

Paddles are never required. They are offered for any knob that is a sliding quantity. Grid and list work (placing, drawing, playing, choosing, the menu) is joystick work. `05-ai-toys.md` has the reasoning.

## 19. Build it, on GitHub, playable in the browser

**Status:** Accepted, 2026-11-29. Michael: "Let's get building, love to see this live on GitHub and playable in the browser."

At `retroverse-studios/hands-on-ai-lab`, laid out as B3/S23 is: the landing page at the root, the Stellerator player in `play/`, the ROM in `downloads/`, served by GitHub Pages. Early build 0.1 is the framework and Iced or hot.

## 20. Three more rooms: Mandelbrot's shortcuts, a decision tree, a tiny language model

**Status:** Proposed, 2026-11-29, from Michael's questions. `06-more-rooms.md`.

Mandelbrot gets its shortcuts as settings, with a count of the work saved. Decision tree is a new room that steps through its own building. A tiny transformer, trained on a desktop and run on the console, becomes the last room of the Words theme, after a desktop experiment shows whether a model that small writes anything worth reading.

## 21. The tiny language model writes Atari game titles, beside a Shannon table

**Status:** Accepted, 2026-11-29. Michael: "for the LLM, let's do Atari game titles... Why not have a Shannon room to compare?"

`notebooks/atari_titles_gpt.ipynb` trains it. Measured there: a GPT of 4,688 weights ties with a letter table that looks back two letters (3.52 against 3.51 bits per letter on unseen titles), and loses nothing at 8 bits a weight. So the room shows both, given the same start, and says which did better. `06-more-rooms.md` has the figures.

## 22. More word rooms, and the Atari as a terminal

**Status:** Proposed, 2026-11-29. `06-more-rooms.md`.

Good or bad (sentiment), Real or fake (a classifier against the generator's titles), Tokens, and a Word map. A terminal over the PlusCart's WiFi as a separate small project, because there the console does none of the work.

## 23. The site is at hands-on-ai.retroverse.studio

**Status:** Accepted, 2026-11-29. Michael added the name; GitHub Pages serves the repository there.

## 24. A box-art landing page, with the real screens straight under it

**Status:** Accepted, 2026-11-29. Michael: "Let's use the alternative, it is much better. Go with version C, feels more active." On whether unrealistic art fits: "they'll already be puzzled by the AI concepts so I think this works." It is now `index.html`, with painting C. The plain page it replaced is in the repository's history. Michael asked whether to go over the top, as Atari's advertising did, or keep the plain 8-bit page, and pointed at deep-six.retroverse.studio.

**Update, 2026-11-29:** built as `boxart.html`, beside the plain page and not in place of it, for Michael to compare. Three candidate paintings, switched by the A, B, C buttons on the page. `art/README.md` says how they were made.

Proposed: go over the top, in the Deep Six's style. A painted hero in the manner of a 1981 box, a large plain title, the rooms as cartridge-box cards. And keep the joke honest, as the boxes never did: the real screens directly under the painting, at their real size. The gap between the two is the point, and for a lab about AI it is a good one: the painting is what people imagine AI is, and the green dots are what it is made of.

## 25. A sibling cartridge for security, with Defence in Depth as a game

**Status:** Proposed, 2026-11-29. Michael asked about crypto and hashing, pointed at his Security Toys, and asked for a defence-in-depth game in three levels.

`07-security-lab.md`: a second cartridge on the same framework, the framework lifted into a shared repository to serve both, and Defence in Depth as a colour game with straight walls in place of rings.

## 26. The framework is a kit of its own, and security is a second cartridge

**Status:** Accepted, 2026-11-29. Michael: "I meant Hands-on Security Lab as its own cartridge and Defence in Depth as the first room... can we lift the framework out, I start Defence in Depth in a different session, and we continue adding rooms here."

This settles decision 25. Three folders side by side:

- `atari-lab-kit`: the framework, with its manual `KIT.md`, an example cartridge and its own tests. Lifted from this repository at build 0.4: the ROM rebuilt on the split source was byte for byte the same in 63 of 64 slices, the menu's tables having been reordered.
- `ai-on-the-2600` (this one): keeps a copy of the kit in `kit/`, made by the kit's `tools/vendor.py`. `make test` checks the copy has not been edited in place.
- `hands-on-security-lab`: the second cartridge, started as a scaffold with a handover brief. Defence in Depth is its first room.

A change to the kit is made in the kit's repository, tested there, and copied into each cartridge when that cartridge is ready for it.

## 27. A room's strings may live in the data slice

**Status:** Accepted, 2026-11-29. Forced by the Decision tree, whose first build was 306 bytes over its 2K slice.

`src/strings.inc` holds strings in the shared data slice, numbered, and `DataStr` in the fixed slice draws string number X. It costs 30 bytes of the fixed slice once, and about 40 cycles a string. The tree's 27 strings and their tables left its slice, 280 bytes. A room that fits keeps its strings at home, as the first four do.

The same build packed a point's kind into bit 0 of its column, the columns being even, and made a region's end the column past its last, so one compare tests each edge.

This belongs in the kit, where the security cartridge could use it too. It is in this cartridge's `cart_fixed.inc` for now, and moves when the kit is next changed.

## 28. The tree asks only when a question gains 3, and STUCK decides the rest

**Status:** Accepted, 2026-11-29. From tuning `sims/tree_model.py` until each of the four sets showed its lesson.

A textbook tree takes the best split whatever it gains. On 32 points that hides the XOR lesson: some sliver always puts one more point right by luck, so the tree never looks stuck. Here a question is asked only if it puts 3 more points right. When none does, the STUCK knob chooses: stop, or cut the points in half and look again. `rooms/decision-tree.md` has the rule in full.

The cost: on the slanted set, cutting in halves gives a comb of 17 lines where the plan promised a staircase.

## 29. The neuron's room is called Dividing line

**Status:** Accepted, 2026-11-29. Michael, the day it was built as One neuron: "'One neuron' I think will confuse people. It looks more like linear regression, which is confusing, but 'neuron' feels like a neural network or something."

The room is named for what is on screen: a line between two kinds of point. The name was chosen here, and is his to change. `rooms/dividing-line.md` has the reasoning. A rule for later rooms follows from it: name a room for what the player sees and does, and put the technical word in the help page or the document.

## 30. Life is 96 by 64, worked out a row at a time from the room's own slice

**Status:** Accepted, 2026-11-29. Michael: "Add the simple high res version of game of life (well, same resolution as the current games appear), have some starting seed and allow seeding using joystick."

Three choices follow from the kit as it is:

- **96 by 64, with the lab's two text lines under it.** B3/S23's 96 by 80 fills the picture and has a status line of its own above; the kit's picture is the whole screen.
- **The engine is in the room's slice, and the picture comes to it a row at a time.** B3/S23's engine sits in ROM that stays in reach of the grid. Here that is the fixed slice, which had 313 bytes free. `GetRow` and `PutRow` took 142 of them and serve any room that wants the picture's bits. The engine keeps no sums between rows, because a room has 86 bytes.
- **Its controls are its own.** The stick has to move a cursor, so there is no knob line. Fire pauses; paused, a tap flips a cell and fire held still runs, as on B3/S23. RESET steps through the seeds, since SELECT is the menu's.

`rooms/life.md` has the rest. The rule knob the landing page promised is not in this build.

## 31. K-means gets sets, placing and marks, and rooms get the cartridge's RAM

**Status:** Accepted, 2026-11-29. Michael asked to see the centres move, to place the centres and the data points with the stick, for a few data sets with obvious groups, and for a colour for each group. Then: "Okay to increase memory if needed, add a Superchip or something, anything except ARM", and "different dot, plus, box works, save drawing a line from the centre to each point, so we see the centre and the clusters."

- **No chip was added.** The 3E cartridge already carries up to 32K of RAM, and the picture used 1K. What was missing was a way for a room to reach the rest. `RamRd`, `RamWr` and `FarRd`, 52 bytes of the fixed slice, read and write a byte of a second RAM bank and read a byte of another slice.
- **A room may be two slices.** K-means outgrew 2K. Its text and its placing went to a second slice, called through `KmFar`, 17 bytes of the fixed slice.
- **A mark for each group, and no spokes.** One colour is all the picture has, so a group has a shape. The spokes went at Michael's word.
- **The toy's data is one set of five**, with the toy's starts for all of them, and OWN for points and centres the player places.

The cost is the fixed slice: 101 bytes left of 2K. The next thing that wants a routine there will have to move something out of it first, or the kit will have to make room.

`rooms/k-means-stepper.md` has the room.

## 32. Datasaurus is a room, on the toy's own figures

**Status:** Accepted, 2026-11-29. Michael asked whether the Datasaurus Dozen was worth a room of its own, and said yes to the order: the RAM, then K-means, then this.

- **The figures are the toy's, two bytes a coordinate.** One byte would have fitted in two slices where this takes five, and the spreads then differ between sets in the last digit. The room's point is that the numbers are the same without anyone arranging it, so the data is not rounded and not nudged.
- **The console works the numbers out, and blanks them first.** Five sums as the points are drawn, then twenty steps of 48-bit arithmetic. The numbers go blank when a set is chosen, so that their coming back is seen.
- **One decimal place**, as the toy shows, for the reason the toy gives: at two the sets differ.

The fixed slice is now at 94 bytes free, and each new room takes 7 of them for its place in the kit's tables. `rooms/datasaurus.md` has the room.

## 33. Best fit, as the toy has it: the player sets the line and the squares are drawn

**Status:** Accepted, 2026-11-29. Michael: "OK, best fit, how is that different from Dividing line."

I had proposed a room about one outlier dragging the line. The toy's lesson is a different one, that best fit means least squares, and the house rule is that a room from AI Toys keeps the toy's lesson. So the room is the toy's: its eighteen points, a line set by its two ends, a literal square on each miss, and the machine's line to reveal. The outlier is left for when the room can take the player's own points.

- **BEST is the area of the machine's line as drawn**, its ends rounded to whole points of score, added up the way the player's is. The exact optimum's area is 107.6 and rounds to the same 108. This way the player can reach BEST and cannot pass it.
- **While the line moves, no squares.** Redrawing them takes most of a second. The line and the number follow the stick, and the squares come back when it is let go.
- **How it differs from Dividing line** is set out in `rooms/best-fit.md`, since the question will be asked again.

To make room for its help page, the network's two tables moved from the help-page slice to the K-means data slice, which the kit does not care about.

## 34. The Flock gets posts, and stops drifting into a corner

**Status:** Accepted, 2026-11-29. Michael: "I love the eagle, but is it possible to say somehow also add a pylon or some other obstacle. It's interesting to see the split and move... Should we make the eagle look like an eagle or leave everything as dots?" To the offer of posts: "yes".

- **Posts on a knob**, 0, 1 or 2, at fixed places. A post pushes a bird as the hawk does, from half as far and two thirds as hard, so the flock parts round it and does not flee.
- **Everything stays dots.** The picture uses both sprites; the hawk is the one object left, a single white dot.
- **A fault found on the way.** Placing the posts meant asking where the birds spend their time, and the answer was the top left corner, 94% of it. The room's shifts rounded down, a small pull up and left on every bird every turn. They now round towards nought, and the flock roams. The figures in `rooms/flock.md` are the new ones; the lessons are unchanged and a little sharper, since the birds also fly together more.

The fault had passed every check, because the cartridge matched the model and the model had the same shift. The model's own checks now ask where the flock spends its time.

## 35. Mean vs median: two axes, and the stick is the owner's pay

**Status:** Accepted, 2026-11-29. Built at Michael's word, "let's add the next room", after he had listed it with Mandelbrot and Nearly English as the three to come.

- **Two axes, on fire.** The toy draws 0 to 2 million across a thousand pixels. Across 96 dots the staff are seven columns and the mean's whole journey is four. So the room opens on 0 to 200, where the mean's line visibly walks past the last of the staff, and fire gives the toy's view, where the staff are a heap and the owner sails off to the right. Each shows half the argument.
- **How many are above the mean** has the room's second line, in place of the toy's two "moved" counters. "1 OF 21" says in four characters what the moment is.
- **The stick is the pay.** Left and right move it, with no knob line, and it speeds up when held: 5, then 25, then 100 a step.

`rooms/mean-vs-median.md` has the room.

## 36. Nearly English counts Atari game titles, on a desktop, and looks back up to three letters

**Status:** Accepted, 2026-11-29. Michael: "Add Nearly English, then Mandelbrot."

- **The text is the 671 titles**, the tiny transformer's training text (decision 21), so the two rooms can be set side by side when the transformer is built.
- **The counting is done on a desktop** and the tables are in the cartridge. Counting 7,811 characters into 2,337 contexts on the console would need memory it has not got. The console rolls the dice. The room's document and its help page say so.
- **Up to three letters back**, where the plan said one or two. Three is where real titles start coming out, 12 in 300, and that is the point the room should reach: more memory looks like more skill until it turns out to be copying.
- **The status line shows each choice**, `AFTER ROG COMES G`, so the mechanism is on the screen and not only its output.

The help-page slice has 101 bytes left and a page is 175, so the next room needs a second one. The kit's `HelpStep` reads from one slice; that is a change to the kit.

## 37. Mandelbrot with two shortcuts, a multiply a unit, and a rough picture first

**Status:** Accepted, 2026-11-29. Michael: "Add Nearly English, then Mandelbrot."

- **Two shortcuts of the six**, KNOWN and MIRROR. They are the two that are exact, so the room can say "the same picture, dot for dot" and the test can hold it to that. Boxes, the largest saving, can be wrong, and is left for a second pass with the others.
- **DETAIL starts at LOW**, blocks of four dots. The plain picture at every dot takes four minutes, which is too long to sit through for the "before" of a comparison. At LOW, plain is 59 seconds and the shortcuts 18. HIGH is there for the picture worth keeping.
- **A multiply is a unit of work.** The first plan was a try a unit. Three multiplies do not fit twice into the shorter of a frame's two spells, and a third of each frame's time was going spare.
- **2xy is multiplied out**, not got from (x + y)². The saving is the same number of multiplies either way, and the square rounds differently in the two halves of the picture, which would have made MIRROR a little wrong.
- **Four fixed views**, not a box to zoom with. The stick is the knobs'.
- **The room draws its own help page**, from the strings slice. The kit's help slice is full, and this needs no change to the kit.

`rooms/mandelbrot.md` has the room.

## 38. Tiny GPT: bytes in, bytes out, and seven slices

**Status:** Accepted, 2026-11-29. Michael: "this could be fun", and "it needs to be a tiny tiny tiny GPT".

- **The notebook's model, unchanged.** Half its width trains to 3.65 bits a letter, worse than Nearly English's table. The room's point is that the two tie, so the model stayed at 4,688 weights.
- **Every multiply is a byte by a byte.** Cutting each layer's inputs to signed bytes in 16ths costs nothing (3.51 bits against 3.50 with 16-bit inputs) and lets each slice multiply from 512 bytes of squares of its own, two and a half times quicker than the kit's 16-by-8 multiply.
- **Held to ±127, not ±128,** so that two sizes add up to 254 at most and fit one table.
- **Seven slices,** each with the weights it multiplies by and the code that does it. Code and data cannot share the window with the cartridge RAM, so attention reads its keys through the fixed slice's RamRd, a byte at a time.
- **The dice are Nearly English's**, two bytes a letter, so that the two rooms could be set side by side.
- **HEAD starts at 3.** Head 1 mostly looks at one place; head 3 spreads its looking, which is what the bars are for.
- **The kit's multiply pointers.** The first version borrowed their high bytes as scratch and broke the multiply for every room after it. The room now borrows only their low bytes, which MulQS sets afresh each call. Worth a line in the kit's contract.

`rooms/tiny-gpt.md` has the room.

## 39. Mandelbrot zooms on a dot: tap fire to zoom, hold it to pause

**Status:** Accepted in its shape, 2026-11-30; the controls are proposed. Michael: "For the manadlebrot room, can we zoom in on section?", then "Fir cleare the screen and draw abot, no box".

So: a dot on the stick, the kit's cursor, and fire clears the screen and draws twice as close, centred on it. No box. Fire was the room's pause, as in every room, so a tap now zooms and fire held two thirds of a second pauses, as Life uses a tap and a hold. Seven zooms from WHOLE, to a step of one 4096th, the smallest the room's numbers have. RESET goes back out; so does up or down on VIEW. Other knobs redraw the zoomed view. `rooms/mandelbrot.md`, "Zooming".

## 40. Every town: 2-opt, untangling or cooling, in two slices

**Status:** Proposed, 2026-11-30. Michael asked for the travelling salesman on 2026-11-29 ("were we going to add traveling salesmans or something"), and on 2026-11-30 to "start work on the reaming AI rooms". The choices made in building it, for him to say yes or no to:

- The change is 2-opt: two roads out, two back the other way round. One kind of change, and it is exactly "uncross two roads".
- Two methods, UNTANGLE and COOLING. Nearest town first, in the plan, is not built.
- The moment is the count of routes against the tries: 20 million and 203. Cooling is the second lesson, and an honest one: it wins more often than it loses, by about 2%, and the test's own towns are one where it loses.
- Towns are moved, not placed, by the same tap-and-hold as the Mandelbrot room.
- Mending the picture only where an undrawn road's box reaches, which keeps it exact and makes cooling three times quicker.
- Two slices, as Tiny GPT has seven: the room's code and its tables did not fit in one.

Its name: planned and first built as Shortest route, renamed Every town on 2026-11-30, accepted. Michael, asked which lab has the shortest path: "Perhaps Every town is more approachable". The algorithms cartridge plans a Shortest way home, Dijkstra's shortest path between two places, which is a different problem.

`rooms/every-town.md`.

## 41. Matchboxes: Gardner's hexapawn machine, beads as lines, a wall of boxes

**Status:** Proposed, 2026-11-30, built at Michael's "lets continue with the other planned rooms". The choices made in building it:

- Hexapawn first, of the plan's two games; noughts and crosses (MENACE) later, perhaps.
- Gardner's rule only: the bead that lost is thrown away, and an empty box resigns. No rewards for winning.
- A position and its mirror image share a box, as Gardner's did: 19 boxes, 47 beads.
- The beads in the box shown as lines across the board's gaps when it is the console's move; the 19 boxes as a wall on the right, beads as holes when thrown away.
- WHITE can be you, the console at random, or the console at its best; SPEED FAST plays a game a frame or two, so the learning can be watched in a minute.
- RESET forgets what it learned and keeps the knobs.
- `Far` in the fixed slice, shared with Every town in place of its own caller, returns by the kit's table of rooms and so keeps the stack inside 12 bytes.

`rooms/matchboxes.md`.

## 42. Mouse in a maze: a glow for what it has learned, RATE 1, a cost for each step

**Status:** Proposed, 2026-11-30, built at Michael's "commit and push, then continue". The choices made in building it:

- Each square shaded by the best of its four numbers, so the learning is seen spreading back from the cheese; the mouse is the kit's white cursor.
- A tap moves the cheese to the next of three places, to show it relearning; drawing walls and traps are left for later.
- RATE starts at 1, and every step costs 4: both chosen on the model's numbers, which `rooms/mouse-in-a-maze.md` gives. Without the cost, after the cheese moved the mouse could circle the old place for 20,000 steps.
- Ties between moves broken by the dice, so a mouse that knows nothing wanders.
- The kit's fixed slice is nearly full: each room's row in the room table costs 7 bytes. K-means' caller there was folded into the shared `Far` to make room; 23 bytes are left, about three rooms' worth. More rooms will need a kit change, or more of the fixed slice moved out.

`rooms/mouse-in-a-maze.md`.

## 43. Memory that repairs: 16 pictures drawn in, overlaps in place of weights

**Status:** Proposed, 2026-11-30, built at Michael's "Please comnit, push and continue". The choices made in building it:

- 16 pictures drawn in, STORED choosing how many are taught: enough to pass the network's limit of about nine. Drawing your own, as the plan has, is left for later.
- The weights are never stored: the overlaps are, 16 bytes, which turns 64 multiplies a cell into one add a picture.
- A tap turns a cell over and the network mends it while you watch; RESET shows the next picture damaged.
- Its text in a slice of its own, called through `Far`, as Matchboxes' rules are.

`rooms/memory-that-repairs.md`.

## 44. The folder is hands-on-ai-lab, like its repository

**Status:** Accepted, 2026-11-30. Michael: "Can we change the repo to hands-on-ai-lab and change the local folder as well". The GitHub repository was already `retroverse-studios/hands-on-ai-lab`; the folder, `ai-on-the-2600` until now, takes the same name, so the series reads alike: Hands-on AI Lab, Hands-on Security Lab and Hands-on Algorithms Lab, in `hands-on-ai-lab`, `hands-on-security-lab` and `hands-on-algorithms-lab`, with web addresses `hands-on-ai`, `hands-on-security` and so on at retroverse.studio. Older entries here that name `ai-on-the-2600` are left as they were written.

## 45. The table of rooms leaves the fixed slice, so every planned room fits

**Status:** Accepted, 2026-11-30. Michael, asked whether to change the shared kit to make room for more rooms: "Yes and keep adding rooms". And on how many: "I like to have as many rooms as possible, themes or otherwise".

The kit (37875e4) lets a cartridge keep its table of rooms in a slice of its own choosing; this one keeps it in the menu's slice, and a room now costs nothing in the fixed slice. The kit is tested both ways and a cartridge that does not opt in is unchanged. `Far` reads the room's slice from the table with the menu's slice in the window. Next limit: the 128K of ROM, 11 slices left; at 256K the second emulator's check is lost and the flash cartridges are untried, so a test build goes to Michael first.

## 46. Langton's ant: two colours, the picture as its grid

**Status:** Proposed, 2026-11-30. Built in the "as many rooms as possible" run. One rule, RL, since the picture has one colour; up to four ants; a tap turns a dot over. `rooms/langtons-ant.md`.

## 47. One-line worlds: the rule drawn as its eight patterns

**Status:** Proposed, 2026-11-30, in the "as many rooms as possible" run. The rule drawn at the top as eight little patterns, flipped with the cursor, as the plan has; eight presets on the RULE knob; the world going on from the top when full rather than scrolling. `rooms/one-line-worlds.md`.

## 48. Threshold dial: the toy's data, the console's counts

**Status:** Proposed, 2026-11-30, in the "as many rooms as possible" run. The toy's data, its good units from its own dice and its frozen faults, kept as tables; the console counts every threshold and finds the presets itself. No cost knobs yet. `rooms/threshold-dial.md`.

## 49. Twelve steps: the toy's runs, the console's reviews

**Status:** Proposed, 2026-11-30, in the "as many rooms as possible" run. Drift Compounds is named for what the player sees, twelve steps. The toy's runs kept as a table, 12 bits a run; the console walks each run and applies the reviews itself, with the toy's rule that a review sees its step and the two before. Called reviews on screen, where the toy says checkpoints, with its cost of 100 each. Four at most, as in the toy. `rooms/twelve-steps.md`.

## 50. Next word: the toy's tables and dice, HEAT in four steps

**Status:** Proposed, 2026-11-30, in the "as many rooms as possible" run. Next Token's five prompts, tables and seeded dice, so Canberra then Sydney comes up as in the toy. Temperature called HEAT, in four steps the console can work out exactly (0, 0.5, 1, 2) where the toy has a slider. The chart shows three words and the rest together, to leave four lines for the sentence. Chart labels are cut from the words' texts, so FIGURES. stands for the toy's "according to preliminary figures." `rooms/next-word.md`.

## 51. Ball on a slope: the toy's curve, worked out by the console

**Status:** Proposed, 2026-11-30, in the "as many rooms as possible" run. Gradient Descent's nine points and Catmull-Rom pieces, with the error and the slope worked out on the console as cubics in 16-bit fixed point, so the toy's five runs come out with its step counts. The learning rate is called step size on screen, in eight steps where the toy has a slider. The trail is footprints on a line under the curve, because a trail on the curve is lost in its dots. The room's text lives in Memory that repairs' text slice, read through `FarRd`, to keep the room to one slice. `rooms/ball-on-a-slope.md`.

## 52. The cartridge opens on a map of five islands

**Status:** Accepted, 2026-12-01. Michael: "A fixed list means the ones at the top, and perhaps the bottom if they scroll backwards, get discovered most. So it is hard to discover things in the middle or back of the menu." He asked whether to "break the AI stuff into themes to explore, like a map: move a dot on the map to a region, click fire and get a menu of AI stuff in the region, so it feels like we are an explorer, not just scrolling a list." On the five islands: "the five islands sound right". On the opening screen: "Yes, let the map replace the opening screen", with "a simple settings option for flicker or line".

- **The map replaces the menu as room 0.** The player sails a boat. Each island holds the rooms of one theme, and fire on an island lands there and lists its rooms on one screen, with no scrolling.
- **The five islands:** Simple rules, big surprises (Life, Langton's ant, One-line worlds, Flock, Chaos game); How a machine learns (Dividing line, Iced or hot, Ball on a slope, Decision tree, Memory that repairs); Learning by trying (Matchboxes, Mouse in a maze, Every town, Mandelbrot); Words (Nearly English, Next word, Tiny GPT, Twelve steps); Numbers that fool you (Datasaurus, Mean vs median, Best fit, K-means stepper, Threshold dial). New rooms join an island.
- **Rooms you have been into are marked**, on the island's list and as a filled hut on the map, with a count for each island. The marks last until the console is switched off or RESET is pressed on the map.
- **A whirlpool** takes you to a room you have not been into yet, chosen at random. A random room you have not seen, not any random room, so that it always shows something new.
- **The harbour** lists every room, A to Z, for a teacher who wants a class in one room. The boat starts there.
- **A lighthouse** holds the one setting: scanlines or flicker (decision 54).
- **Not chosen:** a random order or an alphabetical menu as the only way in. A random order costs a teacher's "go to room 12" and the player's memory of where things are, and the whirlpool gives the surprise without that. Alphabetical does not help anyone find what they did not know to look for, so it is only the harbour's list.

The same map, with each lab's own islands, is to open Hands-on Security Lab and Hands-on Algorithms Lab. It is built here first and then lifted into the kit, as the kit itself was; the kit's manual has the rule meanwhile ("Designing a lab"). `rooms/the-map.md`.

## 53. Past 128K is allowed

**Status:** Accepted, 2026-12-01. Michael: "okay to go to 256K as well, no real hard limit other than not to use ARM."

When the 128K is full the cartridge goes to 256K, still 3E. Before that build is published a test build goes to Michael for his flash cartridges. Past 128K, Gopher2600 no longer runs the cartridge, so the format check has one emulator, not two.

**Update, 2026-12-01:** the 128K is full with Rigged exam. A 256K test build, the same cartridge with Rigged exam's data slice moved to slice 100, past the 128K line, runs in the 6507 model and the atari-2600 checker. It waits for Michael's UnoCart, PlusCart and Harmony before the cartridge moves to 256K.

**Update, 2026-12-01:** Michael: "it's a pretty unique concept, so I guess it's okay to go to 256K." The cartridge is now 256K, 128 slices, with 64 free. Gopher2600 runs only to 128K, so `make test`'s check of the 3E format in two emulators uses the kit's own test ROMs; this cartridge is played by the checker's emulator and the 6507 model. The forum reports that the Harmony has trouble with 3E past 32K (`03-lab-plan.md`) still want his hardware.

## 54. Scanlines or flicker, chosen at the lighthouse

**Status:** Accepted, 2026-12-01. Michael asked for "a simple settings option for flicker or line".

The kit can draw the picture both ways and switch while it runs (`KIT_DISPLAY_SWITCH`, added for Phosphor Deep). The map's lighthouse switches it, and the choice holds in every room until the console is switched off. Scanlines at power on: every dot is lit on every frame, so nothing flickers.

The switch costs the fixed slice about 160 bytes, and it had 30. The room came from three changes to the kit and two here: the kit may leave out `MulSA`, which this cartridge never calls (`KIT_NO_MULSA`, 43 bytes); `FlipDot` moved into the kit and shares `Unplot`'s code (53 bytes, and `Unplot` about 17 cycles slower, so Mean vs median's drawing step now waits for 43 ticks, not 39); the scanline loop's page gap holds the picture's tables (32); `DataStr` reaches the strings' slice through a shared entry of `Far`, `GpFar` shares `Far`'s ending, and the network's two table reads may change Y (about 20); and Iced or hot's `doh`, only ever the sign of `dol`, is worked out instead of kept, which gave the switch its byte of zero page. None of it makes the stack deeper. 4 bytes of the fixed slice are left, so whatever comes next for the fixed slice must first find its own room.

## 55. Rigged exam: the toy's points, the console's neighbours

**Status:** Proposed, 2026-12-01, in the "as many rooms as possible" run. Overfit's points, remade from its seeded generator, scaled by 219 so that whole-number distances give the toy's table of train and test accuracy exactly. The console finds every point's k nearest itself, by counting distances into buckets a hex digit at a time, and keeps each k's scores and map in the rooms' RAM. Pluses and boxes for the toy's circles and squares, a dot in each cell called a box, and the points it gets wrong blink, where the toy rings them in red. Train or test points one at a time, by fire; the toy also shows both. It sits on Numbers that fool you, beside Threshold dial. It fills the 128K: its text went into Memory that repairs' text slice, and the next room needs the 256K build (decision 53). `rooms/rigged-exam.md`.

## 56. Biased coin: two believers, one coin

**Status:** Proposed, 2026-12-01, in the "as many rooms as possible" run. Not from AI Toys. Bayes' rule shown as two Beta curves watching the same tosses: OPEN with a flat start, SURE as sure the coin is fair as if it had seen N tosses, N from 2 to 100. Each curve is drawn to the same height, so its width is its sureness; the guesses are the means. The coin's real bias is shown under the axis, not hidden: the gap between belief and truth is the point, and hiding it is left for a two-player mode. The dice start the same each time (the register at 163), so the moment, 7 heads in 10, can be shown in class. On the island How a machine learns. `rooms/biased-coin.md`.

## 57. One cartridge, and the history of AI as its arc

**Status:** Accepted, 2026-12-01. Michael asked whether the manual should say each island was going to be its own cartridge, or whether the lab should be several cartridges with a story arc, as Deep Six and Stella's Evolution are; then: "Let's do the arc that does fit without splitting."

- **One cartridge.** It is a classroom tool: one file, one map, one A to Z list. The rooms are not a story, so an arc laid over several cartridges would be decoration.
- **The manual says what happened.** It began as one 4K room and grew to 256K. No cartridge sold in the 2600's lifetime came near that, the largest being 32K, so a publisher of 1983 would have needed five or six. It fits on one because homebrew makers took the 2600 further after its makers stopped: AI is a modern idea, so it runs on the modern 2600. The islands came about as a way to organise the rooms, for exploring them and for demos (decision 52).
- **The arc is the history of AI**, from Bayes in 1763 to the chat models of the 2020s, a room for each step, in a table in the manual. Fourteen of the twenty-five ideas were younger than the console (fifteen of twenty-six with Good or bad). The series of labs, AI, Security and Algorithms, is the multi-cartridge story, and it is real.

`MANUAL.md`.

## 58. Good or bad: the perceptron with words for inputs

**Status:** Proposed, 2026-12-01, in the "as many rooms as possible" run. Twelve words of five letters at most, with starting weights from +3 to -3 and NOT, VERY, GAME and MUSIC at 0; phrases of up to four words; a meter for the sum. Teaching by the perceptron's rule, only on a mistake, a step a word, held within -9 and 9. The moment is two-fold: NOT GOOD is good because the model adds, and no weights get the four phrases GOOD, BAD, NOT GOOD and NOT BAD right, the drinks problem of Iced or hot in words. On the island Words. `rooms/good-or-bad.md`.

## 59. Word pieces: tokens made by counting, on six titles

**Status:** Proposed, 2026-12-01, in the "as many rooms as possible" run. The plan's Tokens, named for what the player sees. Six real titles, chosen so that the seventh step makes SPACE one piece and a later one makes IDER, which SPIDER and RAIDERS share: small enough for the console to count every pair, a first piece at a time, about half a second a step. No pair crosses a space or a title's end. Each piece is underlined, so pieces glued show as one line. On the island Words. `rooms/word-pieces.md`.

## 60. Breeding: Dawkins' biomorphs, picked by the player

**Status:** Proposed, 2026-12-01, in the "as many rooms as possible" run. Not from AI Toys. Nine genes as in *The Blind Watchmaker*: eight steps, each -3 to 3, and a depth of 1 to 6. Nine creatures in a 3 by 3 grid, the parent in the middle; each child has one gene changed by one, and one that would not fit its 32 by 21 cell is rolled again, so no creature is ever cut off. The plan's knob for the size of a change is left out: the stick and fire are all a player needs in the first ninety seconds. The genes of the creature the stick points at are shown, so it is plain the creature is nine numbers. On the island Learning by trying. `rooms/breeding.md`.

## 61. The last eight rooms, a sixth island, and then the cartridge is done

**Status:** Decided, 2026-12-01. Michael, on how much was left: "feel like really starting to drag on". Then: "Lets knock out the 8 room and then call it a day. Can you do all eight, chose the island or creat a new one if needed". So the plan's last eight rooms are built and the lab stops at 36: Darts for pi, Peg board, Random walkers, Wires and brains, The drink mixer, ELIZA, Twenty questions and Real or fake.

36 rooms do not fit five islands of seven at most, so there is a sixth, **Chance makes shapes** (label CHANCE): Darts for pi, Peg board, Random walkers, and the Chaos game, moved from Simple rules because its fractal comes out of random jumps. Wires and brains takes its place on Simple rules. The drink mixer goes to How a machine learns, ELIZA to Words, Twenty questions and Real or fake to Learning by trying. The map is redrawn as two rows of three islands with the whirlpool, lighthouse and harbour along the bottom (`rooms/the-map.md`).

ELIZA builds its sentences from two word lists, so the question of a keyboard is settled: none. Each room leaves a knob or two of the plan for later, listed under "Not yet" in its spec.

## 62. A template for the last eight rooms

**Status:** Decided, 2026-12-01. Every room had its own copy of the same help page, scheduler and text lines. The last eight share one, `src/rooms/room_base.tpl`, which `tools/make_more.py` copies for each with its own prefixes, and `sims/room_base.py` and `tests/room_test.py` do the same for their models and tests. A room's help page may sit in a second slice, copied a half line at a time through `FarRd`. The rooms built before stay as they are.

The kit's copy of a map model, `kit/tools/map_model.py`, came in with the kit and hid this lab's, so the lab's is now `sims/lab_map.py`.

## 63. A colour for every row

**Status:** Decided, 2026-12-28. Michael asked for colour in the Hands-on labs, "perhaps the example in a colour and the text lines at the bottom a different colour", with Many Worlds as the example. He was shown Hands-on AI Lab in colour and agreed to the scheme.

- **Two colours mean the same in every lab:** white says what happened, yellow says what the stick and fire do. A line that says both, or changes from one to the other, takes the one it mostly is.
- **The picture has its room's colour.** An island's rooms share one: Rules green, Learns blue, Words orange, Trying red, Numbers teal, Chance violet. Where rows mean something, they get more: Iced or hot runs from red to blue because up is how hot the drink is, Next word fades as the words get less likely.
- **One colour a row, all the way across.** The 2600 has time to change it only between rows. So things side by side share a colour.
- The kit does it (`KIT_ROW_COLOUR`, kit 6bf91f8); `tools/make_rows.py` lists every screen's colours. The picture is still 96 by 80, and the white cursor stays.

Two drawing steps asked for less time than they took, and the kit's few extra cycles showed it: Threshold dial's dotted line (21.2 ticks, asked for 20) and Best fit's rubbing out (23.7, asked for 23). Each now asks for enough.

ELIZA's lines scroll, but every exchange is three lines, yours and its two, so yours are always the third and the sixth of the eight. They are blue and its answers orange. While the log is still filling this holds as well, because new lines come in at the bottom.

Peg board and Threshold dial stood on the row above the text and touched it. They now stand one row higher, with a dark row between. The boards that fill the whole picture still meet the text, where the colours keep them apart.

## Not yet decided

- Whether the Harmony runs `selftest-128k.bin` and `gridtest.bin`. If not, how to serve it later.
- Whether the word rooms go on a second cartridge, Hands-on AI Lab: Words.
- Whether to credit VectorFall as the inspiration in what is published, and how.
