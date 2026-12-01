"""Wires and brains: the reference model.

    python3 sims/wires_model.py [picture.png]

Two worlds of cells, each cell's next state from its eight neighbours.

Wireworld (Brian Silverman, 1987): a cell is empty, wire, an electron's
head or its tail. A head becomes a tail, a tail becomes wire, and wire
becomes a head if one or two of its neighbours are heads. That is enough
for electrons to run along wires, and for a diode: a little knot of wire
that lets electrons through one way and not the other.

Brian's Brain (Silverman again): a cell is off, on or dying. On becomes
dying, dying becomes off, and off comes on if exactly two neighbours are
on. From a random soup, restless patterns that never settle.

In whole numbers the 6507 does exactly:

- 24 cells across, 16 down. Cell (x, y) is drawn in the 4 by 4 dots from
  (4 x, 4 y): wire a 2 by 2 block in the middle, a head a round blob, a
  tail its corners and middle.
- A generation works out every cell from the generation before. In
  Wireworld, neighbours off the edge are empty; Brian's Brain wraps round,
  the top row next to the bottom and the left column next to the right.
- Brian's Brain starts from a soup: for each cell of rows 4 to 11,
  columns 6 to 17, a roll of the shift register: on if it is under 32.
- Fire on a cell changes it, between generations: empty to wire to head
  to empty; in Brian's Brain, off to on to off.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import Rng, help_ok, WIDTH   # noqa: E402

E, C, H, T = 0, 1, 2, 3
W, HT = 24, 16
SEED = 0x1234
SOUP = 32
GLYPH = {E: [0, 0, 0, 0], C: [0b0000, 0b0110, 0b0110, 0b0000],
         H: [0b0110, 0b1111, 0b1111, 0b0110], T: [0b1001, 0b0110, 0b0110, 0b1001]}

CLOCK_DIODES = """
........................
...............##.......
.........#######.#######
.........#.....##.......
.TH##....#..............
#....#####..............
.####....#..............
.........#..............
.........#..............
.........#..............
.........#..............
.........#.....##.......
.........######.########
...............##.......
........................
........................
"""
CLOCK_WIRE = """
........................
........................
........................
........................
.TH##...................
#....#################..
.####...................
........................
........................
........................
........................
........................
........................
........................
........................
........................
"""
PRESETS = [("CLOCK AND TWO DIODES", "W", CLOCK_DIODES), ("BRIAN'S BRAIN", "B", None),
           ("A CLOCK: DRAW ON IT", "W", CLOCK_WIRE)]
KNOB = "FIRE: DRAW  RESET: NEXT"
HELP = ["    WIRES AND BRAINS    ", "", "EACH CELL CHANGES BY ITS", "8 NEIGHBOURS. WIREWORLD:",
        "A HEAD, THEN A TAIL, RUN", "ALONG WIRE. A DIODE LETS", "THEM PASS ONE WAY ONLY. ",
        "STICK, FIRE: DRAW. RESET", ": THE NEXT WORLD.       ", "FIRE TO START           "]
assert help_ok(HELP) and all(len(p[0]) <= WIDTH for p in PRESETS)


def parse(s):
    rows = s.strip().split("\n")
    assert len(rows) == HT and all(len(r) == W for r in rows)
    m = {".": E, "#": C, "H": H, "T": T}
    return [[m[c] for c in r] for r in rows]


def step(g, brain):
    n = [r[:] for r in g]
    for y in range(HT):
        for x in range(W):
            s = g[y][x]
            if brain:                   # Brian's Brain wraps round, top to bottom and side to side
                k = sum(g[(y + dy) % HT][(x + dx) % W] == H for dy in (-1, 0, 1) for dx in (-1, 0, 1) if dy or dx)
            else:
                k = sum(g[y + dy][x + dx] == H for dy in (-1, 0, 1) for dx in (-1, 0, 1)
                        if (dy or dx) and 0 <= y + dy < HT and 0 <= x + dx < W)
            if s == H:
                n[y][x] = T
            elif s == T:
                n[y][x] = E if brain else C
            elif brain:
                n[y][x] = H if k == 2 else E
            elif s == C:
                n[y][x] = H if k in (1, 2) else C
    return n


class Room:
    def __init__(self):
        self.rng = Rng(SEED)
        self.preset = 0
        self.cx, self.cy = 12, 8
        self.load()

    def load(self):
        name, kind, art = PRESETS[self.preset]
        self.brain = kind == "B"
        self.gen = 0
        if art:
            self.g = parse(art)
        else:
            self.g = [[E] * W for _ in range(HT)]
            for y in range(4, 12):
                for x in range(6, 18):
                    if self.rng.roll() < SOUP:
                        self.g[y][x] = H

    def next_preset(self):
        self.preset = (self.preset + 1) % len(PRESETS)
        self.load()

    def step(self):
        self.g = step(self.g, self.brain)
        self.gen += 1

    def edit(self):
        s = self.g[self.cy][self.cx]
        if self.brain:
            self.g[self.cy][self.cx] = E if s else H
        else:
            self.g[self.cy][self.cx] = {E: C, C: H}.get(s, E)

    def move(self, d):
        if d == "L" and self.cx > 0:
            self.cx -= 1
        if d == "R" and self.cx < W - 1:
            self.cx += 1
        if d == "U" and self.cy > 0:
            self.cy -= 1
        if d == "D" and self.cy < HT - 1:
            self.cy += 1

    def picture(self):
        pic = set()
        for y in range(HT):
            for x in range(W):
                s = self.g[y][x]
                if self.brain and s == C:
                    s = E
                for r, bits in enumerate(GLYPH[s]):
                    for i in range(4):
                        if bits & (8 >> i):
                            pic.add((4 * x + i, 4 * y + r))
        return pic

    def lines(self):
        return {64: PRESETS[self.preset][0].ljust(WIDTH), 72: KNOB.ljust(WIDTH)}


def checks():
    out = []
    g = parse(CLOCK_DIODES)
    top = bottom = 0
    for _ in range(300):
        g = step(g, False)
        top += g[2][23] == H
        bottom += g[12][23] == H
    out.append((top > 20 and bottom == 0,
                f"300 generations of the clock: {top} electrons out of the forward diode, {bottom} out of the backward one"))
    r = Room()
    r.next_preset()
    alive = []
    for _ in range(60):
        r.step()
        alive.append(sum(v == H for row in r.g for v in row))
    out.append((min(alive) > 0, f"Brian's Brain, 60 generations: never dies out, {min(alive)} to {max(alive)} cells on"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
