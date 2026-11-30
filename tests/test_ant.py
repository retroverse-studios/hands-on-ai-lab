"""Check the Langton's ant room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_ant.py

The room is driven with the joystick, and sims/ant_model.py runs beside it.
On every frame, once the model has taken as many steps, every dot of the
picture, every ant and the count must be the model's.

Covered: one ant at FAST past ten thousand steps, into its highway; dots
flipped by the cursor; pause; ANTS at 3 and SPEED SLOW; RESET; the text.
Then the model's own checks. Every frame 262 lines, no read or write out of
bounds.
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
import ant_model as am              # noqa: E402


def bcd(z, name, n):
    v = 0
    for i in reversed(range(n)):
        b = z(name, i)
        v = v * 100 + (b >> 4) * 10 + (b & 15)
    return v


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.a = am.Ants(1)
        self.pending = None
        self.flip = None
        self.bad = []
        self.looks = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, fire=False, **k):
        self.lab.frame(fire=fire, **k)
        a = self.a
        if self.flip and not fire:
            a.flip(*self.flip)
            self.flip = None
        if self.pending and self.z("LAJOB") == 0:
            self.a = a = am.Ants(self.z("LAANTS") + 1)
            self.pending = None
        if self.z("LAROOM") != 1 or self.z("LAJOB") == 0:
            return
        steps = bcd(self.z, "LASTEPS", 3)
        while a.steps < steps:
            a.step()
        n = self.z("LAANTS") + 1
        got = ([[self.z("LAX", k), self.z("LAY", k), self.z("LAD", k)] for k in range(n)], steps)
        want = (a.ants, a.steps)
        self.looks += 1
        pic = self.lab.picture(64)
        if (got != want or pic != a.lit()) and len(self.bad) < 4:
            self.bad.append((self.lab.n, got, want, len(pic ^ a.lit())))

    def frames(self, k, **kw):
        for _ in range(k):
            self.frame(**kw)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def stage(self, what, ok=True):
        good = ok and not self.bad
        self.results.append((good, f"{what}: {len(self.a.ants)} ants, {self.a.steps:,} steps, {len(self.a.lit())} dots; "
                                   f"the model's ants and picture at {self.looks} looks"
                                   + ("" if not self.bad else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(17):
        lab.press("D")                      # the menu's eighteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 18 and r.z("LAROOM") == 0, "the menu's eighteenth room opens Langton's ant's help page"))
    r.results.append((r.text(0) == "     LANGTON'S ANT      " and r.text(48) == "DOT AND FIRE: FLIP A DOT",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.pending = "new"
    r.press(fire=True)
    r.frames(300)
    r.stage("one ant, MID, 300 frames")
    r.hold()                                # SPEED FAST
    r.press("R")
    r.press("U")
    r.results.append((r.text(72) == "< SPEED     FAST > FIRE ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    for _ in range(3000):
        r.frame()
        if r.a.steps >= 11000:
            break
    r.stage("FAST past 11,000 steps", r.a.steps >= 11000)
    b = am.Ants(1)
    b.ants, b.grid = [list(x) for x in r.a.ants], [row[:] for row in r.a.grid]
    r.results.append((am.highway(b), "and it is building its highway"))
    for x, y in ((48, 32), (50, 32), (52, 33)):     # dots flipped with the cursor
        for _ in range(200):
            cx, cy = r.z("LACX"), r.z("LACY")
            if (cx, cy) == (x, y):
                break
            r.frame(stick="R" if cx < x else "L" if cx > x else "D" if cy < y else "U")
        r.flip = (x, y)
        r.frames(3, fire=True)
        r.frames(3)
    r.frames(120)
    r.stage("three dots flipped by the cursor, and on")
    r.hold()                                # ANTS 3, SLOW
    r.frames(10)
    r.results.append((r.text(64).startswith(f"STEPS {r.a.steps} "), "paused, the status line: " + r.text(64)))
    r.press("L")
    for _ in range(2):
        r.pending = "new"
        r.press("U")
    r.press("R")
    r.press("D")
    r.press("D")
    r.results.append((r.text(72) == "< SPEED     SLOW > FIRE " and r.z("LAANTS") == 2, "ANTS 3, SPEED SLOW: " + r.text(72)))
    r.press(fire=True)
    s0 = r.a.steps
    r.frames(240)
    r.stage("three ants, SLOW, 240 frames")
    r.results.append((235 <= r.a.steps - s0 <= 240, f"{r.a.steps - s0} steps in 240 frames at SLOW"))
    r.pending = "new"
    r.press(reset=True)
    r.frames(60)
    r.stage("RESET: a clear picture, the ants where they start")
    r.results += am.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
