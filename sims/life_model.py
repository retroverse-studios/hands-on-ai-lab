"""Life: the reference model.

    python3 sims/life_model.py

Conway's Game of Life on a grid 96 across and 64 down that wraps at every
edge. A cell is born with exactly three live neighbours, lives on with two
or three, and otherwise dies. The cartridge (src/rooms/life.inc) must match
this cell for cell after every generation.

The seeds are placed here, and tools/make_tables.py writes them out for the
cartridge. SOUP comes from the cartridge's own 16-bit shift register, so it
is the same field every time.
"""

W, H = 96, 64


def rle(text, x0, y0):
    """Cells of a pattern in the usual run-length form, moved to x0, y0."""
    cells, x, y, n = [], 0, 0, ""
    for ch in text:
        if ch.isdigit():
            n += ch
            continue
        k = int(n) if n else 1
        n = ""
        if ch == "b":
            x += k
        elif ch == "o":
            cells += [(x0 + x + i, y0 + y) for i in range(k)]
            x += k
        elif ch == "$":
            y += k
            x = 0
        elif ch == "!":
            break
    return cells


GUN = ("24bo11b$22bobo11b$12b2o6b2o12b2o$11bo3bo4b2o12b2o$2o8bo5bo3b2o14b$"
       "2o8bo3bob2o4bobo11b$10bo5bo7bo11b$11bo3bo20b$12b2o!")

# The seeds, in the order RESET steps through them. A name is 12 characters
# on the status line. SOUP and EMPTY have no list of cells.
SEEDS = [
    ("R-PENTOMINO", rle("b2o$2ob$bo!", 46, 30)),
    ("GLIDER", rle("bo$2bo$3o!", 8, 8)),
    ("GLIDER GUN", rle(GUN, 6, 6)),
    ("ACORN", rle("bo5b$3bo3b$2o2b3o!", 44, 30)),
    ("DIEHARD", rle("6bob$2o6b$bo3b3o!", 44, 30)),
    ("SOUP", None),
    ("EMPTY", []),
]
NAMES = [s[0] for s in SEEDS]
SOUP_SEED = 0x2600


def lfsr(s):
    """One step of the cartridge's shift register: 16 bits, taps $B400."""
    carry = s & 1
    s >>= 1
    return s ^ 0xB400 if carry else s


def soup():
    """A quarter of the cells alive: each byte of the grid is two bytes of
    the shift register, eight steps apart, anded together."""
    s, cells = SOUP_SEED, []
    for y in range(H):
        for b in range(W // 8):
            for _ in range(8):
                s = lfsr(s)
            v = s & 0xFF
            for _ in range(8):
                s = lfsr(s)
            v &= s & 0xFF
            cells += [(b * 8 + bit, y) for bit in range(8) if v & (0x80 >> bit)]
    return cells


class Life:
    def __init__(self, seed=0):
        self.load(seed)

    def load(self, seed):
        self.seed = seed
        cells = SEEDS[seed][1]
        self.cells = set(soup() if cells is None else cells)
        self.gen = 0

    def flip(self, x, y):
        self.cells ^= {(x, y)}

    def put(self, x, y):
        self.cells.add((x, y))

    def step(self):
        counts = {}
        for (x, y) in self.cells:
            for dx in (-1, 0, 1):
                for dy in (-1, 0, 1):
                    if dx or dy:
                        k = ((x + dx) % W, (y + dy) % H)
                        counts[k] = counts.get(k, 0) + 1
        self.cells = {k for k, n in counts.items() if n == 3 or (n == 2 and k in self.cells)}
        self.gen += 1

    def run(self, n):
        for _ in range(n):
            self.step()
        return self

    def picture(self):
        return set(self.cells)

    def text(self):
        return "\n".join("".join("#" if (x, y) in self.cells else "." for x in range(W)) for y in range(H))


def checks():
    """What the seeds do, as numbers. -> list of (ok, text)."""
    out = []
    g = Life(NAMES.index("GLIDER"))
    start = set(g.cells)
    g.run(4)
    out.append((g.cells == {(x + 1, y + 1) for x, y in start},
                "GLIDER: after 4 generations it is the same shape, one cell down and to the right"))
    g.run(4 * 96 * 2 - 4)
    out.append((g.cells == start, "and after 768 it is back where it began, round the edges"))
    d = Life(NAMES.index("DIEHARD")).run(129)
    alive = len(d.cells)
    d.step()
    out.append((alive > 0 and not d.cells, f"DIEHARD: {alive} cells at generation 129, none at 130"))
    r = Life(NAMES.index("R-PENTOMINO")).run(100)
    out.append((len(r.cells) == 121, f"R-PENTOMINO: 5 cells are {len(r.cells)} after 100 generations"))
    gun = Life(NAMES.index("GLIDER GUN"))
    n0 = len(gun.cells)
    gun.run(30)
    out.append((n0 == 36 and len(gun.cells) == 36 + 5,
                f"GLIDER GUN: {n0} cells, and after 30 generations the same and one glider"))
    s = Life(NAMES.index("SOUP"))
    out.append((1300 < len(s.cells) < 1800, f"SOUP: {len(s.cells)} of {W * H} cells alive, about a quarter"))
    return out


if __name__ == "__main__":
    for i, name in enumerate(NAMES):
        m = Life(i)
        print(f"{name:12s} {len(m.cells):5d} cells")
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
