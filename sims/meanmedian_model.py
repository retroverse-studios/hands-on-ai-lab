"""Mean vs median: the reference model, in whole numbers.

    python3 sims/meanmedian_model.py

Twenty wages and the owner's, in thousands of dollars. The mean is the total
shared equally; the median is the middle person's. Raise the owner's pay and
the mean walks past every wage in the building while the median stays where
it was. From AI Toys' Mean vs Median, with its twenty wages.

The cartridge (src/rooms/meanmedian.inc) must match this number for number
and dot for dot.
"""

STAFF = [38, 42, 45, 47, 50, 52, 55, 58, 60, 62, 65, 68, 72, 78, 85, 92, 105, 118, 135, 160]
N = len(STAFF) + 1          # and the owner
LO, HI, START = 40, 2000, 260
STEP = 5                    # a push of the stick. Held, it becomes 25 and then 100
W, H = 96, 55               # the picture is rows 0 to 54
NEAR, WIDE = 0, 1           # the two axes: 0 to 200, and 0 to 2,000
ROW_STAFF, ROW_OWNER = 46, 50
LINE_TOP, MEDIAN_END, MEAN_END = 8, 46, 52


def col(v, axis):
    """The column a wage is drawn in, or None if it is off the right of the picture."""
    if axis == WIDE:
        return (v * 3) >> 6
    return (v * 123) >> 8 if v < 200 else None


class Pay:
    def __init__(self, owner=START, axis=NEAR):
        self.owner, self.axis = owner, axis

    @property
    def total(self):
        return sum(STAFF) + self.owner

    @property
    def mean(self):
        """To the nearest thousand."""
        return (self.total + N // 2) // N

    @property
    def median(self):
        """The eleventh of the 21 in order. below is how many wages are under the owner's."""
        below = sum(1 for s in STAFF if s < self.owner)
        mid = N // 2                                    # ten are below the middle one
        return STAFF[mid] if below > mid else self.owner if below == mid else STAFF[mid - 1]

    @property
    def above(self):
        """How many of the 21 are paid more than the mean, the mean taken exactly."""
        return sum(1 for p in STAFF + [self.owner] if p * N > self.total)

    def picture(self):
        lit = set()
        prev, h = None, 0
        for s in STAFF:                                 # the staff: a mark three dots tall each, heaped
            c = col(s, self.axis)                       # where they share a column
            h = h + 1 if c == prev else 0
            prev = c
            lit |= {(c, ROW_STAFF - 4 * h - k) for k in range(3)}
        c = col(self.owner, self.axis)
        if c is None:                                   # the owner is off the picture: an arrow at its edge
            lit |= {(93, 48), (94, 49), (95, 50), (94, 51), (93, 52)}
        else:                                           # or a box, kept inside the picture
            c = max(1, min(W - 2, c))
            lit |= {(c + dx, ROW_OWNER + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1) if dx or dy}
        cm = col(self.median, self.axis)
        lit |= {(cm, r) for r in range(LINE_TOP, MEDIAN_END + 1)}           # the median: a solid line
        ca = col(self.mean, self.axis)
        lit |= {(ca, r) for r in range(LINE_TOP, MEAN_END + 1, 2)}          # the mean: a dotted one
        return lit

    def text(self):
        lit = self.picture()
        return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(H))


def checks():
    out = []
    rows = [(40, 73, 62, 7), (260, 83, 65, 7), (500, 95, 65, 5), (1000, 118, 65, 3), (2000, 166, 65, 1)]
    got = [(o, Pay(o).mean, Pay(o).median, Pay(o).above) for o, *_ in rows]
    out.append((got == rows, "the toy's table, owner's pay to mean, median and how many are above the mean: "
                + "; ".join(f"{o}: {m}, {d}, {a}" for o, m, d, a in got)))
    first = next(o for o in range(LO, HI + 1, STEP) if Pay(o).above == 1)
    out.append((first == 1875, f"from {first} the mean is past every wage in the building: only the owner is above it"))
    meds = sorted({Pay(o).median for o in range(LO, HI + 1, STEP)})
    out.append((meds == [62, 65], f"over the owner's whole range the median is only ever {meds[0]} or {meds[1]}"))
    cols = [col(Pay(o).mean, NEAR) for o in (LO, START, HI)]
    out.append((cols[2] > col(STAFF[-1], NEAR) and all(0 <= c < W for c in cols),
                f"on the near axis the mean's line moves from column {cols[1]} to {cols[2]}, past the top wage's {col(STAFF[-1], NEAR)}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    print(Pay(2000, NEAR).text())
    print(Pay(2000, WIDE).text())
