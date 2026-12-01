# The drink mixer: room specification

**Status, 2026-12-01:** built. The plan's drink mixer (`02-neural-net-plan.md`, `03-lab-plan.md`), as one neuron. The model is `sims/drinks_model.py`. It is on the map's island How a machine learns.

## The one thing it teaches

**A machine can learn your taste from your answers, and only what its shape lets it.** Each drink is four ingredients: ice, sugar, fizz, lemon. One neuron, four weights and a bias, says whether you will like it. When it is wrong, the weights of what the drink has take a step toward your answer: the perceptron's rule. Sixteen glasses show what it would say of every drink.

## The "wait, what?" moment

> Like drinks with ice and without sugar. After about twenty answers the filled glasses are exactly the ones you would choose, drinks it has never offered you included. Now like ice or lemon, but not both: it never gets there, because one neuron draws one straight line, as in Iced or hot.

## The screen

![The start](../../assets/drinks-start.png) ![Learning](../../assets/drinks-learning.png)

- **Sixteen glasses**, each labelled with its ingredients: `IS.L` is ice, sugar and lemon. Filled where the neuron says yes.
- **The cursor** on the glass offered.
- **The offer:** `IS.L I SAY YES. YOU?`.
- **The weights:** `I+2 S-1 F+0 L+1 BIAS-1`.

## Controls

| Control | What it does |
|---|---|
| Up | Yes, you like it |
| Down | No |
| Reset | Every weight 0: it forgets |
| Select | Back to the map |

## The model, and what the console does

- **The sum** for drink d is the bias plus the weights of what it has; over 0 is yes.
- **A wrong guess** moves each weight of what the drink has, and the bias, one step toward your answer, held within −9 and 9.
- **The next offer** is a roll of the shift register, its low four bits.
- **The glasses** are worked out again after each answer, four a unit, and a glass's filling put in or taken out a row a unit.

## How it fits

- **One slice**, 570 bytes spare. Zero page: 52 of 86 bytes. On the room template.

## Must reproduce

`tests/test_drinks.py`, answered by a player with a taste of their own: after every answer, once the glasses are drawn, the picture dot for dot, both lines, the weights and the drink offered are the model's. A taste it can learn, one it cannot, RESET, and the weights run against their ends. Every frame is 262 lines.

## Not yet

- **Hidden neurons**, so it can learn ice or lemon but not both, as Iced or hot does.
- **How many past answers it remembers**, the plan's other knob.
