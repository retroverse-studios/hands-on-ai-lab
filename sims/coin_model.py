"""Biased coin: the reference model.

    python3 sims/coin_model.py [preview.png]

A coin with a bias you set is tossed. Two believers watch the same tosses.
OPEN starts with no idea: every bias as likely as any other. SURE starts
sure the coin is fair, as sure as if it had already seen N tosses come up
half heads. Each one's belief about the bias is a curve over 0 to 1, and
every toss reshapes both by Bayes' rule. With few tosses they disagree;
with enough, the evidence wins and they agree.

In whole numbers the 6507 does exactly:

- Column x (0-95) stands for the bias p = (x + 0.5) / 96. L1[x] is
  -ln(p) x 4096 and L2[x] is -ln(1 - p) x 4096, rounded: 0 to 21,555.
- A belief after h heads and t tails, from a prior worth a heads and a
  tails, is the Beta curve p^(h+a) (1-p)^(t+a). Its "badness" at column x,
  E = (h + a) L1[x] + (t + a) L2[x], fits 24 bits: each count is at most
  250, a byte, so each product is one of the kit's multiplies. OPEN has
  a = 0, SURE a = N / 2.
- The curve's height at x is HT[(E - Emin) >> 7], 44 at the top and 0
  past 6 natural logs down. Emin is the smallest E: it is at one of the three
  columns round 96 (h + a) / (h + t + 2a), worked out with one division.
- Its best guess is the mean, (h + a + 1) / (h + t + 2a + 2), to two
  places.
- A toss: a 16-bit Galois shift register, stepped once; heads if its low
  byte is below the coin's TH.
"""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "kit", "tools"))
import make_font                                    # noqa: E402

W = 96
TOP, BASE = 3, 47                                   # the curves: height 44 at row 3, 0 at row 47
AXIS = 49
HMAX = 44
L1 = [round(-math.log((x + 0.5) / W) * 4096) for x in range(W)]
L2 = [round(-math.log(1 - (x + 0.5) / W) * 4096) for x in range(W)]
HT = [round(HMAX * math.exp(-d / 32)) for d in range(192)]
SURES = (2, 4, 10, 20, 50, 100)                     # SURE's prior, in tosses
START_SURE = 4                                      # 50
START_COIN = 14                                     # 0.70, in twentieths
TH = [round(256 * c / 20) for c in range(21)]       # heads if the low byte is below this
SEED = 163                                          # 7 heads in the first 10 at 0.70, and 140 in 200
MAXN = 200
HELD = 20                                           # tosses a step while fire is held
WIDTH = 24
HELP = ["      BIASED COIN       ", "", "TWO WATCH THE SAME COIN.", "OPEN HAS NO IDEA. SURE  ",
        "IS SURE IT IS FAIR. EACH", "TOSS BENDS BOTH CURVES. ", "FIRE: TOSS. HELD: MANY. ",
        "LEFT, RIGHT: THE COIN.  ", "UP, DOWN: HOW SURE.     ", "FIRE TO START           "]
assert all(len(t) <= 24 for t in HELP)


def lfsr_step(v):
    return (v >> 1) ^ (0xB400 if v & 1 else 0)


def energy(x, hh, tt):
    return hh * L1[x] + tt * L2[x]


def mode_cols(hh, tt):
    if hh + tt == 0:
        return [0]
    q = 96 * hh // (hh + tt)
    return [c for c in (q - 1, q, q + 1) if 0 <= c < W]


def emin(hh, tt):
    return min(energy(x, hh, tt) for x in mode_cols(hh, tt))


def heights(hh, tt):
    m = emin(hh, tt)
    return [HT[d] if (d := (energy(x, hh, tt) - m) >> 7) < 192 else 0 for x in range(W)]


def span(prev, y):
    """Column x's dots: row y, and the rows between it and the column
    before's row, prev."""
    lo, hi = y, y
    if prev is not None and prev < y:
        lo = prev + 1
    if prev is not None and prev > y:
        hi = prev - 1
    return range(lo, hi + 1)


def mean100(hh, tt):
    """The mean, (hh + 1) / (hh + tt + 2), in hundredths to the nearest."""
    den = hh + tt + 2
    return ((hh + 1) * 200 + den) // (2 * den)


def fmt(m):
    return f"{m // 100}.{m % 100:02d}"


class Room:
    def __init__(self):
        self.coin, self.sure = START_COIN, START_SURE
        self.reset()

    def reset(self):
        self.n = self.h = 0
        self.lfsr = SEED

    def toss(self, k=1):
        for _ in range(k):
            if self.n >= MAXN:
                return
            self.lfsr = lfsr_step(self.lfsr)
            self.h += (self.lfsr & 0xFF) < TH[self.coin]
            self.n += 1

    def move_coin(self, d):
        self.coin = max(1, min(19, self.coin + d))
        self.n = self.h = 0

    def beliefs(self):
        """(hh, tt) for OPEN and SURE."""
        a = SURES[self.sure] // 2
        t = self.n - self.h
        return (self.h, t), (self.h + a, t + a)

    def picture(self):
        pic = set()
        (oh, ot), (sh, st) = self.beliefs()
        prev = None
        for x, hgt in enumerate(heights(oh, ot)):   # OPEN: a line
            y = BASE - hgt
            pic |= {(x, r) for r in span(prev, y)}
            prev = y
        prev = None
        for x, hgt in enumerate(heights(sh, st)):   # SURE: dashed, the even columns' spans
            y = BASE - hgt
            if x % 2 == 0:
                pic |= {(x, r) for r in span(prev, y)}
            prev = y
        pic |= {(x, AXIS) for x in range(W)}
        pic |= {(x, AXIS + 1) for x in (0, 24, 48, 72, 95)}
        cx = self.coin * W // 20
        cx = min(W - 1, cx)
        pic |= {(cx, 52), (cx - 1, 53), (cx, 53), (cx + 1, 53), (cx, 54)}
        return {(x, y) for (x, y) in pic if 0 <= x < W}

    def lines(self):
        (oh, ot), (sh, st) = self.beliefs()
        return {56: f"OPEN {fmt(mean100(oh, ot))}     SURE {fmt(mean100(sh, st))}".ljust(WIDTH),
                64: f"TOSSES {self.n:3d}  HEADS {self.h:3d}".ljust(WIDTH),
                72: f"COIN {fmt(self.coin * 5)}  SURE AS {SURES[self.sure]:3d}".ljust(WIDTH)}


def checks():
    out = []
    r = Room()
    r.toss(10)
    out.append((r.h == 7, f"the coin at 0.70: 7 heads in the first 10 tosses, here {r.h}"))
    m10 = r.lines()[56]
    r.toss(190)
    out.append((abs(r.h / r.n - 0.7) < 0.05, f"after 200 tosses {r.h} heads: {r.lines()[56].strip()} (after 10: {m10.strip()})"))
    top = MAXN + SURES[-1] // 2
    worst = max(energy(x, hh, tt) for x in range(W) for hh, tt in ((top, top),))
    out.append((worst < 1 << 24 and top < 256, f"every count fits a byte ({top}) and every E 24 bits: the largest {worst}"))
    bad = []
    for hh in range(0, top + 1):
        for tt in range(0, top + 1):
            m = min(energy(x, hh, tt) for x in range(W))
            if m != emin(hh, tt):
                bad.append((hh, tt))
    out.append((not bad, f"the lowest E is always at one of the three columns round the mean: {len(bad)} not, {bad[:3]}"))
    out.append((max(L1 + L2) < 32768, f"L1 and L2 fit the multiply's signed 16 bits: the largest {max(L1 + L2)}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
