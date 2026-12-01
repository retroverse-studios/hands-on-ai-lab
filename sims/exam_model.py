"""Rigged exam: the reference model.

    python3 sims/exam_model.py [preview.png]

From AI Toys' Overfit (its SPEC.md and index.html), with its data: seeded
mulberry32 (seed 36), 60 training points and 60 test points in two kinds,
a satellite of one kind deep in the other's ground, and 6 training points
of label noise. A spot is called whichever kind most of its k nearest
training points are. k = 31, 21, 15, 9, 5, 3, 1. At k = 1 it scores 100%
on the points it was trained on, and grows islands round the noise.

In whole numbers the 6507 does exactly:

- A coordinate is the toy's times 219, rounded down: 10 to 193.
- The distance of two points is (dx^2 + dy^2) >> 1, which fits 16 bits.
- The k nearest are the k smallest distances, a nearer point first and, at
  the same distance, the earlier point first, as the toy's stable sort.
- The kind is the one most of the k nearest are (k is odd).

These reproduce the toy's table of train and test accuracy at every k.
"""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "kit", "tools"))
import make_font                                    # noqa: E402

SCALE = 219
KS = (31, 21, 15, 9, 5, 3, 1)
START_STOP = 3                                      # k = 9, the toy's
W, MAPH = 96, 54                                    # the map: rows 0 to 53
CW, CH = 32, 18                                     # its cells, 3 by 3 dots
LO, HI = 10, 193                                    # the coordinates' range
WIDTH = 24
HELP = ["      RIGGED EXAM       ", "", "EACH SPOT IS CALLED BOX ", "OR PLUS, AS MOST OF ITS ",
        "K NEAREST POINTS ARE.   ", "DOTS: WHERE IT SAYS BOX.", "POINTS IT GETS WRONG    ",
        "BLINK. LEFT, RIGHT: K.  ", "FIRE: TRAIN OR TEST DATA", "FIRE TO START           "]
VERDICTS = ("UNDERFIT: TOO SIMPLE", "SWEET SPOT: BEST ON TEST", "OVERFIT: MEMORISED NOISE",
            "CHECKING THE OTHER KS")


def mulberry32(a):
    a &= 0xFFFFFFFF

    def imul(x, y):
        return (x * y) & 0xFFFFFFFF

    def r():
        nonlocal a
        a = (a + 0x6D2B79F5) & 0xFFFFFFFF
        t = imul(a ^ (a >> 15), 1 | a)
        t = ((t + imul(t ^ (t >> 7), 61 | t)) & 0xFFFFFFFF) ^ t
        return ((t ^ (t >> 14)) & 0xFFFFFFFF) / 4294967296
    return r


def toy_points():
    """The toy's points as floats: (x, y, kind), train then test."""
    rnd = mulberry32(36)

    def norm(mu, s):
        u = max(rnd(), 1e-9)
        v = rnd()
        return mu + math.sqrt(-2 * math.log(u)) * math.cos(2 * math.pi * v) * s

    def pt(mx, my, s, c):
        x = min(.95, max(.05, norm(mx, s)))
        y = min(.95, max(.05, norm(my, s)))
        return (x, y, c)

    def half():
        return ([pt(.32, .62, .11, 0) for _ in range(24)] + [pt(.74, .74, .05, 0) for _ in range(6)]
                + [pt(.62, .38, .11, 1) for _ in range(30)])
    train, test = half(), half()
    for i in range(6):
        train.append(pt(.62, .38, .08, 0) if i % 2 == 0 else pt(.32, .62, .08, 1))
    return train, test


def whole(pts):
    return [(int(x * SCALE), int(y * SCALE), c) for x, y, c in pts]


TOY_TRAIN, TOY_TEST = toy_points()
TRAIN, TEST = whole(TOY_TRAIN), whole(TOY_TEST)
assert all(LO <= v <= HI for p in TRAIN + TEST for v in p[:2])


def dist(p, q):
    return ((p[0] - q[0]) ** 2 + (p[1] - q[1]) ** 2) >> 1


def kind(q, k):
    """The kind at (x, y) by its k nearest training points."""
    near = sorted((dist(p, q), i, p[2]) for i, p in enumerate(TRAIN))[:k]
    return 1 if 2 * sum(c for _, _, c in near) > k else 0


def score(points, k):
    """Which of the points it gets right: a list of booleans."""
    return [kind(p, k) == p[2] for p in points]


