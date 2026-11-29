"""Best fit: the reference model, in whole numbers.

    python3 sims/bestfit_model.py

Eighteen points, hours studied against score, and a line the player sets by
its two ends. For every point the line misses, a square: its side is how far
the line is from the point. The line of best fit is, by definition, the one
whose squares have the least total area. From AI Toys' Best Fit, with its
points.

The cartridge (src/rooms/bestfit.inc) must match this number for number and
dot for dot. It works the machine's line out for itself, by the same sums.
"""

# (hours, score), as the toy has them. Across, the room works in half hours.
TOY = [(1, 42), (1.5, 45), (2, 48), (2.5, 44), (3, 52), (3.5, 55), (4, 50), (4.5, 58), (5, 60),
       (5.5, 57), (6, 63), (6.5, 66), (7, 62), (7.5, 70), (8, 68), (8.5, 74), (9, 72), (9.5, 78)]
POINTS = [(int(h * 2), y) for h, y in TOY]
N = len(POINTS)
SPAN = 20                   # the line's ends are at 0 and at 20 half hours
LO, HI = 30, 90             # an end's range, in score
START = (59, 59)            # the room opens on a level line at the mean score
W, H = 96, 64


def col(h):
    """The column of h half hours."""
    return 3 + ((h * 9) >> 1)


def row(y):
    """The row of a score: one row a point of score."""
    return 92 - y


def line(p0, p1):
    """The dots of a straight line from p0 to p1, both ends included, as
    the cartridge steps them (Bresenham, the error starting at half the
    longer side). The K-Means Stepper's tracks are drawn the same way."""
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


class Machine:
    """The line of best fit, by the closed form, in whole numbers. Every
    division rounds to the nearest."""

    def __init__(self, pts=POINTS):
        n = len(pts)
        sh = sum(h for h, _ in pts)
        sy = sum(y for _, y in pts)
        shh = sum(h * h for h, _ in pts)
        shy = sum(h * y for h, y in pts)
        self.sums = (sh, sy, shh, shy)
        sxx = n * shh - sh * sh             # n times the sum of squares about the mean, across
        sxy = n * shy - sh * sy
        self.s = (sxx, sxy)
        ns = n * sxx
        half = ns >> 1
        a0 = sy * sxx - sxy * sh
        self.left = (a0 + half) // ns                            # its height at 0
        self.right = (a0 + SPAN * n * sxy + half) // ns          # and at 20 half hours

    @property
    def area(self):
        """Its squares' total area, added up as the player's line's are."""
        return BestFit(self.left, self.right).area()


MACHINE = Machine()


class BestFit:
    def __init__(self, left=START[0], right=START[1], show=False, squares=True):
        self.left, self.right, self.show, self.squares = left, right, show, squares

    def miss(self, p):
        """How far the point is above the line, in twentieths of a point of score."""
        h, y = p
        return SPAN * y - SPAN * self.left - (self.right - self.left) * h

    def total(self):
        return sum(self.miss(p) ** 2 for p in POINTS)

    def area(self):
        """The squares' total area, in points of score squared, to the nearest."""
        return (self.total() + 200) // 400

    def side(self, p):
        """A point's square: its side in dots, to the nearest."""
        return (abs(self.miss(p)) + 10) // 20

    def square(self, p):
        """The dots of a point's square. One upright edge runs from the point
        to the line; the square lies to the right of it, or to the left if
        it would leave the picture."""
        s = self.side(p)
        if s == 0:
            return []
        x0, y0 = col(p[0]), row(p[1])
        y1 = y0 + s if self.miss(p) > 0 else y0 - s      # the line is below a point that is above it
        x1 = x0 + s if x0 + s < W else x0 - s
        xa, xb, ya, yb = min(x0, x1), max(x0, x1), min(y0, y1), max(y0, y1)
        dots = [(x, y) for x in range(xa, xb + 1) for y in (ya, yb)]
        dots += [(x, y) for y in range(ya, yb + 1) for x in (xa, xb)]
        return [(x, y) for x, y in dots if 0 <= x < W and 0 <= y < H]

    @staticmethod
    def mark(p):
        x, y = col(p[0]), row(p[1])
        return [(x, y), (x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)]

    def picture(self):
        lit = {d for p in POINTS for d in self.mark(p)}
        lit.update(line((col(0), row(self.left)), (col(SPAN), row(self.right))))
        if self.show:
            lit.update(line((col(0), row(MACHINE.left)), (col(SPAN), row(MACHINE.right)))[::2])
        if self.squares:
            for p in POINTS:
                lit.update(self.square(p))
        return lit

    def text(self):
        lit = self.picture()
        return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(H))


def checks():
    out = []
    m = MACHINE
    out.append((m.area == 108 and (m.left, m.right) == (38, 78),
                f"the machine's line runs from {m.left} to {m.right}, and its squares come to {m.area}"))
    flat = BestFit(59, 59)
    out.append((flat.area() == 2014, f"a level line at the mean score, 59: {flat.area()}, "
                                     f"{flat.area() / m.area:.0f} times as much"))
    best = min((BestFit(a, b).area(), a, b) for a in range(LO, HI + 1) for b in range(LO, HI + 1))
    out.append((best == (m.area, m.left, m.right),
                f"of the {(HI - LO + 1) ** 2} lines the player can set, the least is {best[0]}, at {best[1]} and {best[2]}: "
                f"the machine's, so it can be matched and not beaten"))
    worst = max(BestFit(a, b).total() for a in (LO, HI) for b in (LO, HI))
    out.append((worst < 1 << 32 and max(abs(BestFit(a, b).miss(p)) for a in (LO, HI) for b in (LO, HI) for p in POINTS) < 32768,
                f"the largest total met is {worst}: 32 bits hold it"))
    return out


if __name__ == "__main__":
    print("sums", MACHINE.sums, "then", MACHINE.s)
    for a, b in ((59, 59), (40, 80), (38, 78)):
        print(f"ends {a}, {b}: area {BestFit(a, b).area()}")
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    print(BestFit(59, 59).text())
