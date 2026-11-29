"""Dividing line: the reference model, in whole numbers.

    python3 sims/neuron_model.py

Two kinds of point and one straight line between them. The room is one
neuron, a perceptron. The neuron says "box" for a point
on one side of the line and "plus" for the other. Each time it is shown a
point it has wrong, the line is nudged towards getting it right: Rosenblatt's
perceptron rule. The points are the Decision tree's four sets, so the two
rooms can be played against each other.

The cartridge (src/rooms/neuron.inc) must match this number for number and
dot for dot. Everything is a 16-bit whole number, and nothing here may leave
that range: checks() looks.
"""
import math
import tree_model as tm

N, W, H = tm.N, tm.W, tm.H
SETS = tm.SETS
CX, CY = 48, 26             # a point's two inputs are its column less 48 and its row less 26
BIAS = 64                   # a nudge moves the third weight by this much
TILTS = 32                  # the line by hand: 32 directions,
SLIDE_MAX = 16              # and 33 places, 128 apart in the third weight
SLIDE_STEP = 128
TILT0, SLIDE0 = 8, 0        # where it starts: level, across the middle

# The 32 directions, as the two weights. Sizes near 32.
DIRS = [(round(32 * math.cos(2 * math.pi * k / TILTS)), round(32 * math.sin(2 * math.pi * k / TILTS)))
        for k in range(TILTS)]


def wrap(v):
    """As the 6507 keeps it: 16 bits, signed."""
    v &= 0xFFFF
    return v - 0x10000 if v & 0x8000 else v


class Neuron:
    def __init__(self, name="CLUMPS", tilt=TILT0, slide=SLIDE0):
        self.name, self.pts = name, tm.TRAIN[name]
        self.set_line(tilt, slide)

    def set_line(self, tilt, slide):
        """The line by hand. It forgets what it learned."""
        self.tilt, self.slide = tilt, slide
        self.w1, self.w2 = DIRS[tilt]
        self.c = slide * SLIDE_STEP
        self.at = 0                 # the next point it will be shown
        self.nudges = 0
        self.learned = False
        self.last = None            # the point that caused the last nudge
        self.wrong = self.count()
        self.best = self.wrong
        self.most = 0               # the largest number met, for the 16-bit check

    def sum(self, p):
        s = self.w1 * (p[0] - CX) + self.w2 * (p[1] - CY) + self.c
        return s

    def says(self, p):
        return 1 if self.sum(p) > 0 else 0

    def count(self):
        return sum(1 for p in self.pts if self.says(p) != p[2])

    def step(self):
        """Show it points, from where it left off, until one is wrong, and
        nudge the line for that one. A whole round with none wrong: learned."""
        if self.learned:
            return
        for k in range(N):
            i = (self.at + k) % N
            p = self.pts[i]
            if self.says(p) != p[2]:
                t = 1 if p[2] else -1
                self.w1 += t * (p[0] - CX)
                self.w2 += t * (p[1] - CY)
                self.c += t * BIAS
                self.at = (i + 1) % N
                self.last = i
                self.nudges += 1
                self.wrong = self.count()
                self.best = min(self.best, self.wrong)
                self.most = max(self.most, abs(self.w1) * 48 + abs(self.w2) * 28 + abs(self.c))
                return
        self.learned = True

    def run(self, limit=2000):
        while not self.learned and self.nudges < limit:
            self.step()
        return self

    # ---- what is drawn
    def line_dots(self):
        """The line's dots, found by walking the picture's columns with adds
        alone. f is the sum at a dot; it is turned so that it grows downwards."""
        w1, w2, c = self.w1, self.w2, self.c
        if w2 < 0 or (w2 == 0 and w1 < 0):
            w1, w2, c = -w1, -w2, -c
        dots = []
        y = 0
        f = w1 * (0 - CX) + w2 * (0 - CY) + c       # the sum at column 0, row 0
        for x in range(W):
            while f < 0 and y < H:                  # down to the first row where the sum is not below 0
                y += 1
                f += w2
                if x and y < H:
                    dots.append((x, y))
            while y > 0 and f - w2 >= 0:            # or up to it
                y -= 1
                f -= w2
                if x:
                    dots.append((x, y))
            if 0 < y < H:
                dots.append((x, y))
            f += w1
        return dots

    def picture(self):
        lit = {d for p in self.pts for d in tm.Tree.mark(p)}
        lit.update(self.line_dots())
        return lit

    def text(self):
        lit = self.picture()
        return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(H))


def checks():
    """The room's moment, as numbers. -> list of (ok, text)."""
    out = []
    c, s = Neuron("CLUMPS").run(), Neuron("SLOPE").run()
    out.append((c.learned and s.learned and c.wrong == 0 and s.wrong == 0 and s.nudges <= 40,
                f"CLUMPS is learned in {c.nudges} nudges, SLOPE in {s.nudges}: one line each"))
    i, n = Neuron("ICED").run(), Neuron("NOISY").run()
    out.append((not i.learned and i.best >= 8 and not n.learned,
                f"ICED is never learned: after {i.nudges} nudges the best it has had is {i.best} wrong of {N}. "
                f"Nor NOISY: best {n.best} wrong"))
    hand = min((Neuron("ICED", t, sl).wrong, t, sl) for t in range(TILTS)
               for sl in range(-SLIDE_MAX, SLIDE_MAX + 1))
    out.append((hand[0] >= 8, f"ICED by hand: the best of all {TILTS * (2 * SLIDE_MAX + 1)} lines has {hand[0]} wrong"))
    most = 0
    for name in SETS:
        for t in range(TILTS):
            for sl in (-SLIDE_MAX, 0, SLIDE_MAX):
                most = max(most, Neuron(name, t, sl).run(600).most)
    out.append((most < 32768, f"the largest sum met, from 384 starts of up to 600 nudges, is under {most + 1}: it fits 16 bits"))
    return out


if __name__ == "__main__":
    for name in SETS:
        m = Neuron(name).run(300)
        print(f"{name:7s} nudges {m.nudges:3d} learned {m.learned} wrong {m.wrong} best {m.best} "
              f"weights {m.w1} {m.w2} {m.c}")
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
    print(Neuron("SLOPE").run().text())