def tenths(right, n):
    """right of n as a percentage in tenths, to the nearest, halves up."""
    return (right * 1000 + n // 2) // n


def pct(t):
    return f"{t // 10:3d}.{t % 10}"


# The picture: where each point is, in dots, and each cell's middle.
def dot_x(x):
    """A point's column: 1 to 94, so its mark stays on the picture."""
    return 1 + (x - LO) * 93 // (HI - LO)


def dot_y(y):
    """And its row, 1 to 52, the top the highest."""
    return 52 - (y - LO) * 51 // (HI - LO)


def cell_x(cx):
    """The x of cell column cx's middle, (3 cx + 1, ...), in the points' units."""
    return LO + (3 * cx * (HI - LO) + 46) // 93


def cell_y(cy):
    return LO + ((51 - 3 * cy) * (HI - LO) + 25) // 51


QX = [cell_x(c) for c in range(CW)]
QY = [cell_y(c) for c in range(CH)]


def glyph(p):
    """A point's dots: a plus for kind 0, a box for kind 1."""
    x, y = dot_x(p[0]), dot_y(p[1])
    if p[2] == 0:
        return {(x, y), (x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)}
    return {(x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)} - {(x, y)}


def masked(points):
    """The cells whose middle dot is within two dots of a point: their dot
    is left out, so each point stands clear of the dots round it."""
    out = set()
    for cy in range(CH):
        for cx in range(CW):
            mx, my = 3 * cx + 1, 3 * cy + 1
            if any(abs(dot_x(p[0]) - mx) <= 2 and abs(dot_y(p[1]) - my) <= 2 for p in points):
                out.add((cx, cy))
    return out


MASK = (masked(TRAIN), masked(TEST))


def field(k):
    """The cells it calls kind 1: a set of (cx, cy)."""
    return {(cx, cy) for cy in range(CH) for cx in range(CW) if kind((QX[cx], QY[cy], 0), k)}


class Room:
    """What the screen shows once all its work is done."""

    def __init__(self):
        self.stop, self.view = START_STOP, 0
        self.blink = 0                              # 1: the wrong points are put out
        self.curves = [(sum(score(TRAIN, k)), sum(score(TEST, k))) for k in KS]
        self.fields = {}

    def k(self):
        return KS[self.stop]

    def points(self):
        return (TRAIN, TEST)[self.view]

    def right(self):
        return score(self.points(), self.k())

    def picture(self):
        if self.stop not in self.fields:
            self.fields[self.stop] = field(self.k())
        pic = {(3 * cx + 1, 3 * cy + 1) for (cx, cy) in self.fields[self.stop] - MASK[self.view]}
        for p in self.points():
            pic |= glyph(p)
        if self.blink:
            for p, ok in zip(self.points(), self.right()):
                if not ok:
                    pic -= glyph(p)
        return pic

    def scores(self):
        tr, te = self.curves[self.stop]
        return f"TRAIN {pct(tenths(tr, 66))}% TEST {pct(tenths(te, 60))}%"

    def verdict(self):
        tests = [te for _, te in self.curves]
        peak = tests.index(max(tests))
        return VERDICTS[0 if self.stop < peak else 1 if self.stop == peak else 2].ljust(WIDTH)

    def knob(self):
        wrong = sum(not ok for ok in self.right())
        return f"K {self.k():2d}  {('TRAIN', 'TEST ')[self.view]} {wrong:2d} WRONG".ljust(WIDTH)

    def lines(self):
        return {56: self.scores(), 64: self.verdict(), 72: self.knob()}


def checks():
    out = []
    want = [(81.8, 85.0), (80.3, 85.0), (86.4, 88.3), (86.4, 91.7), (89.4, 86.7), (92.4, 80.0), (100.0, 73.3)]
    r = Room()
    got = [(tenths(tr, 66) / 10, tenths(te, 60) / 10) for tr, te in r.curves]
    out.append((got == want, f"the toy's table, train and test at k = 31 ... 1: {got}"))
    tests = [te for _, te in r.curves]
    out.append((tests.index(max(tests)) == 3 and tests.count(max(tests)) == 1,
                "the test score peaks at k = 9 alone, the toy's sweet spot"))
    out.append((max(dist(p, q) for p in TRAIN + TEST for q in TRAIN) < 65536
                and max(dist((QX[cx], QY[cy]), q) for cx in range(CW) for cy in range(CH) for q in TRAIN) < 65536,
                "every distance fits 16 bits"))
    marks = set().union(*(glyph(p) for p in TRAIN + TEST))
    out.append((all(0 <= x < W and 0 <= y < MAPH for x, y in marks), "every point's mark is on the picture"))
    isl = field(1) - field(9)
    out.append((len(isl) > 0, f"at k = 1 the map has {len(isl)} cells of kind 1 that k = 9 does not: islands"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    if len(sys.argv) > 1:
        from PIL import Image
        r = Room()
        for stop in (3, 6):
            for view in (0, 1):
                r.stop, r.view = stop, view
                pic = r.picture()
                for row, s in r.lines().items():
                    for i, ch in enumerate(s):
                        for rr, line in enumerate(make_font.G[ch]):
                            for c, d in enumerate(line):
                                if d == "#":
                                    pic.add((4 * i + c, row + rr))
                S, T = 6, 8
                img = Image.new("RGB", (W * S, 80 * T))
                px = img.load()
                for (x, y) in pic:
                    for i in range(S - 1):
                        for j in range(T - 1):
                            px[x * S + i, y * T + j] = (90, 200, 90)
                img.save(sys.argv[1].replace(".png", f"-{KS[stop]}-{view}.png"))
