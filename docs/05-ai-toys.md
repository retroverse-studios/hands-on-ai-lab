# AI Toys on the 2600

**Status, 2026-11-29:** proposed. Michael's AI Toys (`../../ai-toys/`, MIT licence, his own) are seventeen one-page web toys, each built to break one misconception about AI. This page says which of them can become rooms in Hands-on AI Lab, how, and what the lab should take from their house rules.

## Their house rules suit the lab

AI Toys has seven house rules. Four should become the lab's, for every room, not only the ones taken from the toys:

1. **One idea per room.** If it needs a tutorial, it is too big.
2. **Playable in 90 seconds** from cold, by someone who read no instructions.
3. **A named "wait, what?" moment**: the instant the misconception breaks, written in the room's spec. If the build does not produce it, the room is not finished.
4. **A spec per room**, enough to rebuild it from scratch, with the numbers it must reproduce.

Two more already hold here. **Seeded determinism**: the toys use a seeded generator so a class argues about the same numbers, and the lab's network already starts from a seeded LFSR (`04-maths-spec.md`). **Nothing leaves the machine**: a SaveKey keeps things on the desk.

Rule 3 is the big one. Most rooms in `03-lab-plan.md` say what happens, not what the player should be surprised by. Each needs its moment written down before it is built. The rooms from the toys come with theirs.

The toys' other rules (single HTML file, the shared palette, `?present` mode) are about the web and do not carry over.

## Which toys fit

A toy fits when its idea is a picture of dots and lines, a few numbers, and a dial. It fits badly when the idea lives in a page of text.

| Toy | What it breaks | On the 2600 | Fit |
|---|---|---|---|
| **K-Means Stepper** | "the clusters are in the data" | The same 60 points and the same starts, stored in ROM, so the console reaches the toy's own moment: two starts, both converge, they disagree on 10 of 60. Membership shown by spokes from each point to its centre, as the toy already does, which suits a one-colour picture. Step with fire, k and the start as knobs, and place your own points too. Replaces the Clusters room | Very good |
| **Perceptron** | "AI decisions are mysterious" | Three inputs, three weights, a threshold, and APPROVED or REJECTED. Turn the threshold from 100 to 60 and the same applicant is approved. Becomes a second mode of the One neuron room | Very good |
| **Gradient Descent** | "training finds the right answer" | A curve across the 96 by 80 picture and a ball. Knobs: where to drop it and the step size. Dropped at 8.8 it settles in the shallow valley; at 1.0, the deep one. Too big a step throws it off the edge | Very good |
| **Best Fit** | "a line through the middle is the best fit" | Your line has two handles, one each end. Each point draws its error as a literal square outline. Your total area against the machine's, then reveal the machine's line | Very good |
| **Overfit** | "higher training accuracy is better" | The toy already uses nearest neighbours, which suits the 2600: k as the complexity knob from 31 down to 1, the boundary painted as a coarse map, train and test accuracy side by side. At k = 1, 100% on training, islands round every noisy point, and test accuracy falls | Good. The map is the cost: a 24 by 20 map against 66 training points is about 32,000 distances, plus keeping the k nearest, so somewhere around 10 to 30 seconds to repaint with the picture on. The toy prides itself on a real boundary, not artwork, so the room should compute it too, and can show the repaint as a scan. An estimate, not measured |
| **Threshold Dial** | "overall accuracy means it works" | The toy's frozen 1,000 units: two histograms and a threshold line. Turn the dial; the headline accuracy, the confusion counts and the faults shipped follow. At 64, 96.5% accuracy and 29 of 50 faults shipped; a detector that flags nothing scores 95% | Very good. Its name is already a dial |
| **Next Token** | "the model knows things" | Belongs with Shannon's room. Five prompts, each a bar chart of next words from ROM. Fire samples one. "The capital of Australia is" gives Canberra, then Sydney, which was at 24% all along. Temperature is the knob | Good. Temperature needs exp(), which a table in ROM can stand in for |
| **Datasaurus** | "the summary statistics describe the data" | Thirteen shapes of 142 points each, about 3.7K of ROM. Pick a shape: the picture changes, the means, spreads and correlation do not | Good. The stats can be stored, or the means worked out live as proof. The data is Matejka and Fitzmaurice's (Autodesk Research), to be credited |
| **Mean vs Median** | "the average describes the typical person" | Twenty-one salaries as dots on a line, a mean marker and a median marker. Turn the owner's pay up: the mean runs off, the median stays | Good, and small |
| **Drift Compounds** | "95% per step is basically reliable" | A hundred beads down a 12-step track, each step a coin weighted to the reliability knob. At 95%, 54 right and 46 silently wrong | Good. It belongs with chance and belief |
| **Jevons Dial** | "more efficient means less used" | A cost dial and three counters | Possible, but numbers more than picture, and it is economics more than AI |
| **Lead Time** | "survival went up, so the treatment works" | Bars on a timeline and a dial | Possible. Statistics, not AI |
| **K-Anonymity** | "no names means anonymous" | A table of rows that coarsens | Poor. It is a table of text, and 24 characters a line is too narrow |
| **Data or Command?** | "a document is just data" | | Poor. The idea lives in reading a page of text |
| **Pattern Spotter** | "the data speaks for itself" | | Poor. It is a discussion exercise |
| **Technique Picker** | "there is a default AI technique" | | Poor. A set of written briefs |
| **Scenario Sprint** | | | No. A 60-minute team exercise |

