"""Check the Memory that repairs room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_hopfield.py

The room is driven with the joystick, and sims/hopfield_model.py runs beside
it with the same dice. On every frame, once the model has looked at as many
cells: every cell, every overlap, where it is looking and the dice must be
the model's; and whenever it has settled and the text is drawn, the
picture: the 64 cells, the taught pictures small, the nearest underlined.

Covered: a damaged picture mended at SLOW; cells harmed by the cursor and
mended; RESET, the next pictures; STORED up to 16 at FAST, where pictures
it was taught no longer come back; the text. Then the model's own checks.
Every frame 262 lines, no read or write out of bounds.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "sims"))
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
from test_lab import Lab            # noqa: E402
import labtest                      # noqa: E402
import make_font                    # noqa: E402
import hopfield_model as hm         # noqa: E402

FJ_NOISE, FJ_RUN = 2, 5
TX = (65, 75, 85) * 5 + (65,)
TY = tuple(1 + 10 * (p // 3) for p in range(16))


def picture(n):
    out = set()
    for i, v in enumerate(n.s):
        if v > 0:
            c, r = i % 8, i // 8
            out |= {(8 * c + dx, 8 * r + dy) for dx in range(8) for dy in range(8)}
    for p in range(n.stored):
        for i, v in enumerate(n.x[p]):
            if v > 0:
                out.add((TX[p] + i % 8, TY[p] + i // 8))
    near, _ = n.nearest()
    out |= {(TX[near] + d, TY[near] + 8) for d in range(8)}
    return out


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.n = hm.Net(stored=4, noise=2)
        self.pending = None
        self.harm = None
        self.bad = []
        self.looks = self.pictures = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, fire=False, **k):
        self.lab.frame(fire=fire, **k)
        n = self.n
        if self.harm is not None and not fire:
            n.flip(self.harm)
            n.quiet = 0
            self.harm = None
        job = self.z("HFJOB")
        if self.pending == "show" and job == FJ_NOISE:
            n.show()
            self.pending = None
        if self.pending == "teach" and job == 0:
            n.teach(self.z("HFSTORE") + 1)
            self.pending = None
        if self.z("HFROOM") != 1 or job != FJ_RUN:
            return
        i, q = self.z("HFI"), self.z("HFQ")
        for _ in range(70):
            if (n.i, min(n.quiet, 64)) == (i, q) or n.settled:
                break
            n.step()
        s = []
        for r in range(8):
            b = self.z("HFS", r)
            s += [1 if b & (0x80 >> c) else -1 for c in range(8)]
        m = [self.z("HFM", p) - (256 if self.z("HFM", p) > 127 else 0) for p in range(n.stored)]
        got = (s, m, i, q, self.z("HFRNG") | self.z("HFRNG", 1) << 8)
        want = (list(n.s), list(n.m), n.i, min(n.quiet, 64), n.dice.rng)
        self.looks += 1
        if got != want and len(self.bad) < 4:
            self.bad.append((self.lab.n, "state", got[2:], want[2:], got[0] == want[0], got[1] == want[1]))
        if q == 64 and not self.z("HFDIRTY"):
            self.pictures += 1
            p, w = self.lab.picture(64), picture(n)
            if p != w and len(self.bad) < 4:
                self.bad.append((self.lab.n, "picture", sorted(p - w)[:4], sorted(w - p)[:4]))

    def frames(self, k, **kw):
        for _ in range(k):
            self.frame(**kw)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def settled(self, most=1500):
        for _ in range(most):
            if self.z("HFJOB") == FJ_RUN and self.z("HFQ") == 64 and not self.z("HFDIRTY"):
                return True
            self.frame()
        return False

    def goto(self, c, r):
        for _ in range(20):
            x, y = self.z("HFCX"), self.z("HFCY")
            if (x, y) == (c, r):
                return
            self.press("R" if x < c else "L" if x > c else "D" if y < r else "U")

    def hurt(self, c, r):
        self.goto(c, r)
        self.harm = 8 * r + c
        self.frames(3, fire=True)
        self.frames(3)

    def stage(self, what, ok=True):
        good = ok and not self.bad
        p, off = self.n.nearest()
        self.results.append((good, f"{what}: nearest {p + 1}, {off} cells off; the model's cells and overlaps at "
                                   f"{self.looks} looks, its picture at {self.pictures}"
                                   + ("" if not self.bad else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    n = r.n
    lab.frames(30)
    for _ in range(16):
        lab.press("D")                      # the menu's seventeenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 17 and r.z("HFROOM") == 0, "the menu's seventeenth room opens Memory that repairs' help page"))
    r.results.append((r.text(0) == "   MEMORY THAT REPAIRS  " and r.text(48) == "SAY. DOT AND FIRE: HARM ",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.pending = "show"
    r.press(fire=True)
    damaged = None
    for _ in range(400):
        r.frame()
        if r.pending is None and damaged is None:
            damaged = 64 - sum(a == b for a, b in zip(n.s, n.x[0]))
    ok = r.settled()
    p, off = n.nearest()
    r.stage("the first picture, damaged, at SLOW", ok and p == 0 and off == 0)
    r.results.append((r.text(64) == "NEAREST  1  MENDED      ", f"{damaged} cells damaged, and mended: " + r.text(64)))
    r.results.append((r.text(72) == "< STORED       4 > FIRE ", "the knob line: " + r.text(72)))

    for c, rr in ((1, 1), (2, 1), (5, 6), (6, 6), (3, 3), (4, 4)):
        r.hurt(c, rr)                       # six cells harmed by the cursor
    ok = r.settled()
    p, off = n.nearest()
    r.stage("six cells harmed, and mended", ok and p == 0 and off == 0)

    for k in (1, 2):
        r.pending = "show"
        r.press(reset=True)
        ok = r.settled()
        p, off = n.nearest()
        r.stage(f"RESET: picture {k + 1}, damaged, and mended", ok and p == k and off == 0)

    r.hold()                                # SPEED FAST, STORED 16
    r.press("L")
    r.press("U")
    r.results.append((r.text(72) == "< SPEED     FAST > FIRE ", "the knob line: " + r.text(72)))
    r.press("R")
    for _ in range(12):
        r.pending = "teach"
        r.press("U")
        r.frames(80)
    r.results.append((r.z("HFSTORE") == 15 and r.text(72) == "< STORED      16 > FIRE ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    r.settled()
    stuck = 0
    for k in range(6):
        r.pending = "show"
        r.press(reset=True)
        r.settled()
        p, off = n.nearest()
        stuck += off > 0 or p != (n.shown - 1) % n.stored
    r.stage(f"STORED 16, FAST, six pictures shown: {stuck} not mended")
    r.results.append((stuck > 0 and ("STUCK OFF" in r.text(64) or "NEAREST" in r.text(64)), "with 16 taught it no longer mends them all: " + r.text(64)))

    r.results += hm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
