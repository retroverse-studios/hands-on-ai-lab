# How AI was used to make Hands-on AI Lab

Some people in the Atari 2600 scene would rather not play or support cartridges made with AI. This page is here so they can decide with the facts in front of them.

The cartridge is also about AI: its rooms are early AI ideas cut down to run on a 2600. That is its subject. This page is about how it was made.

## What generative AI models did

- Wrote the code: the 6507 assembly for the map and the thirty-six rooms in [`src/`](src/), the table generators in [`tools/`](tools/), and the notebook in [`notebooks/`](notebooks/) that trains Tiny GPT's weights.
- Wrote the tools that check it: a Python model of each room in [`sims/`](sims/) and the tests in [`tests/`](tests/).
- Wrote the documents: the README, the manual ([`MANUAL.md`](MANUAL.md)), the plans, room specifications, decisions and sources in [`docs/`](docs/), and the landing page.
- Made the paintings on the landing page, with a generative image model run on my own machine. [`art/README.md`](art/README.md) has the prompts and seeds.
- Turned several of my [AI Toys](https://aitoys.borck.education/) into rooms, keeping their data. The manual's credits list which.

The lab kit in [`kit/`](kit/) is a copy of [atari-lab-kit](https://github.com/retroverse-studios/atari-lab-kit), which I also made with generative AI models.

## What I did

I set the direction and decide what goes in. The idea is mine, and [`docs/00-original-concept.md`](docs/00-original-concept.md) has it in my words. One of my rules is that there is no extra processor in the cartridge.

I check the work by playing it. I do not review the code line by line; the automated checks below do that job. I am a long-time watcher of the 2600 scene, not a 2600 expert.

## The song

*One Bead Less*, the song on the game's page, is not in the cartridge. Generative AI models wrote its words, from the lab's rooms, and made its music and singing. Michael Borck picked it by ear from three takes. [How the song was made](https://third-voice.retroverse.studio/making-of.html) is told in the Third Voice project, which keeps a song for each game.

## The trailer

The trailer at the top of the game's page was made with [Trailerwright](https://github.com/retroverse-studios/trailerwright). The gameplay in it is recorded from the cartridge, played by a program. Generative AI models wrote the narration and made the paintings, the music and the voice. Michael Borck chose the style, watched the first versions of the studio's trailers and asked for changes. [How the trailers are made](https://trailerwright.retroverse.studio/making-trailers.html).

## What AI did not make

- The tools the cartridge is built and run with: the [dasm](https://dasm-assembler.github.io/) assembler, the [Gopher2600](https://github.com/JetSetIlly/Gopher2600) emulator used by the format tests, and the browser player, [Stellerator](https://github.com/6502ts/6502.ts) by Christian Speckner (`play/LICENSE-stellerator.md`).
- The list of 671 game titles in `data/titles.txt`, taken from the game database inside [Stella](https://stella-emu.github.io/).
- The ideas the rooms are built on. The manual's "A walk through the history of AI" names the people behind each, from Thomas Bayes in 1763 to Ashish Vaswani and others in 2017, among them Claude Shannon, Frank Rosenblatt, Martin Gardner, Joseph Weizenbaum, John Conway, John Hopfield and Craig Reynolds. The Datasaurus sets are Justin Matejka and George Fitzmaurice's.

## How the work is checked

- I have played Hands-on AI Lab in Stella, in the browser, and from a Harmony cartridge on a real Atari 2600, at each stage as it was built. I also have an UnoCart and a Wi-Fi cartridge, and will test on those next.
- `make test` drives the cartridge with the joystick in a cycle-exact model of the 6507 and compares it with the Python model of each room: weights, counts, text and the picture dot for dot. The README's "What is checked" lists what each room's test compares.
- The tests also check that frames are 262 TV lines and that no read or write strays. The arithmetic and format checks each include a control that must fail.
- The 3E cartridge format is checked in two emulators.
- `kit/tools/check_page.py` checks the browser player in headless Chrome.
- The models that wrote the code also wrote these checks.
- [`docs/sources.md`](docs/sources.md) says where each claim came from and which are measured. Mistakes may remain. If you find one, please [open an issue](https://github.com/retroverse-studios/hands-on-ai-lab/issues) or send a pull request.

## The project history

All 37 commits so far carry a co-author line that names the model which helped. Treat the whole of Hands-on AI Lab as made with AI help.
