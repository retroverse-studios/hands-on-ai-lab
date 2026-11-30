"""One-line worlds: the reference model.

    python3 sims/oneline_model.py

A row of 96 cells, the ends joined round. Each new row is made from the one
above: a cell looks at itself and its two neighbours, eight possible
patterns, and a rule of 8 bits says what each pattern makes. Rule 30, from
a single cell, makes chaos good enough to have been used for random
numbers; rule 90 makes Sierpinski's triangle; rule 110 can compute anything.
The rows fill the world from the top; at the bottom they go on from the top.

The cartridge (src/rooms/oneline.inc) must match this cell for cell.
"""
W = 96
ROWS = 56                       # the world: picture rows 8 to 63
TOP = 8
RULES = (30, 90, 110, 184, 54, 150, 45, 73)     # the RULE knob's presets
SEED = 0x2600


class Dice:
    def __init__(self, rng=SEED):
        self.rng = rng

    def roll(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF


class World:
    def __init__(self, rule=30, random_start=False, dice=None):
        self.rule = rule
        self.dice = dice or Dice()
        self.start(random_start)

    def start(self, random_start=False):
        if random_start:
            bits = []
            for _ in range(12):
                b = self.dice.roll()
                bits += [b >> (7 - k) & 1 for k in range(8)]
            self.row = bits
        else:
            self.row = [0] * W
            self.row[W // 2] = 1
        self.rows = {0: list(self.row)}     # picture row (0 to ROWS-1) -> cells
        self.at = 0                         # the row last made
        self.gen = 0

    def step(self):
        r = self.row
        self.row = [self.rule >> (r[(i - 1) % W] << 2 | r[i] << 1 | r[(i + 1) % W]) & 1 for i in range(W)]
        self.at = (self.at + 1) % ROWS
        self.rows[self.at] = list(self.row)
        self.gen += 1

    def lit(self):
        return {(x, TOP + y) for y, cells in self.rows.items() for x, v in enumerate(cells) if v}


def checks():
    out = []
    w = World(90)
    for _ in range(31):
        w.step()
    out.append((sum(w.row) == 2 ** bin(31).count("1"), f"rule 90 from one cell: row 31 has {sum(w.row)} cells, 2 to the number of 1s in 31"))
    w = World(30)
    centre = []
    for _ in range(200):
        centre.append(w.row[W // 2])
        w.step()
    ones = sum(centre[:40])
    out.append((15 <= ones <= 25, f"rule 30 from one cell: its middle column, 40 rows, {ones} on: {''.join(map(str, centre[:40]))}"))
    w = World(184)
    for _ in range(10):
        w.step()
    out.append((sum(w.row) == 1, "rule 184, traffic: one car drives on, still one"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
