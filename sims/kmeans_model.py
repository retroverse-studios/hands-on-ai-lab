"""The reference model of the K-Means Stepper room. docs/rooms/k-means-stepper.md
says it in words; the 6507 code in src/rooms/kmeans.inc must match it.

    python3 sims/kmeans_model.py        every set, K and start, and the checks of the room's moments

The first set, TOY, and the starts A, B and C are the AI Toys K-Means
Stepper's own (ai-toys/k-means-stepper): the same generator, seed and order,
so a class that played the web toy meets the same data here. The other sets
are made here. The player can also place the centres, and the points. The toy works in decimals
from 0 to 1. The cartridge works in whole numbers from 0 to 252, a quarter
of a dot on a grid of 63, the same both ways so that distance means the same
across and down. On screen a point is drawn at column m x 3 / 8 and row m / 4.
"""
import itertools, math

UNIT = 252
STARTS = {
    2: {"A": [(.91, .08), (.10, .22)], "B": [(.64, .47), (.94, .18)], "C": [(.13, .06), (.91, .28)]},
    3: {"A": [(.22, .12), (.33, .48), (.88, .25)], "B": [(.63, .91), (.75, .12), (.12, .10)],
        "C": [(.83, .10), (.38, .49), (.93, .30)]},
    4: {"A": [(.26, .11), (.36, .42), (.12, .36), (.87, .29)], "B": [(.15, .08), (.91, .11), (.39, .43), (.74, .42)],
        "C": [(.21, .27), (.82, .38), (.81, .13), (.65, .93)]},
    5: {"A": [(.61, .50), (.73, .91), (.72, .25), (.93, .64), (.08, .46)],
        "B": [(.40, .38), (.83, .23), (.09, .45), (.17, .90), (.22, .17)],
        "C": [(.24, .46), (.19, .07), (.91, .49), (.63, .49), (.78, .20)]},
}


def mulberry32(a):
    def rnd():
        nonlocal a
        a = (a + 0x6D2B79F5) & 0xFFFFFFFF
        t = ((a ^ (a >> 15)) * (1 | a)) & 0xFFFFFFFF
        t = ((t + (((t ^ (t >> 7)) * (61 | t)) & 0xFFFFFFFF)) & 0xFFFFFFFF) ^ t
        return ((t ^ (t >> 14)) & 0xFFFFFFFF) / 4294967296
    return rnd


def toy_points():
    """The toy's 60 points, as its JavaScript makes them."""
    rnd = mulberry32(53)

    def norm(mu, s):
        u, v = max(rnd(), 1e-9), rnd()
        return mu + math.sqrt(-2 * math.log(u)) * math.cos(2 * math.pi * v) * s

    clamp = lambda x: min(.96, max(.04, x))
    pts = []
    for n, mx, my, sx, sy in ((18, .18, .70, .05, .05), (20, .78, .70, .05, .05),
                              (10, .48, .70, .03, .03), (12, .50, .18, .06, .05)):
        for _ in range(n):
            x = clamp(norm(mx, sx))
            y = clamp(norm(my, sy))
            pts.append((x, y))
    return pts


to_unit = lambda v: round(v * UNIT)
START = {k: {s: [(to_unit(x), to_unit(y)) for x, y in c] for s, c in d.items()} for k, d in STARTS.items()}
NPOINTS = 60
HIST = 16                   # places a centre's track remembers


def made_points(seed, clumps=None, bands=None):
    """A set made here: clumps of (how many, middle x, middle y, spread), or
    bands of (how many, from x, to x, middle y, spread), in the toy's 0 to 1."""
    rnd = mulberry32(seed)

    def norm(mu, s):
        u, v = max(rnd(), 1e-9), rnd()
        return mu + math.sqrt(-2 * math.log(u)) * math.cos(2 * math.pi * v) * s

    clamp = lambda x: min(.96, max(.04, x))
    pts = []
    for n, mx, my, sd in clumps or ():
        for _ in range(n):
            x = clamp(norm(mx, sd))
            pts.append((x, clamp(norm(my, sd))))
    for n, x0, x1, my, sd in bands or ():
        for _ in range(n):
            x = x0 + (x1 - x0) * rnd()
            pts.append((clamp(x), clamp(norm(my, sd))))
    return pts


