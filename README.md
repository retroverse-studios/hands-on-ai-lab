# Hands-on AI Lab

Early AI ideas, each cut down until it runs on an Atari 2600 and given knobs to turn. No processor in the cartridge: the console's own 6507 does every sum.

**▶ [Play it in the browser](https://retroverse-studios.github.io/hands-on-ai-lab/)** · [Download the ROM](downloads/hands-on-ai-lab.bin) (128K, cartridge type 3E)

**Status, 2026-11-29: early build 0.3.** The framework and two rooms. **Iced or hot**: a neural network learns which drinks you enjoy, on the console. With one neuron it never gets all four right; give it a hidden layer and it does. **Chaos game**: a dot jumps half way to a corner picked by dice, and a triangle of triangles appears; move the corners with the stick. About 33 more rooms are planned (`docs/03-lab-plan.md`).

![Iced or hot after training](assets/sure.png) ![The Chaos game](assets/chaos.png)

## What is checked

`make test` runs these. The arithmetic and format checks each include a control that must fail, so a pass means something:

- **The arithmetic.** Both multiply routines against Python on 56,832 products each. The network's training on the 6507 against `sims/nn_model.py`, every weight after every step, for 0 to 4 hidden neurons (`tests/maths/`).
- **The cartridge.** Driven with the joystick in a cycle-exact 6507: Iced or hot's weights equal the model's through 1,500 training steps, it reaches SURE at the epoch the model says, one neuron never does, every HIDDEN and RATE setting trains, every frame is 262 lines, and no read or write strays (`tests/test_lab.py`).
- **The Chaos game.** Driven with the joystick, its picture equals `sims/chaos_model.py`'s dot for dot at five settings, and after a corner is moved and after RESET (`tests/test_chaos.py`).
- **The format.** 3E at 32K to 480K, and B3/S23's 96 by 80 picture from a 3E RAM bank, in two emulators (`sh tests/3e/run.sh`). `tests/3e/HARDWARE.md` is for real cartridges.

`python3 tools/check_page.py` checks the browser player in headless Chrome.

## Build

Needs dasm, Python 3 with Pillow, and for the tests that use it, Node with the atari-2600 checker and Gopher2600.

```
make            # build/hands-on-ai-lab.bin, exactly 131,072 bytes
make test       # the checks above
make release    # copy the ROM to downloads/ for the web player
python3 tools/run_lab.py 1500 fire@60 fire@120 fire@200   # frame by frame, with a profiler
```

## Read these

1. `docs/00-original-concept.md`: the idea, in Michael's words.
2. `docs/01-ideas.md`: the first list of ideas.
3. `docs/02-neural-net-plan.md`: the neural network worked through.
4. `docs/03-lab-plan.md`: the plan. Every idea on one cartridge, with a menu and knobs in each room.
5. `docs/04-maths-spec.md`: the network's exact arithmetic, measured on the 6507.
6. `docs/05-ai-toys.md`: which of Michael's [AI Toys](https://aitoys.borck.education/) become rooms, and the house rules taken from them.
7. `docs/06-more-rooms.md`: Mandelbrot's shortcuts, a decision tree, a tiny language model, more word rooms, and the Atari as a terminal.
8. `docs/rooms/`: a specification for each room, with its "wait, what?" moment.
9. `docs/decisions.md`: what is settled and what is open.
10. `docs/sources.md`: where each claim came from, and which are measured.

## Layout

| Path | What |
|---|---|
| `src/main.asm` | The fixed 2K: the frame, the 96 by 80 picture, input, text, map squares, starting rooms |
| `src/rooms/` | One file per room. Each room is its own program in its own slice |
| `src/maths/` | The multiply and the network |
| `sims/` | The Python models, the answer keys |
| `notebooks/` | `atari_titles_gpt.ipynb` trains the tiny language model on `data/titles.txt` and compares it with Shannon's letter tables |
| `tools/` | Table generators, the cycle-exact 6507 (`tools/vcs/`, from B3/S23, with 3E added), the runner and the page check |
| `play/`, `index.html`, `assets/`, `downloads/` | The web page and the browser player |

## Credits

The 96 by 80 picture and the 6507 model come from [B3/S23](https://github.com/retroverse-studios/b3s23), Conway's Game of Life for the 2600. The browser player is [Stellerator](https://github.com/6502ts/6502.ts) by Christian Speckner (`play/LICENSE-stellerator.md`). The companion Python package is [Hands on AI](https://github.com/michael-borck/hands-on-ai).

## How this is made

Michael Borck sets the direction and decides. The code, the tools that check it and the documents were written with Claude, an AI model made by Anthropic, working in Claude Code, and are checked by the scripts kept beside them.

Source code and ROMs: MIT licence (`LICENSE`). Documents: CC BY-NC-SA 4.0 (`LICENSE-DOCS`). Atari is a trademark of its owner, which has no connection with this project.
