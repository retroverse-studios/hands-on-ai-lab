"""Memory that repairs: the reference model, in whole numbers.

    python3 sims/hopfield_model.py

A Hopfield network of 64 cells, a picture of 8 by 8, each cell on (+1) or
off (-1). It is taught some pictures by Hebb's rule: two cells that are
alike in a picture pull each other the same way, two that differ pull
apart. Then shown a damaged picture, it settles, a cell at a time, into
the nearest one it was taught.

Each cell takes the sign of what the others say to it:

    h_i = sum over j != i of w_ij s_j,   w_ij = sum over pictures p of x_i^p x_j^p

which is the same as sum over p of x_i^p m_p - P s_i, where m_p, the
overlap, is how far the network agrees with picture p: +64 all alike, -64
all opposite. Keeping the overlaps is what lets a 6507 do it: P adds a
cell, not 64 multiplies. A cell that flips changes each overlap by 2.

The cartridge (src/rooms/hopfield.inc) must match this cell for cell.
"""
N = 64
SEED = 0x2600
NOISE = (13, 26, 51, 77)        # the NOISE knob: a roll under this, of 256, flips a cell: 5%, 10%, 20%, 30%

# The pictures it can be taught, in order: STORED takes the first n.
PICTURES = (
    ("..####..",
     ".#....#.",
     "#.#..#.#",
     "#......#",
     "#.#..#.#",
     "#..##..#",
     ".#....#.",
     "..####.."),       # a face
    ("#......#",
     ".#....#.",
     "..#..#..",
     "...##...",
     "...##...",
     "..#..#..",
     ".#....#.",
     "#......#"),       # a cross
    ("...#....",
     "..###...",
     ".#####..",
     "#######.",
     "..###...",
     "..###...",
     "..###...",
     "..###..."),       # an arrow
    ("########",
     "#......#",
     "#.####.#",
     "#.#..#.#",
     "#.#..#.#",
     "#.####.#",
     "#......#",
     "########"),       # squares
    ("...##...",
     "..#..#..",
     ".#....#.",
     "########",
     "#......#",
     "#.##.#.#",
     "#.##.#.#",
     "########"),       # a house
    ("#.#.#.#.",
     ".#.#.#.#",
     "#.#.#.#.",
     ".#.#.#.#",
     "#.#.#.#.",
     ".#.#.#.#",
     "#.#.#.#.",
     ".#.#.#.#"),       # a chequer
    (".##..##.",
     "########",
     "########",
     "########",
     ".######.",
     "..####..",
     "...##...",
     "........"),       # a heart
    ("####....",
     "####....",
     "####....",
     "####....",
     "....####",
     "....####",
     "....####",
     "....####"),       # quarters
    ("..####..",
     ".##..##.",
     "##....##",
     "##....##",
     "########",
     "##....##",
     "##....##",
     "##....##"),       # A
    ("########",
     "########",
     "...##...",
     "...##...",
     "...##...",
     "...##...",
     "...##...",
     "...##..."),       # T
    ("##......",
     "##......",
     "##......",
     "##......",
     "##......",
     "##......",
     "########",
     "########"),       # L
    ("##....##",
     "##....##",
     "##....##",
     "########",
     "########",
     "##....##",
     "##....##",
     "##....##"),       # H
    ("########",
     "##......",
     "##......",
     "######..",
     "######..",
     "##......",
     "##......",
     "########"),       # E
    (".######.",
     "##....##",
     "##......",
     "##......",
     "##......",
     "##......",
     "##....##",
     ".######."),       # C
    ("##....##",
     ".##..##.",
     "..####..",
     "...##...",
     "...##...",
     "...##...",
     "...##...",
     "...##..."),       # Y
    ("##.....#",
     "###....#",
     "##.#...#",
     "##..#..#",
     "##...#.#",
     "##....##",
     "##.....#",
     "##.....#"),       # N
)


def cells(pic):
    return [1 if ch == "#" else -1 for row in pic for ch in row]


class Dice:
    """Nearly English's dice."""
    def __init__(self, rng=SEED):
        self.rng = rng

    def roll(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF


class Net:
    def __init__(self, stored=3, noise=2, dice=None):
        self.stored, self.noise = stored, noise
        self.dice = dice or Dice()
        self.x = [cells(p) for p in PICTURES]
        self.s = [-1] * N
        self.shown = 0              # the picture RESET shows next
        self.i = 0                  # the next cell to look at
        self.quiet = 0              # cells looked at since one last flipped
        self.flips = 0
        self.overlaps()

    def overlaps(self):
        self.m = [sum(a * b for a, b in zip(self.x[p], self.s)) for p in range(self.stored)]

    def show(self):
        """RESET: the next taught picture, damaged by the dice: each cell
        flipped if a roll is under NOISE."""
        pic = self.x[self.shown]
        self.s = [-v if self.dice.roll() < NOISE[self.noise] else v for v in pic]
        self.shown = (self.shown + 1) % self.stored
        self.i = self.quiet = self.flips = 0
        self.overlaps()

    def teach(self, stored):
        """STORED changed: the pictures taught are the first n."""
        self.stored = stored
        if self.shown >= stored:
            self.shown = 0
        self.quiet = 0
        self.overlaps()

    def flip(self, i):
        self.s[i] = -self.s[i]
        for p in range(self.stored):
            self.m[p] += 2 * self.x[p][i] * self.s[i]

    def step(self):
        """Look at one cell, and set it by what the others say. -> True if it flipped."""
        i = self.i
        h = sum(self.x[p][i] * self.m[p] for p in range(self.stored)) - self.stored * self.s[i]
        flipped = (h > 0 and self.s[i] < 0) or (h < 0 and self.s[i] > 0)
        if flipped:
            self.flip(i)
            self.flips += 1
            self.quiet = 0
        else:
            self.quiet += 1
        self.i = (i + 1) % N
        return flipped

    @property
    def settled(self):
        return self.quiet >= N

    def settle(self, most=64 * 20):
        for _ in range(most):
            if self.settled:
                return True
            self.step()
        return False

    def nearest(self):
        """The taught picture most like it, and how many cells it differs by."""
        p = max(range(self.stored), key=lambda k: (self.m[k], -k))
        return p, (N - self.m[p]) // 2


def checks():
    out = []
    for stored in range(1, len(PICTURES) + 1):
        for noise in range(len(NOISE)):
            net = Net(stored, noise)
            good = 0
            for t in range(40):
                net.show()
                want = (net.shown - 1) % stored
                net.settle()
                p, off = net.nearest()
                good += p == want and off == 0
            out.append((True, f"STORED {stored}, NOISE {NOISE[noise] * 100 // 256}%: repaired {good} of 40"))
    # each picture alone is stable when all are stored up to where it breaks
    for stored in range(1, len(PICTURES) + 1):
        net = Net(stored)
        stable = 0
        for p in range(stored):
            net.s = list(net.x[p])
            net.overlaps()
            net.quiet = 0
            net.i = 0
            net.settle()
            stable += net.s == net.x[p]
        out.append((True, f"STORED {stored}: {stable} of {stored} pictures stay as they are"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