So **eight new rooms and two merged in**: K-Means Stepper (in place of Clusters), Perceptron (into One neuron), Gradient Descent, Best Fit, Overfit, Threshold Dial, Next Token, Datasaurus, Mean vs Median, Drift Compounds. Jevons Dial and Lead Time are possible later.

They add a theme to the lab, **Data and doubt**: Threshold Dial, Datasaurus, Mean vs Median and Overfit, the rooms about numbers that mislead. Gradient Descent and Best Fit join Machines that learn. Drift Compounds joins Chance and belief. Next Token joins Words.

That takes the lab to about 33 rooms. At about 2K a room plus shared parts and data, roughly 90K: still inside 128K, and the reason the size was worth settling generously.

## Same data, same moment

The toys freeze their data from fixed seeds and record the numbers a rebuild must reproduce: 6.18 against 6.26 for k-means, 96.5% for the threshold. The 2600 rooms should carry the same data as tables in ROM, not regenerate it (the toys use a 32-bit generator the 6507 would be slow at). Then the class that played the web toy meets the same moment on the console.

The numbers will not always match to the last decimal. The console works in whole numbers, so a distance of 6.18 may come out a little different. The moment has to survive, and that is checked the way the network was: a Python model of each room in the console's arithmetic, run before any 6507 code is written. For k-means, the two partitions and the 10 points that change sides must come out the same.

## Joystick and paddles

The toys are dials and sliders, which is the case for paddles. The rule:

- **The joystick does everything, in every room.** Few people own paddles, and old ones jitter.
- **Paddles are better wherever a room has a quantity that slides**: a threshold, a weight, a step size, a temperature, a reliability, a learning rate, Best Fit's two handles (one paddle each), the Julia set's two numbers.
- **The joystick is better for anything on a grid or a list**: placing cells and walls, playing hexapawn, picking one of nine creatures, the Animal game's answers, ELIZA's words, the menu.

Rooms that are mainly grid or list work stay joystick rooms and accept paddles only for their knobs.

Whether the cartridge can tell which is plugged in is not known. With no paddles the paddle inputs never charge, which may be enough. To be tested.

What paddles cost, from `03-lab-plan.md`: time to read them on the 96 by 80 screen, smoothing for jitter, and testing. B3/S23's 6507 model (`vcs.py`) does not model paddles, so paddle rooms are tested in Stella and on the console until it does.
