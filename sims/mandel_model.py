"""Mandelbrot: the reference model, in whole numbers.

    python3 sims/mandel_model.py

The Mandelbrot set, a dot at a time, in 16-bit numbers with 12 bits after
the point. No floating point anywhere. And two shortcuts, each a knob, that
give the same picture for less work: KNOWN, which recognises the set's two
big shapes without iterating, and MIRROR, which works out half the picture
and copies it. The room counts its multiplies so the saving can be seen.

The cartridge (src/rooms/mandel.inc) must match this dot for dot and
multiply for multiply.
"""

ONE = 4096                  # 1.0
W, H = 96, 64
LIMITS = (8, 16, 32)        # the LIMIT knob: the most times a dot is tried

# The views: name, the column 0 dot's real part, the row 0 dot's imaginary
# part, and the step a dot across and a row down, all in 4096ths. A dot is
# a little taller than it is wide, so a row's step is about 1.16 times a column's.
# A view whose rows mirror about the real axis has row 0 at -(63 * step / 2).
VIEWS = (
    ("WHOLE", -9216, -4662, 128, 148),
    ("SEAHORSE", -3712, -1218, 12, 14),
    ("ELEPHANT", 928, -448, 8, 10),
    ("MINI", -7456, -315, 6, 10),
)


def zoom(place, col, row):
    """The view twice as close, centred on the dot at column col, row row of
    the picture (worked out as at high detail). The new step across is half
    the old; the step down is 37/32 of it, rounded, so a dot keeps the usual
    shape. At a step of 1, the smallest a 4096th allows, it gets no closer and
    only moves to the dot. -> the new (x0, y0, step across, step down)."""
    x0, y0, sx, sy = place
    if sx > 1:
        sx2 = sx >> 1
        sy2 = (sx2 * 37 + 16) >> 5
    else:
        sx2, sy2 = sx, sy
    cx, cy = x0 + col * sx, y0 + row * sy
    return (cx - 48 * sx2, cy - 32 * sy2, sx2, sy2)


def depth(place):
    """How many times WHOLE's step across has been halved: 0 to 7."""
    return {128: 0, 64: 1, 32: 2, 16: 3, 8: 4, 4: 5, 2: 6, 1: 7}.get(place[2], 0)


def mul(a, b):
    """a times b, both in 4096ths and under 4 in size: the sizes multiplied,
    the low 12 bits dropped, and the sign put back. As the 6507 does it."""
    p = (abs(a) * abs(b)) >> 12
    return -p if (a < 0) != (b < 0) else p


class Count:
    def __init__(self):
        self.mults = 0


def known(cx, cy, count):
    """Is the dot inside the heart or the circle to its left, for certain?
    Two multiplies for the circle and two more for the heart, or none for a
    dot nowhere near them."""
    if not (-5120 <= cx < 1536 and -2816 <= cy < 2816):
        return False
    count.mults += 2
    y2 = mul(cy, cy)
    xb = cx + ONE
    if mul(xb, xb) + y2 < 250:                      # the circle: (x + 1)^2 + y^2 < 1/16, with a little to spare
        return True
    count.mults += 2
    xq = cx - ONE // 4
    q = mul(xq, xq) + y2
    return mul(q, q + xq) < (y2 >> 2) - 4           # the heart, the same


def tries(cx, cy, limit, count):
    """How many times the dot is squared and added to before it gets away:
    limit if it never does. Three multiplies a time."""
    x, y = cx, cy
    for n in range(limit):
        if not (-16128 <= x < 4 * ONE and -16128 <= y < 4 * ONE):
            return n                                # too big to square: it has got away
        count.mults += 2
        x2, y2 = mul(x, x), mul(y, y)
        if x2 + y2 > 4 * ONE:
            return n
        count.mults += 1
        y = 2 * mul(x, y) + cy                      # (not by way of (x + y) squared: that rounds differently
        x = x2 - y2 + cx                            # above the middle line and below it, and MIRROR would show)
    return limit