SETS = ("TOY", "TWO", "THREE", "FOUR", "BANDS")     # and OWN, which the player places
_made = {
    "TOY": toy_points(),
    "TWO": made_points(21, clumps=((30, .27, .50, .07), (30, .73, .50, .07))),
    "THREE": made_points(31, clumps=((20, .25, .30, .06), (20, .75, .30, .06), (20, .50, .75, .06))),
    "FOUR": made_points(41, clumps=((15, .25, .25, .055), (15, .75, .25, .055),
                                    (15, .25, .75, .055), (15, .75, .75, .055))),
    "BANDS": made_points(51, bands=((30, .08, .92, .38, .03), (30, .08, .92, .62, .03))),
}
POINTSETS = {name: [(to_unit(x), to_unit(y)) for x, y in pts] for name, pts in _made.items()}
POINTS = POINTSETS["TOY"]


def root(d):
    """The square root of d, to the nearest whole number: the root of 4d,
    rounded down, plus one, halved. The cartridge does the same."""
    return (math.isqrt(4 * d) + 1) >> 1


def screen(m):
    """Where a place is drawn: (column 0-94, row 0-63)."""
    return (m[0] * 3) >> 3, m[1] >> 2


def place(col, row):
    """The place a cursor at this column and row puts a point or a centre:
    the lowest whose column this is, and the top of its row."""
    return (col * 8 + 2) // 3, row * 4


CUR_MIN, CUR_MAX = (2, 2), (92, 61)     # the cursor's range, so marks stay in the picture


def line(p0, p1):
    """The dots of a straight line from p0 to p1, both ends included, as
    the cartridge steps them (Bresenham, the error starting at half the
    longer side)."""
    (x, y), (x1, y1) = p0, p1
    dx, dy = abs(x1 - x), abs(y1 - y)
    sx, sy = (1 if x1 >= x else -1), (1 if y1 >= y else -1)
    out = [(x, y)]
    if dx >= dy:
        err = dx >> 1
        while x != x1:
            x += sx
            err -= dy
            if err < 0:
                err += dx
                y += sy
            out.append((x, y))
    else:
        err = dy >> 1
        while y != y1:
            y += sy
            err -= dx
            if err < 0:
                err += dy
                x += sx
            out.append((x, y))
    return out


def mark(c):
    """A centre's mark: an X five dots across."""
    x, y = c
    return [(x + d, y + e * d) for d in (-2, -1, 0, 1, 2) for e in (1, -1)]


# A point's mark says its group: a plus, a box, a cross, a bar, a post. One
# list of dots serves them all, each a run of it. A point in no group is a dot.
SHAPE_DOTS = [(-1, 0), (1, 0), (0, 0), (0, -1), (0, 1),
              (0, 0), (-1, -1), (1, -1), (-1, 1), (1, 1),
              (-1, 0), (1, 0), (0, -1), (0, 1)]
SHAPE_RUN = [(0, 5), (6, 14), (5, 10), (0, 3), (2, 5), (2, 3)]      # groups 0-4, then no group


def shape(p, group):
    x, y = p
    a, b = SHAPE_RUN[5 if group is None else group]
    return [(x + dx, y + dy) for dx, dy in SHAPE_DOTS[a:b]]


