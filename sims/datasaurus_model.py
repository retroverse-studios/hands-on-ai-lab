"""Datasaurus: the reference model, in whole numbers.

    python3 sims/datasaurus_model.py

Thirteen sets of 142 points whose means, spreads and correlation are the
same to one decimal place, and whose pictures are a dinosaur, a star, rings
and lines. The Datasaurus Dozen: Justin Matejka and George Fitzmaurice,
Autodesk Research, 2017, after Alberto Cairo's Datasaurus. The figures are
data/datasaurus.txt, in hundredths, as AI Toys' Datasaurus has them.

The cartridge (src/rooms/datasaurus.inc) adds the points up itself, and must
reach these numbers and this picture exactly. Everything here is a whole
number, and the working is spelled out as the 6507 does it.
"""
import math, os

N = 142
W, ROWS = 96, 55            # the scatter is the picture's rows 0 to 54
HERE = os.path.dirname(os.path.abspath(__file__))

NAMES = {"dino": "DINOSAUR", "star": "STAR", "circle": "CIRCLE", "bullseye": "BULLSEYE",
         "x_shape": "X SHAPE", "away": "AWAY", "dots": "DOTS", "h_lines": "H LINES",
         "v_lines": "V LINES", "high_lines": "HIGH LINES", "wide_lines": "WIDE LINES",
         "slant_up": "SLANT UP", "slant_down": "SLANT DOWN"}


def load():
    sets = []
    for line in open(os.path.join(HERE, "..", "data", "datasaurus.txt")):
        if line.startswith("#") or not line.strip():
            continue
        key, *v = line.split()
        v = [int(a) for a in v]
        assert len(v) == 2 * N
        sets.append((NAMES[key], list(zip(v[0::2], v[1::2]))))
    return sets


SETS = load()                # (name, [(x, y) in hundredths]), in the room's order


def screen(p):
    """Where a point is drawn: column x * 39 / 4096, and row 54 less y * 22 / 4096."""
    return (p[0] * 39) >> 12, 54 - ((p[1] * 22) >> 12)


class Stats:
    """The five numbers, each in tenths (the correlation in tenths, signed),
    worked out as the cartridge works them out."""

    def __init__(self, pts):
        sx = sum(p[0] for p in pts)                 # 24 bits
        sy = sum(p[1] for p in pts)
        sxx = sum(p[0] * p[0] for p in pts)         # 40 bits
        syy = sum(p[1] * p[1] for p in pts)
        sxy = sum(p[0] * p[1] for p in pts)
        self.sums = (sx, sy, sxx, syy, sxy)
        self.mean_x = (sx + 710) // 1420            # the mean in tenths, to the nearest
        self.mean_y = (sy + 710) // 1420
        qx = sxx - (sx * sx) // N                   # the sum of squares about the mean, in hundredths squared
        qy = syy - (sy * sy) // N
        self.q = (qx, qy)
        self.sd_x = (math.isqrt(qx // (N - 1)) + 5) // 10
        self.sd_y = (math.isqrt(qy // (N - 1)) + 5) // 10
        b = (sx * sy) // N
        c = sxy - b                                 # may be below nought
        den = math.isqrt(qx) * math.isqrt(qy)
        r = (10 * abs(c) + den // 2) // den
        self.r = -r if c < 0 else r
        self.most = max(sx * sx, sx * sy, sxx, syy, sxy, 10 * abs(c) + den // 2)

    def shown(self):
        f = lambda v: f"{v // 10}.{v % 10}"
        return (f(self.mean_x), f(self.mean_y), f(self.sd_x), f(self.sd_y),
                ("-" if self.r < 0 else " ") + f(abs(self.r)))


def picture(i):
    return {screen(p) for p in SETS[i][1]}


def text(i):
    lit = picture(i)
    return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(ROWS))


def checks():
    out = []
    shown = [Stats(pts).shown() for _, pts in SETS]
    out.append((len(set(shown)) == 1 and shown[0] == ("54.3", "47.8", "16.8", "26.9", "-0.1"),
                f"all {len(SETS)} sets show mean {shown[0][0]} and {shown[0][1]}, spread {shown[0][2]} and "
                f"{shown[0][3]}, correlation {shown[0][4]}"))
    pics = [picture(i) for i in range(len(SETS))]
    least = min(len(p) for p in pics)
    out.append((len({frozenset(p) for p in pics}) == len(SETS) and least >= 30,
                f"and {len(SETS)} different pictures, the sparsest {least} dots for its {N} points, which sit in nine heaps"))
    edge = [(min(x for x, _ in p), max(x for x, _ in p), min(y for _, y in p), max(y for _, y in p)) for p in pics]
    out.append((all(0 <= a and b < W and 0 <= c and d < ROWS for a, b, c, d in edge),
                f"every dot is in the picture: columns {min(e[0] for e in edge)} to {max(e[1] for e in edge)}, "
                f"rows {min(e[2] for e in edge)} to {max(e[3] for e in edge)}"))
    most = max(Stats(pts).most for _, pts in SETS)
    out.append((most < 1 << 48, f"the largest number met is under 2 to the {most.bit_length()}: 48 bits hold it"))
    return out


if __name__ == "__main__":
    for i, (name, pts) in enumerate(SETS):
        s = Stats(pts)
        print(f"{name:11s} " + " ".join(s.shown()) + f"   sums {s.sums[0]} {s.sums[1]}  q {s.q}")
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    print(text(0))
