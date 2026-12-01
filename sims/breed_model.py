"""Breeding: the reference model.

    python3 sims/breed_model.py [picture.png]

Richard Dawkins' biomorphs (The Blind Watchmaker, 1986), bred by the
player. Nine numbers, the genes, draw a creature: a branching tree, the
same on both sides. The middle one of nine is the parent; the eight round
it are its children, each with one gene changed by one. Pick one and it
becomes the parent of eight more. Nobody draws the creatures: picking is
all the player does.

In whole numbers the 6507 does exactly:

- Genes 0 to 7 are the eight directions a line can go, as steps across
  and down: direction k (0 straight on, 1 to 7 turning one way round) goes
  (DX[k], DY[k]), with DX = 0, g0, g1, g2, 0, -g2, -g1, -g0 and
  DY = g3, g4, g5, g6, g7, g6, g5, g4. Each is -3 to 3. Gene 8 is the
  depth, 1 to 6.
- The trunk goes from the root in direction 0, depth times its step. Each
  line of length L > 1 has two branches of length L - 1, directions one
  step either side of its own. The branches on one side of the trunk are
  worked out; the other side is their mirror, dot for dot.
- A line is Bresenham's, from its start to its end, every dot lit.
- A creature must fit its box: no dot more than 14 across from the trunk,
  and at most 19 rows from top to bottom. It is placed with the trunk in
  the middle of its cell, and as high as its spare rows halved, rounded
  down, from the top.
- A child: a roll of the shift register picks a gene (its low 4 bits, if
  under 9; if not, roll again) and up or down (bit 4). A gene that would
  leave its range, or a creature that would not fit, is rolled again.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "kit", "tools"))

WIDTH = 24
NG = 9
GMIN, GMAX = -3, 3
DMIN, DMAX = 1, 6
START = [1, 1, 0, -1, -1, 0, 0, 0, 2]   # a short stick with a twig each side
SEED = 0x2B91
MIDDLE = 4
CHILDREN = [0, 1, 2, 3, 5, 6, 7, 8]
HALF_W = 14                             # dots either side of the trunk
TALL = 19                               # rows
CELL_W, CELL_H = 32, 21
HELP = ["        BREEDING        ", "", "NINE NUMBERS, ITS GENES,", "DRAW EACH CREATURE. ITS ",
        "EIGHT CHILDREN EACH HAVE", "ONE GENE CHANGED BY ONE.", "YOU CHOOSE WHO BREEDS.  ",
        "STICK, FIRE: PICK ONE.  ", "RESET: START AGAIN.     ", "FIRE TO START           "]
assert all(len(t) <= WIDTH for t in HELP)


def lfsr_step(v):
    return (v >> 1) ^ (0xB400 if v & 1 else 0)


def steps(g):
    dx = [0, g[0], g[1], g[2], 0, -g[2], -g[1], -g[0]]
    dy = [g[3], g[4], g[5], g[6], g[7], g[6], g[5], g[4]]
    return dx, dy


def segments(g, x=0, y=0):
    """The trunk, then the branches on one side, in the 6507's order: each
    line's first branch (direction k - 1) before its second (k + 1)."""
    dx, dy = steps(g)
    d = g[8]
    out = [(x, y, x, y + d * dy[0])]
    if d == 1:
        return out

    def branch(x, y, length, k):
        k &= 7
        nx, ny = x + length * dx[k], y + length * dy[k]
        out.append((x, y, nx, ny))
        if length > 1:
            branch(nx, ny, length - 1, k - 1)
            branch(nx, ny, length - 1, k + 1)
    branch(x, y + d * dy[0], d - 1, 7)
    return out


def line(x0, y0, x1, y1):
    """Bresenham's line, as the 6507 steps it."""
    pts = []
    ax, ay = abs(x1 - x0), -abs(y1 - y0)
    sx, sy = (1 if x0 < x1 else -1), (1 if y0 < y1 else -1)
    e = ax + ay
    while True:
        pts.append((x0, y0))
        if x0 == x1 and y0 == y1:
            return pts
        e2 = 2 * e
        if e2 >= ay:
            e += ay
            x0 += sx
        if e2 <= ax:
            e += ax
            y0 += sy


