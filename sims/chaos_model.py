"""The reference model of the Chaos game room. docs/rooms/chaos-game.md says
it in words; the 6507 code in src/rooms/chaos.inc must light the same dots.

    python3 sims/chaos_model.py            a picture in text, and the checks of the room's moment

Whole numbers only. A position is 16 bits: the high byte is the dot on the
screen, the low byte the fraction of a dot.
"""
import math

STEP = {2: 128, 3: 85, 4: 64, 5: 51}     # a roll of 0-255 divided by this picks one of m
FRAC = [128, 85, 98]                     # the share of the distance left after a jump of 1/2, 2/3, .62
SEED = 0x2600
W, H = 96, 64


def default_corners(n):
    """A regular shape that fills the 96 by 64 picture. A dot is about 0.83
    as wide as it is tall, so the sideways radius is the larger."""
    if n == 3:
        return [(47, 1), (4, 62), (90, 62)]
    if n == 4:
        return [(10, 2), (85, 2), (85, 61), (10, 61)]
    return [(47 + round(37 * math.cos(math.radians(-90 + 72 * k))),
             33 + round(31 * math.sin(math.radians(-90 + 72 * k)))) for k in range(5)]


class Chaos:
    def __init__(self, n=3, jump=0, same=True, corners=None, rng=SEED):
        self.n, self.jump, self.same = n, jump, same
        self.rng = rng
        self.restart(corners or default_corners(n))

    def restart(self, corners):
        """A clear picture with the corners marked, the dot on corner 0."""
        self.corners = list(corners)
        self.px, self.py = self.corners[0][0] << 8, self.corners[0][1] << 8
        self.last = 0xFF
        self.dots = 0
        self.lit = set(self.corners)

    def rand8(self):
        for _ in range(8):                # a 16-bit Galois LFSR, taps $B400
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF

    def pick(self):
        r = self.rand8()
        if self.same or self.last >= self.n:
            m, base = self.n, 0
        else:
            m, base = self.n - 1, self.last + 1     # one of the others
        k = min(r // STEP[m], m - 1)                # a roll of 255 goes to the last
        self.last = (base + k) % self.n
        return self.last

    def step(self):
        cx, cy = self.corners[self.pick()]
        if self.jump == 0:
            self.px = (self.px + (cx << 8)) >> 1
            self.py = (self.py + (cy << 8)) >> 1
        else:
            f = FRAC[self.jump]
            self.px = (cx << 8) + (((self.px - (cx << 8)) * f) >> 8)    # rounded down
            self.py = (cy << 8) + (((self.py - (cy << 8)) * f) >> 8)
        self.lit.add((self.px >> 8, self.py >> 8))
        self.dots += 1

    def run(self, dots):
        for _ in range(dots):
            self.step()
        return self

    def text(self):
        return "\n".join("".join("#" if (x, y) in self.lit else "." for x in range(W)) for y in range(H))


def coverage(c):
    """The share of the corners' bounding box that is lit."""
    xs = [x for x, _ in c.corners]
    ys = [y for _, y in c.corners]
    box = (max(xs) - min(xs) + 1) * (max(ys) - min(ys) + 1)
    return len(c.lit) / box


def checks():
    """The room's moment, as numbers. -> list of (ok, text)."""
    out = []
    tri = Chaos(3, 0, True).run(20000)
    # The middle of a Sierpinski triangle is an empty upside-down triangle.
    (ax, ay), (bx, by), (cx, cy) = tri.corners
    hole = [(x, y) for y in range(H) for x in range(W)
            if (ay + by) / 2 + 2 < y < by - 2
            and abs(x - ax) < (by - y) * (cx - bx) / (2 * (by - ay)) - 2]
    inside = sum(1 for p in hole if p in tri.lit)
    out.append((len(hole) > 150 and inside == 0,
                f"3 corners, jump 1/2: after 20,000 dots the middle triangle of {len(hole)} dots holds {inside}"))
    out.append((0.15 < coverage(tri) < 0.45, f"and {coverage(tri):.0%} of the box is lit: a pattern, not a fill"))
    sq = Chaos(4, 0, True).run(20000)
    out.append((coverage(sq) > 0.9, f"4 corners, jump 1/2, any corner: {coverage(sq):.0%} of the box is lit. No pattern"))
    sq2 = Chaos(4, 0, False).run(20000)
    out.append((coverage(sq2) < 0.6, f"4 corners, never the same twice: {coverage(sq2):.0%}. A pattern again"))
    return out


if __name__ == "__main__":
    print(Chaos(3, 0, True).run(4000).text())
    for ok, text in checks():
        print(("ok    " if ok else "FAIL  ") + text)
