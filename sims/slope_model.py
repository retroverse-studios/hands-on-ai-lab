"""Ball on a slope: the reference model.

    python3 sims/slope_model.py

From AI Toys' Gradient Descent (its SPEC.md and index.html), with its
curve: nine points (w, error) joined by Catmull-Rom pieces over w from 0 to
10, a shallow valley near 7.4 and a deep one near 2.35. The ball reads the
slope under it and steps the other way: w <- w - rate x slope x 0.16. It
never sees the other valley.

In whole numbers the 6507 does exactly:

- w is W / 2560, so a tenth is 256. The pieces start at W = 0, 2560, 5632,
  9216, 12800, 16384, 19456, 23040 and the last ends at 25600.
- In a piece, t is T / 65536: T = (U R) >> 8, U = W less the piece's start,
  R = 2^24 / its width, at most 65535, and 0 left of the curve.
- The error, times 1024: h = a3, then h = a2 + (h T) >> 16, h = a1 +
  (h T) >> 16, error = a0 + (h T) >> 16. The a's are the toy's Catmull-Rom
  coefficients times 1024, rounded.
- The slope, times 1024, the same way from e3, e2, e1: the coefficients of
  the curve's derivative, divided by the piece's width.
- A step: W less (G K) >> 16, K = rate x 0.16 x 2560 / 1024 x 65536,
  rounded, 65535 at most. Then W is kept to -0.4 to 10.4, as the toy keeps
  its ball on the screen.
- It has diverged when W is outside 0 to 25600, settled when the step moved
  it 10 or less (0.0039; the toy's "less than 0.004"), and given up at 200
  steps. Settled within 0.5 of 2.2 is the deep valley.
"""
from fractions import Fraction as F

CP = [(0, 52), (10, 74), (22, 22), (36, 48), (50, 96), (64, 66), (76, 58), (90, 78), (100, 94)]  # tenths
XB = [x * 256 for x, _ in CP]                       # 0, 2560, 5632 ... 25600
RATES = ("0.05", "0.10", "0.25", "0.50", "1.00", "1.50", "2.00", "2.50")
START_DROP = 88                                     # 8.8, the toy's
START_RATE = 4                                      # 1.00
MAX_STEPS = 200
SETTLE = 10
LO, HI = -1024, 26624                               # -0.4 and 10.4

# The picture.
PLOT_X0 = 5                                         # w = 0 is column 5
COL_W = 305                                         # W a column, for drawing the curve
CURVE_COLS = range(5, 90)                           # w 0 to 10
BOTTOM = 47                                         # error 0 is row 47
SY = 227                                            # rows = (error x 1024 x SY) >> 16: 11 is 39 rows
FOOT_ROW = 44
LABELS = "    DEEP     SHALLOW    "
WIDTH = 24


