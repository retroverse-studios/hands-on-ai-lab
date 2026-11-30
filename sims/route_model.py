"""Every town: the reference model, in whole numbers.

    python3 sims/route_model.py

The travelling salesman: towns on the screen, and a route that visits each
once and comes home. There are far too many routes to try them all, so the
console improves one route by small changes instead. A change takes two
roads out of the route and puts two back, the other way round: it reverses
a stretch of the route. That is "2-opt". Two ways to choose changes:

  UNTANGLE   look at every change in turn, and make any that shortens the
             route. It stops when none does. A route with roads that cross
             can always be shortened this way, so the result never crosses
             itself; but it can be stuck short of the best.
  COOLING    try changes at random, and make one that lengthens the route
             now and then, less often as it cools (simulated annealing).
             Then untangle. It gets stuck less.

The cartridge (src/rooms/route.inc) must match this change for change.
"""
import math

W, H = 96, 64
TOWNS = (8, 12, 16)             # the TOWNS knob
SEED = 0x2600                   # the dice, as Nearly English's
GAP = 6                         # towns at least this far apart, across or down
EDGE = 2                        # and this far from the picture's edge, for their marks

# e^-(i/16), 0 to 255, out of 256: the chance of making a change that
# lengthens the route, by how much, as COOLING sees it.
EXP = [min(255, round(256 * math.exp(-i / 16))) for i in range(256)]
# COOLING's stages: how sharply a longer route is turned down. A change that
# lengthens the route by d dots is made with chance EXP[d * K / 4]: at K = 1
# about e^-(d/64), at K = 64 about e^-d. TRIES changes at each stage.
COOL = (8, 10, 12, 16, 20, 24, 32, 48, 64)
TRIES = 256


CUR_MIN, CUR_MAX = (EDGE, EDGE), (W - 1 - EDGE, H - 1 - EDGE)   # where a town can be put


def routes(n):
    """How many different routes through n towns: (n - 1)! / 2."""
    return math.factorial(n - 1) // 2


def isqrt_round(s):
    """The square root of s, rounded to the nearest whole number."""
    r = math.isqrt(s)
    return r + 1 if s - r * r > r else r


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

    def below(self, n):
        """A whole number from 0 to n - 1: a roll times n, over 256."""
        return (self.roll() * n) >> 8


def make_towns(n, dice):
    """n towns at random, each at least GAP from the others across or down."""
    towns = []
    while len(towns) < n:
        x = EDGE + dice.below(W - 2 * EDGE)
        y = EDGE + dice.below(H - 2 * EDGE)
        if all(abs(x - a) >= GAP or abs(y - b) >= GAP for a, b in towns):
            towns.append((x, y))
    return towns


def distances(towns):
    """Every pair's distance in dots, rounded: a table of 16 by 16."""
    return [[isqrt_round((ax - bx) ** 2 + (ay - by) ** 2) for bx, by in towns] for ax, ay in towns]


def line(p0, p1):
    """The dots of a straight line from p0 to p1, both ends included, as the
    cartridge steps them (Bresenham, the error starting at half the longer
    side), the same as the K-means room's."""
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


def road(p, q):
    """A road's dots. Always drawn from its left end (or its top, if
    straight down), so that undrawing it takes away exactly what drawing it
    put there."""
    return line(*sorted((p, q)))


def mark(p):
    """A town: a square of three by three dots."""
    x, y = p
    return [(x + a, y + b) for b in (-1, 0, 1) for a in (-1, 0, 1)]


def picture(towns, route):
    """What the screen shows once the drawing has caught up: every road of
    the route, and every town."""
    n = len(route)
    out = set()
    for k in range(n):
        out.update(road(towns[route[k]], towns[route[(k + 1) % n]]))
    for t in towns:
        out.update(mark(t))
    return out


def nearest(towns, x, y):
    """The town nearest (x, y), across plus down; the first of a tie."""
    return min(range(len(towns)), key=lambda k: (abs(towns[k][0] - x) + abs(towns[k][1] - y), k))


def length(route, d):
    return sum(d[route[k]][route[(k + 1) % len(route)]] for k in range(len(route)))


def crosses(route, towns):
    """How many pairs of roads cross each other. Untangling should leave none: checked, not assumed."""
    def side(p, q, r):
        v = (q[0] - p[0]) * (r[1] - p[1]) - (q[1] - p[1]) * (r[0] - p[0])
        return (v > 0) - (v < 0)
    n, out = len(route), 0
    roads = [(towns[route[k]], towns[route[(k + 1) % n]]) for k in range(n)]
    for i in range(n):
        for j in range(i + 2, n):
            if i == 0 and j == n - 1:
                continue
            (a, b), (c, e) = roads[i], roads[j]
            if side(a, b, c) * side(a, b, e) < 0 and side(c, e, a) * side(c, e, b) < 0:
                out += 1
    return out


def gain(route, d, i, j):
    """Reversing route[i+1 .. j]: roads a-b and c-e out, a-c and b-e in.
    -> how much longer the route gets (below nought: shorter)."""
    n = len(route)
    a, b, c, e = route[i], route[i + 1], route[j], route[(j + 1) % n]
    return d[a][c] + d[b][e] - d[a][b] - d[c][e]


