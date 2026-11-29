"""The reference model of the K-Means Stepper room. docs/rooms/k-means-stepper.md
says it in words; the 6507 code in src/rooms/kmeans.inc must match it.

    python3 sims/kmeans_model.py        every K and start, and the checks of the room's moment

The 60 points and the starts are the AI Toys K-Means Stepper's own
(ai-toys/k-means-stepper): the same generator, seed and order, so a class
that played the web toy meets the same data here. The toy works in decimals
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
POINTS = [(to_unit(x), to_unit(y)) for x, y in toy_points()]
START = {k: {s: [(to_unit(x), to_unit(y)) for x, y in c] for s, c in d.items()} for k, d in STARTS.items()}


def root(d):
    """The square root of d, to the nearest whole number: the root of 4d,
    rounded down, plus one, halved. The cartridge does the same."""
    return (math.isqrt(4 * d) + 1) >> 1


def screen(m):
    """Where a place is drawn: (column 0-94, row 0-63)."""
    return (m[0] * 3) >> 3, m[1] >> 2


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


class KMeans:
    def __init__(self, k=3, start="A", points=POINTS):
        self.k, self.start, self.points = k, start, points
        self.cents = list(START[k][start])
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
            self.moved = 60 if old is None else sum(a != b for a, b in zip(old, new))
            if old is not None and self.moved == 0:
                self.converged = True
            else:
                self.phase = "move"
        else:
            for i in range(self.k):
                mine = [p for p, a in zip(self.points, self.assign) if a == i]
                if mine:                    # a centre with no points stays where it is
                    self.cents[i] = (sum(p[0] for p in mine) // len(mine), sum(p[1] for p in mine) // len(mine))
            self.phase = "assign"

    def run(self):
        while not self.converged:
            self.step()
        return self

    def picture(self):
        """The dots lit on screen: the points, each centre's mark, and after
        an assign a spoke from every point to its centre."""
        lit = {screen(p) for p in self.points}
        if self.phase == "move" or self.converged:
            for p, a in zip(self.points, self.assign):
                lit.update(line(screen(p), screen(self.cents[a])))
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


def checks():
    out = []
    a, b = KMeans(3, "A").run(), KMeans(3, "B").run()
    out.append((sorted(a.sizes()) == [12, 20, 28] and sorted(b.sizes()) == [12, 18, 30],
                f"K 3: start A converges to groups of {sorted(a.sizes())}, start B to {sorted(b.sizes())}"))
    d = disagree(a.assign, b.assign, 3)
    out.append((d == 10, f"both converged, and they disagree on {d} of 60 points"))
    out.append((a.shown() != b.shown(),
                f"distance {a.shown() / 100:.2f} from A and {b.shown() / 100:.2f} from B (the toy: 6.18 and 6.26)"))
    empty = [(k, s) for k in START for s in "ABC" if 0 in KMeans(k, s).run().sizes()]
    slow = max(KMeans(k, s).run().iters for k in START for s in "ABC")
    out.append((not empty and slow <= 10, f"all 12 K and start pairs converge with no empty group, in at most {slow} assigns"))
    return out


if __name__ == "__main__":
    for k in START:
        for s in "ABC":
            m = KMeans(k, s).run()
            print(f"K {k} start {s}: {m.iters} assigns, groups {m.sizes()}, distance {m.shown() / 100:.2f}")
    for ok, text in checks():
        print(("ok    " if ok else "FAIL  ") + text)