def rnd(x):
    """Nearest whole number, halves up."""
    return int((x + F(1, 2)) // 1)


def pieces():
    out = []
    for i in range(8):
        y0 = F(CP[max(0, i - 1)][1], 10)
        y1 = F(CP[i][1], 10)
        y2 = F(CP[i + 1][1], 10)
        y3 = F(CP[min(8, i + 2)][1], 10)
        h = F(CP[i + 1][0] - CP[i][0], 10)
        c1 = (y2 - y0) / 2
        c2 = (2 * y0 - 5 * y1 + 4 * y2 - y3) / 2
        c3 = (-y0 + 3 * y1 - 3 * y2 + y3) / 2
        a = [rnd(1024 * c) for c in (y1, c1, c2, c3)]
        e = [rnd(1024 * c1 / h), rnd(1024 * 2 * c2 / h), rnd(1024 * 3 * c3 / h)]
        r = min(65535, rnd(F(1 << 24, XB[i + 1] - XB[i])))
        out.append((a, e, r))
    return out


PIECES = pieces()
KS = [min(65535, rnd(F(r) * F(16, 100) * 2560 / 1024 * 65536)) for r in RATES]


def where(W):
    """The piece and T."""
    i = 0
    while i < 7 and W > XB[i + 1]:
        i += 1
    u = W - XB[i]
    if u <= 0:
        return i, 0
    return i, min(65535, (u * PIECES[i][2]) >> 8)


def error(W):
    i, t = where(W)
    a = PIECES[i][0]
    h = a[3]
    h = a[2] + ((h * t) >> 16)
    h = a[1] + ((h * t) >> 16)
    return a[0] + ((h * t) >> 16)


def slope(W):
    i, t = where(W)
    e = PIECES[i][1]
    h = e[2]
    h = e[1] + ((h * t) >> 16)
    return e[0] + ((h * t) >> 16)


def row_of(W):
    return BOTTOM - ((error(W) * SY) >> 16)


def col_of(W):
    return PLOT_X0 + ((W * 216) >> 16)


def hundredths_w(W):
    return (W * 10 + 128) >> 8


def hundredths(v):
    """An error or slope times 1024, in hundredths, to the nearest."""
    return (v * 100 + 512) >> 10


def fmt(v):
    """Hundredths as five characters: ' 8.80', '-0.40', '10.40'."""
    s = "-" if v < 0 else ""
    v = abs(v)
    return (s + str(v // 100)).rjust(2) + "." + f"{v % 100:02d}"


def curve_dots():
    dots, prev = set(), None
    for c in CURVE_COLS:
        y = row_of((c - PLOT_X0) * COL_W)
        lo, hi = y, y
        if prev is not None and prev < y:
            lo = prev + 1
        if prev is not None and prev > y:
            hi = prev - 1
        dots |= {(c, r) for r in range(lo, hi + 1)}
        prev = y
    return dots


class Room:
    def __init__(self):
        self.drop, self.rate = START_DROP, START_RATE
        self.pic = curve_dots()
        self.ball = set()
        self.place()

    def reset(self):
        self.drop, self.rate = START_DROP, START_RATE
        self.place()

    def place(self):
        """The ball dropped at the drop point: no steps, no footprints."""
        self.w = self.drop * 256
        self.steps, self.verdict, self.moved = 0, 0, None
        self.pic = {(x, y) for (x, y) in self.pic if y != FOOT_ROW}
        self.draw_ball()

    def draw_ball(self):
        self.pic -= self.ball                       # only the dots it lit
        x, y = col_of(self.w), row_of(self.w)
        cells = [(x + dx, y + dy) for dy in (-3, -2, -1) for dx in (-1, 0, 1)]
        self.ball = {c for c in cells if c not in self.pic}
        self.pic |= self.ball

    def step(self):
        """One step, if there is no verdict yet. True if it stepped."""
        if self.verdict:
            return False
        self.pic.add((col_of(self.w), FOOT_ROW))
        d = (slope(self.w) * KS[self.rate]) >> 16
        w = self.w - d
        self.steps += 1
        self.moved = d
        out = w < 0 or w > XB[8]
        self.w = max(LO, min(HI, w))
        if out:
            self.verdict = 3
        elif abs(d) <= SETTLE:
            self.verdict = 1 if abs(self.w - 22 * 256) < 5 * 256 else 2
        elif self.steps >= MAX_STEPS:
            self.verdict = 4
        self.draw_ball()
        return True

    def fire(self):
        """Fire, pressed: a step, or after a verdict the ball dropped again."""
        if self.verdict:
            self.place()
        else:
            self.step()

    def move_drop(self, d):
        self.drop = max(0, min(100, self.drop + d))
        self.place()

    def readout(self):
        return ("AT " + fmt(hundredths_w(self.w))).ljust(11) + "ERROR " + fmt(hundredths(error(self.w))) + "  "

    def counts(self):
        return f"STEP {self.steps:3d}".ljust(11) + "SLOPE " + fmt(hundredths(slope(self.w))) + "  "

    def status(self):
        return ("FIRE: STEP. HOLD: RUN", "SETTLED: DEEP VALLEY", "SETTLED: SHALLOW VALLEY",
                "DIVERGED: OFF THE EDGE", "200 STEPS: NOT SETTLING")[self.verdict].ljust(WIDTH)

    def knob(self):
        return f"STEP SIZE {RATES[self.rate]} DROP {self.drop // 10:2d}.{self.drop % 10}"


def run(drop, rate):
    r = Room()
    r.drop, r.rate = drop, RATES.index(rate)
    r.place()
    while r.step():
        pass
    return r


def checks():
    out = []
    for drop, rate, want, steps in ((88, "1.00", 2, 14), (10, "1.00", 1, 7), (5, "1.00", 3, 1),
                                    (22, "2.50", 4, 200), (88, "0.05", 2, 113)):
        r = run(drop, rate)
        good = r.verdict == want and abs(r.steps - steps) <= 2
        out.append((good, f"drop {drop / 10}, step size {rate}: {r.status().strip()} at {r.w / 2560:.2f}, "
                          f"error {error(r.w) / 1024:.2f}, {r.steps} steps (the toy: {steps})"))
    r = run(88, "1.00")
    out.append((abs(r.w / 2560 - 7.38) < 0.02 and abs(error(r.w) / 1024 - 5.75) < 0.02,
                f"the shallow valley: {r.w / 2560:.3f}, error {error(r.w) / 1024:.3f} (the toy: 7.38, 5.75)"))
    r = run(10, "1.00")
    out.append((abs(r.w / 2560 - 2.35) < 0.02 and abs(error(r.w) / 1024 - 2.13) < 0.02,
                f"the deep valley: {r.w / 2560:.3f}, error {error(r.w) / 1024:.3f} (the toy: 2.35, 2.13)"))
    big = 0
    for i, (a, e, _) in enumerate(PIECES):
        for t in range(0, 65536, 97):
            for c in (a, e):
                h = c[-1]
                for k in range(len(c) - 2, -1, -1):
                    h = c[k] + ((h * t) >> 16)
                    big = max(big, abs(h))
    out.append((big < 32768, f"every number in the sums fits in 16 bits: the largest {big}"))
    far = max(abs(W - ((slope(W) * k) >> 16)) for W in range(0, XB[8] + 1, 7) for k in KS)
    out.append((far < 32768, f"and every step's W: the farthest {far}"))
    worst = max(abs(slope(W)) for W in range(0, XB[8] + 1, 7))
    out.append((worst < 10 * 1024, f"the steepest slope, {worst / 1024:.2f}, prints in five characters"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
    print(PIECES, KS)