def reverse(route, i, j):
    route[i + 1:j + 1] = route[i + 1:j + 1][::-1]


class Search:
    """One search, a try at a time, as the room does it."""

    def __init__(self, towns, cooling, dice):
        self.towns, self.cooling, self.dice = list(towns), cooling, dice
        self.d = distances(towns)
        self.n = len(towns)
        self.route = list(range(self.n))         # the towns in the order they were made: at random
        self.length = length(self.route, self.d)
        self.tried = 0
        self.made = 0
        self.stage = 0 if cooling else len(COOL)  # COOLING's stage; len(COOL): untangling
        self.left = TRIES
        self.i, self.j = 0, 2                    # UNTANGLE's place in its sweep
        self.quiet = 0                           # tries since the last change, untangling
        self.done = False

    def moved(self, k, x, y):
        """Town k is put at (x, y): its distances again, the route's length
        again, and the search untangles from where it is."""
        self.towns[k] = (x, y)
        self.d = distances(self.towns)
        self.length = length(self.route, self.d)
        self.stage = len(COOL)
        self.i, self.j, self.quiet, self.done = 0, 2, 0, False

    def pairs(self):
        return self.n * (self.n - 3) // 2

    def step(self):
        """One try. -> (i, j) if a change was made, else None."""
        if self.done:
            return None
        self.tried += 1
        if self.stage < len(COOL):
            n = self.n
            i = self.dice.below(n - 1)               # 0 to n - 2
            j = self.dice.below(n - 3) + 2           # 2 to n - 2 more on...
            j = i + j
            if j >= n:
                j -= n
                i, j = j, i                          # ...going round: the same change, the other way about
            ok = j - i >= 2 and not (i == 0 and j == n - 1)
            made = None
            if ok:
                g = gain(self.route, self.d, i, j)
                k = COOL[self.stage]
                if g < 0 or self.dice.roll() < EXP[min(255, (g * k) >> 2)]:
                    reverse(self.route, i, j)
                    self.length += g
                    self.made += 1
                    made = (i, j)
            self.left -= 1
            if self.left == 0:
                self.stage += 1
                self.left = TRIES
            return made
        # untangling: every pair in turn, round and round, until a whole sweep changes nothing
        i, j = self.i, self.j
        g = gain(self.route, self.d, i, j)
        made = None
        if g < 0:
            reverse(self.route, i, j)
            self.length += g
            self.made += 1
            self.quiet = 0
            made = (i, j)
        else:
            self.quiet += 1
            if self.quiet == self.pairs():
                self.done = True
        self.j += 1
        if self.j == self.n - (1 if self.i == 0 else 0):
            self.i += 1
            self.j = self.i + 2
            if self.i == self.n - 2:
                self.i, self.j = 0, 2
        return made

    def run(self):
        while not self.done:
            self.step()
        return self


def best(towns):
    """The shortest route, by trying them all: for 8 towns only (2,520)."""
    import itertools
    d, n = distances(towns), len(towns)
    return min(length((0,) + p, d) for p in itertools.permutations(range(1, n)) if p[0] < p[-1])


def checks():
    out = []
    out.append(([routes(n) for n in TOWNS] == [2520, 19958400, 653837184000],
                f"routes: {', '.join(f'{n} towns {routes(n):,}' for n in TOWNS)}"))
    dice = Dice()
    for n in TOWNS:
        t = make_towns(n, dice)
        for cooling in (False, True):
            s = Search(t, cooling, Dice(0x1234)).run()
            out.append((crosses(s.route, t) == 0,
                        f"{n} towns, {'COOLING' if cooling else 'UNTANGLE'}: length {length(list(range(n)), s.d)} to {s.length}, "
                        f"{s.tried:,} tries, {s.made} changes, and no roads cross"))
    # Untangling against cooling, and against the best, over 40 sets of 8 towns.
    dice = Dice()
    stuck = better = 0
    for _ in range(40):
        t = make_towns(8, dice)
        b = best(t)
        u = Search(t, False, Dice(dice.rng)).run().length
        c = Search(t, True, Dice(dice.rng)).run().length
        stuck += u > b
        better += c < u
    out.append((stuck > 0, f"8 towns, 40 sets: untangling stops short of the best in {stuck}; cooling beats it in {better}"))
    for n in (12, 16):
        dice = Dice()
        u = c = won = lost = 0
        for _ in range(60):
            t = make_towns(n, dice)
            a = Search(t, False, Dice(dice.rng)).run().length
            b = Search(t, True, Dice(dice.rng)).run().length
            u, c, won, lost = u + a, c + b, won + (b < a), lost + (b > a)
        out.append((c < u, f"{n} towns, 60 sets: untangling {u / 60:.1f} on average, cooling {c / 60:.1f}; "
                           f"cooling shorter in {won}, longer in {lost}"))
    t = make_towns(12, Dice())
    s = Search(t, False, Dice(0x1234)).run()
    pic = picture(s.towns, s.route)
    out.append((len(pic) > 200 and all(0 <= x < W and 0 <= y < H for x, y in pic), f"12 towns' picture: {len(pic)} dots"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