class KMeans:
    def __init__(self, k=3, start="A", points=None, cents=None):
        """start: A, B, C, or OWN with the centres given. points: a set's
        name, or the player's own list."""
        self.k, self.start = k, start
        self.points = list(POINTSETS[points or "TOY"] if isinstance(points or "TOY", str) else points)
        self.cents = list(cents if start == "OWN" else START[k][start])
        self.hist = [[c] for c in self.cents]   # each centre's track
        self.assign = None
        self.phase = "assign"
        self.iters = 0
        self.moved = 0
        self.converged = False
        self.total = 0                      # the sum of each point's distance to its centre

    def nearest(self, p):
        best, bd = 0, None
        for i, c in enumerate(self.cents):
            d = (p[0] - c[0]) ** 2 + (p[1] - c[1]) ** 2
            if bd is None or d < bd:        # a tie goes to the earlier centre
                best, bd = i, d
        return best, bd

    def step(self):
        if self.converged:
            return
        if self.phase == "assign":
            old = self.assign
            new, total = [], 0
            for p in self.points:
                i, d = self.nearest(p)
                new.append(i)
                total += root(d)
            self.assign, self.total = new, total
            self.iters += 1
            self.moved = len(new) if old is None else sum(a != b for a, b in zip(old, new))
            if old is not None and self.moved == 0:
                self.converged = True
            else:
                self.phase = "move"
        else:
            for i in range(self.k):
                mine = [p for p, a in zip(self.points, self.assign) if a == i]
                if mine:                    # a centre with no points stays where it is
                    self.cents[i] = (sum(p[0] for p in mine) // len(mine), sum(p[1] for p in mine) // len(mine))
                h = self.hist[i]
                if len(h) == HIST:          # the track is full: its last place is forgotten
                    h.pop()
                h.append(self.cents[i])
            self.phase = "assign"

    def run(self):
        while not self.converged:
            self.step()
        return self

    def tracks(self):
        """Each centre's track: a dotted line from each place it has been to the next."""
        dots = []
        for h in self.hist:
            for a, b in zip(h, h[1:]):
                dots += line(screen(a), screen(b))[::2]
        return dots

    def picture(self):
        """The dots lit on screen: each point as its group's mark, and each
        centre's track and its X."""
        groups = self.assign or [None] * len(self.points)
        lit = {d for p, g in zip(self.points, groups) for d in shape(screen(p), g)}
        lit.update(self.tracks())
        for c in self.cents:
            lit.update(mark(screen(c)))
        return lit

    def shown(self):
        """The distance as the room shows it, in hundredths of the toy's unit."""
        return (self.total * 102) >> 8

    def sizes(self):
        return [self.assign.count(i) for i in range(self.k)]


def disagree(a1, a2, k):
    """Points that are grouped differently, whatever the groups are called."""
    return min(sum(pm[x] != y for x, y in zip(a1, a2)) for pm in itertools.permutations(range(k)))


def truth(name):
    """Which clump or band each point of a made set came from."""
    sizes = {"TWO": (30, 30), "THREE": (20, 20, 20), "FOUR": (15, 15, 15, 15), "BANDS": (30, 30)}[name]
    return [g for g, n in enumerate(sizes) for _ in range(n)]


def checks():
    out = []
    a, b = KMeans(3, "A").run(), KMeans(3, "B").run()
    out.append((sorted(a.sizes()) == [12, 20, 28] and sorted(b.sizes()) == [12, 18, 30],
                f"TOY, K 3: start A converges to groups of {sorted(a.sizes())}, start B to {sorted(b.sizes())}"))
    d = disagree(a.assign, b.assign, 3)
    out.append((d == 10, f"both converged, and they disagree on {d} of 60 points"))
    out.append((a.shown() != b.shown(),
                f"distance {a.shown() / 100:.2f} from A and {b.shown() / 100:.2f} from B (the toy: 6.18 and 6.26)"))
    slow = max(KMeans(k, s, name).run().iters for name in SETS for k in START for s in "ABC")
    out.append((slow <= HIST, f"all {len(SETS) * 12} sets, K and starts converge, in at most {slow} assigns: "
                              f"a track of {HIST} places holds them"))
    for name, k in (("TWO", 2), ("THREE", 3), ("FOUR", 4)):
        miss = {s: disagree(KMeans(k, s, name).run().assign, truth(name), k) for s in "ABC"}
        found = [s for s in "ABC" if miss[s] == 0]
        out.append((len(found) >= 1, f"{name}, K {k}: the {k} clumps are found from start "
                                     f"{', '.join(found)}" + "".join(f"; from {s}, {m} points are in the wrong one"
                                                                     for s, m in miss.items() if m)))
    wrong = {s: disagree(KMeans(2, s, "BANDS").run().assign, truth("BANDS"), 2) for s in "ABC"}
    out.append((min(wrong.values()) >= 20,
                f"BANDS, K 2: it cuts across the two bands from every start. Points in the wrong band: {wrong}"))
    return out


if __name__ == "__main__":
    for name in SETS:
        for k in START:
            row = []
            for s in "ABC":
                m = KMeans(k, s, name).run()
                row.append(f"{s}: {m.iters} assigns {m.sizes()} {m.shown() / 100:.2f}")
            print(f"{name:6s} K {k}  " + "   ".join(row))
    for ok, text in checks():
        print(("ok    " if ok else "FAIL  ") + text)