def box(g):
    """The creature's ends: (most across either side, top, bottom), from its
    lines' ends, which is where Bresenham's dots stop too."""
    xs, ys = [0], [0]
    for a, b, c, d in segments(g):
        xs += [a, c]
        ys += [b, d]
    return max(max(xs), -min(xs)), min(ys), max(ys)


def fits(g):
    w, top, bottom = box(g)
    return w <= HALF_W and bottom - top < TALL


def creature(g, cell):
    """Its dots on the screen, in cell 0 to 8."""
    w, top, bottom = box(g)
    cx = CELL_W * (cell % 3) + 16
    oy = CELL_H * (cell // 3) + 1 + (TALL - 1 - (bottom - top)) // 2 - top
    segs = segments(g, cx, oy)
    dots = set(line(*segs[0]))
    for s in segs[1:]:
        for x, y in line(*s):
            dots |= {(x, y), (2 * cx - x, y)}
    return dots


def bracket(cell):
    """The marks round the cell the stick points at: three dots each way
    from each corner."""
    x0, y0 = CELL_W * (cell % 3), CELL_H * (cell // 3)
    x1, y1 = x0 + CELL_W - 1, y0 + CELL_H - 1
    out = set()
    for (x, y, sx, sy) in ((x0, y0, 1, 1), (x1, y0, -1, 1), (x0, y1, 1, -1), (x1, y1, -1, -1)):
        out |= {(x + sx * i, y) for i in range(3)} | {(x, y + sy * i) for i in range(3)}
    return out


def genes_text(g):
    return "".join(f"{v:2d}" for v in g[:8]) + f" DEPTH {g[8]}"


class Room:
    def __init__(self):
        self.lfsr = SEED
        self.reset()

    def roll(self):
        for _ in range(8):
            self.lfsr = lfsr_step(self.lfsr)
        return self.lfsr & 0xFF

    def reset(self):
        """RESET, and the start: the first creature, and its children. The
        shift register runs on."""
        self.gen = 0
        self.breed(list(START))

    def breed(self, parent):
        self.genes = [None] * 9
        self.genes[MIDDLE] = list(parent)
        self.rolls = 0
        for cell in CHILDREN:
            while True:
                r = self.roll()
                self.rolls += 1
                j = r & 15
                if j >= NG:
                    continue
                g = list(parent)
                g[j] += 1 if r & 16 else -1
                lo, hi = (DMIN, DMAX) if j == 8 else (GMIN, GMAX)
                if not lo <= g[j] <= hi or not fits(g):
                    continue
                self.genes[cell] = g
                break
        self.cursor = MIDDLE

    def pick(self):
        """Fire: the creature under the cursor becomes the parent."""
        self.gen = min(self.gen + 1, 99)
        self.breed(self.genes[self.cursor])

    def move(self, d):
        c, r = self.cursor % 3, self.cursor // 3
        if d == "L" and c > 0:
            c -= 1
        if d == "R" and c < 2:
            c += 1
        if d == "U" and r > 0:
            r -= 1
        if d == "D" and r < 2:
            r += 1
        self.cursor = 3 * r + c

    def picture(self):
        dots = set()
        for cell in range(9):
            dots |= creature(self.genes[cell], cell)
        return dots | bracket(self.cursor)

    def lines(self):
        return {64: genes_text(self.genes[self.cursor]).ljust(WIDTH),
                72: f"GENERATION {self.gen:2d} FIRE: PICK".ljust(WIDTH)}


def checks():
    out = [(fits(START), "the first creature fits its box")]
    r = Room()
    rolls, good = 0, True
    for _ in range(200):                # 200 picks at random
        r.cursor = CHILDREN[r.roll() & 7]
        r.pick()
        rolls += r.rolls
        for g in r.genes:
            good &= fits(g) and all(GMIN <= v <= GMAX for v in g[:8]) and DMIN <= g[8] <= DMAX
    out.append((good, "in 200 picks at random, every gene in range and every creature in its box"))
    out.append((rolls / 200 < 40, f"a brood takes {rolls / 200:.1f} rolls on average"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    r = Room()
    for row, t in sorted(r.lines().items()):
        print(f"{row:2d} |{t}|")
    if len(sys.argv) > 1:
        from PIL import Image
        img = Image.new("L", (96 * 4, 64 * 4))
        for (x, y) in r.picture():
            for px in range(4):
                for py in range(4):
                    img.putpixel((x * 4 + px, y * 4 + py), 255)
        img.save(sys.argv[1])
