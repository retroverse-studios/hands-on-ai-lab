# Art: Hands-on AI Lab

Paintings for the landing page (`index.html`), in the manner of a 1981 video game box. The page uses `hero-c.jpg`; the other two were the candidates beside it. They are deliberately grander than anything on the cartridge: the page puts the real screens straight under them.

| File | What |
|---|---|
| `assets/art/hero-a.jpg` | A glowing woven sphere full of green beads on a wooden table, white doves leaving it. Prompt 3, seed 333 |
| `assets/art/hero-b.jpg` | A glowing orb in a green frame, a crowd of doves. Prompt 3, seed 81 |
| `assets/art/hero-c.jpg` | **The one on the page.** An orange sun over a dark land, a beam of light, white birds crossing. Prompt 2, seed 47 |

## How they were made

With a generative image model run on the author's own machine: limn, with the SDXL model `juggernautXL_v9`, at 1344 by 768, the way The Deep Six's paintings were made. The model cannot spell, so the prompts ask for no lettering and all type is set by the page. The PNG masters are not kept in the repository; the seeds below make them again.

Prompt 3 (seeds 11, 23, 47, 333, 2600, 81):

    limn -m juggernautXL_v9 -s 1344x768 --seed 333 \
      --negative "text, letters, numbers, words, typography, logo, watermark, signature, frame, border, photo, 3d render, anime, robot, android, person, man, woman, face, window, plants, planet, mountains, landscape" \
      -o lat-333.png \
      "1981 vintage video game box art, dramatic airbrushed science fiction painting: a giant glowing ball and stick lattice, like an enormous molecular model, hundreds of luminous orange and green glass spheres connected by thin glowing rods in layers, floating in a pitch black room above a table, on the table a small wood-grain home video game console with one black joystick, beams of light rising from the console into the lattice, a flock of white doves flying out of the lattice towards the viewer, heroic low angle, deep black shadows, rich saturated gouache and airbrush, 1980s pulp science fiction illustration"

Prompt 2 (seed 47), the same negative without "planet, mountains, landscape":

    "1981 vintage video game box art, epic airbrushed science fiction painting: in an immense black void, a colossal glowing constellation of luminous orange and green spheres joined by thin beams of light, layer upon layer like a vast neural network, towering upwards, at its foot a tiny wood-grain home video game console with one joystick and a single small glowing television screen, a flock of bright white birds wheeling out of the network across the dark sky, immense scale, heroic low angle, deep shadows, rich saturated gouache and airbrush, 1980s pulp science fiction paperback cover illustration"

A first prompt, with a scientist in a laboratory, was tried and not used.

The paintings are under CC BY-NC 4.0 with the documents: `LICENSE-DOCS`.