class Mandel:
    def __init__(self, view=0, limit=1, use_known=False, mirror=False, bands=False, fine=False, place=None):
        self.view, self.limit, self.use_known, self.mirror, self.bands = view, limit, use_known, mirror, bands
        self.place = place or VIEWS[view][1:]     # (x0, y0, step across, step down): a view, or a zoom
        self.fine = fine                # False: ROUGH, a block of four dots at a time
        self.count = Count()
        self.lit = set()
        self.row = self.col = 0
        self.done = False

    @property
    def mirrored(self):
        """MIRROR is used only where the view's top and bottom halves are the same."""
        _, y0, _, sy = self.place
        return self.mirror and 2 * y0 == -63 * sy

    def dot(self):
        """Work out the next dot, or the next block of four, and draw it.
        -> False when the picture is done. A block is worked out at its middle."""
        if self.done:
            return False
        x0, y0, sx, sy = self.place
        size = 1 if self.fine else 2
        cx, cy = x0 + self.col * sx, y0 + self.row * sy
        if not self.fine:
            cx, cy = cx + sx // 2, cy + sy // 2
        limit = LIMITS[self.limit]
        if self.use_known and known(cx, cy, self.count):
            n = limit
        else:
            n = tries(cx, cy, limit, self.count)
        on = (n < limit and n % 2 == 1) if self.bands else n == limit
        if on:
            for dx in range(size):
                for dy in range(size):
                    self.lit.add((self.col + dx, self.row + dy))
                    if self.mirrored:
                        self.lit.add((self.col + dx, H - 1 - self.row - dy))
        self.col += size
        if self.col == W:
            self.col = 0
            self.row += size
            if self.row == (H // 2 if self.mirrored else H):
                self.done = True
        return True

    def run(self):
        while self.dot():
            pass
        return self

    def text(self):
        return "\n".join("".join("#" if (x, y) in self.lit else "." for x in range(W)) for y in range(H))


# Where the model's checks and the room's test zoom: into the seahorse valley,
# each time at the dot nearest -0.7436 - 0.1318i, so the set's edge stays in view.
ZOOMS = ((48, 28), (48, 32), (49, 31), (48, 33), (47, 32), (48, 31), (49, 32), (48, 33))


def checks():
    out = []
    for fine in (False, True):
        plain = Mandel(0, 1, fine=fine).run()
        known_ = Mandel(0, 1, use_known=True, fine=fine).run()
        both = Mandel(0, 1, use_known=True, mirror=True, fine=fine).run()
        out.append((plain.lit == known_.lit == both.lit and both.count.mults * 3 < plain.count.mults,
                    f"WHOLE, {'FINE' if fine else 'ROUGH'}, LIMIT 16: {plain.count.mults:,} multiplies plain, "
                    f"{known_.count.mults:,} with KNOWN, {both.count.mults:,} with MIRROR too, and the same picture dot for dot"))
    same = all(Mandel(v, l, use_known=True, fine=f).run().lit == Mandel(v, l, fine=f).run().lit
               for v in range(len(VIEWS)) for l in range(len(LIMITS)) for f in (False, True))
    out.append((same, f"KNOWN changes no dot in any of the {len(VIEWS)} views, at any LIMIT, ROUGH or FINE"))
    # Zooms: seven times into WHOLE at one place, and the numbers stay in range.
    place, places = VIEWS[0][1:], []
    for col, row in ZOOMS:
        place = zoom(place, col, row)
        places.append(place)
    out.append(([p[2] for p in places] == [64, 32, 16, 8, 4, 2, 1, 1] and [p[3] for p in places] == [74, 37, 19, 9, 5, 2, 1, 1],
                f"eight zooms: steps across {[p[2] for p in places]}, down {[p[3] for p in places]}; the eighth only moves"))
    out.append((all(-32768 <= v < 32768 for p in places for v in (p[0], p[1], p[0] + 95 * p[2], p[1] + 63 * p[3])),
                "every zoomed view's corners fit in 16 bits"))
    same = all(Mandel(0, 1, use_known=True, mirror=True, fine=f, place=p).run().lit == Mandel(0, 1, fine=f, place=p).run().lit
               for p in places[:3] for f in (False, True))
    out.append((same, "zoomed, KNOWN and MIRROR change no dot"))
    for i in (0, 2, 6):
        m = Mandel(0, 1, place=places[i]).run()
        out.append((True, f"zoom {i + 1}, ROUGH, LIMIT 16: {m.count.mults:,} multiplies, {len(m.lit)} dots lit"))
    for v, (name, *_) in enumerate(VIEWS):
        m = Mandel(v, 1).run()
        out.append((True, f"{name}, ROUGH, LIMIT 16: {m.count.mults:,} multiplies plain"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
    for v in range(len(VIEWS)):
        print(VIEWS[v][0])
        print(Mandel(v, 1, fine=True).run().text())
