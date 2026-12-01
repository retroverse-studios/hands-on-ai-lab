# Twenty questions: room specification

**Status, 2026-12-01:** built. The plan's Twenty questions (`03-lab-plan.md`), the Animal game that has run on learning computers since the 1970s. The model is `sims/animals_model.py`. It is on the map's island Learning by trying.

## The one thing it teaches

**A machine can learn by being told, one mistake at a time.** It asks yes-or-no questions down a tree and then guesses. It starts knowing one animal and no questions. When it is wrong you give it your animal and a question that tells the two apart, and the tree grows a branch there. The tree is a decision tree that nobody designed.

## The "wait, what?" moment

> It knows only the cat, so it guesses cat for everything. Teach it a dog, a cow, a shark, one at a time. Sixteen animals later it finds any of them in three to six questions, and every question in its tree was one you chose.

## The screen

![Is it a cat?](../../assets/animals-cat.png) ![It gives up](../../assets/animals-giveup.png)

All text: `THINK OF AN ANIMAL.` at the top; its question or guess (`IS IT A CAT?`); when it gives up, the list to choose from (`   < A DOG >`), then the question list, then your animal's answer; `I KNOW  5 ANIMALS`; and what the stick and fire do.

## Controls

| Control | What it does |
|---|---|
| Up | Yes. In a list, the one before |
| Down | No. In a list, the next |
| Fire | Choose from a list; after a game, the next game |
| Reset | Forget all: only the cat again |
| Select | Back to the map |

## The model, and what the console does

- **Sixteen animals** and **thirteen questions**, each of 24 characters at most.
- **The tree** is nodes of three bytes in the rooms' RAM: a question, or 128 plus an animal, then the nodes for yes and for no. Node 0 is the top.
- **Learning:** the node it guessed becomes your question; its yes and no become two new nodes, your animal and its guess, the way round your answer says. With 81 nodes it has no room to learn more. Your animal the same as its guess counts as a win.
- **Each line** is put together from a recipe: strings, and codes for your animal, its guess, the question it is at, the question chosen and the count.

## How it fits

- **Two slices:** the room, 189 bytes spare; its help page, read through `FarRd`. Zero page: 47 of 86 bytes. On the room template.

## Must reproduce

`tests/test_animals.py`, played by someone who knows the model's facts about each animal: after every push all ten lines and the whole tree in RAM are the model's. All sixteen animals taught, then each guessed (16 of 16), it giving up, the lists round both ways, your animal the same as its guess, RESET. Every frame is 262 lines.

## Not yet

- **Your own words:** new animals and questions typed in. The lists stand in for a keyboard.
- **The tree drawn**, as Decision tree draws its own.
