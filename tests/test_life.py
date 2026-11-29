"""Check the Life room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_life.py

The room is driven with the joystick, and its grid is compared with
sims/life_model.py after EVERY frame, not only between generations. The grid
is updated in place, so part way through a generation the rows above the one
being worked out must be the next generation's and the rest this one's.

Covered: every seed as RESET loads it; the R-pentomino, the glider, the gun
and the acorn running; SOUP, a quarter full, for three generations; pause,
which waits for the generation in hand; the cursor, round both edges; a tap
that flips a cell, fire held while moving that paints, fire held still that
runs; a pattern drawn by hand and run; the text. Then what the seeds do, as
numbers, from the model. Every frame 262 lines, no read or write out of bounds.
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
import life_model as lm             # noqa: E402

LOADING = (1, 2, 3)                 # LST while a seed comes in
L_GO = 4


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.model = lm.Life(0)
        self.next = None            # the model a generation on
        self.bad = []               # frames whose grid was wrong
        self.checked = 0
        self.check = True           # off while the test draws: the model is told after the frames

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def gen(self):
        h, l = self.z("LGEN", 1), self.z("LGEN")        # BCD
        return (h >> 4) * 1000 + (h & 15) * 100 + (l >> 4) * 10 + (l & 15)

    def frame(self, stick="", fire=False, reset=False):
        """One frame, and the grid checked against the model."""
        self.lab.frame(stick, fire, reset)
        st = self.z("LST")
        if st in LOADING or not self.check:
            return
        g = self.gen()
        while self.model.gen % 10000 != g:
            self.model.step()
            self.next = None
        got = self.lab.picture(lm.H)
        if st in (0, L_GO):
            want = self.model.cells
        else:                       # part way through a generation
            if self.next is None:
                self.next = lm.Life(self.model.seed)
                self.next.cells = set(self.model.cells)
                self.next.step()
            row = self.z("LROW")
            want = ({c for c in self.next.cells if c[1] < row}
                    | {c for c in self.model.cells if c[1] >= row})
        self.checked += 1
        if got != want:
            self.bad.append((self.lab.n, g, st, len(got - want), len(want - got)))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def tap(self):
        """A short press of fire: a flip, when paused."""
        self.press(fire=True)

    def until(self, test, limit=6000, **k):
        for _ in range(limit):
            if test():
                return
            self.frame(**k)
        raise RuntimeError("waited too long")

    def loaded(self):
        self.until(lambda: self.z("LST") not in LOADING)

    def reset_to(self, seed):
        """RESET until `seed` is the one loaded. The model follows."""
        while True:
            self.lab.frame(reset=True)          # (not checked: the grid is on its way out)
            self.lab.frames(3)
            s = self.z("LSEED")
            self.model = lm.Life(s)
            self.next = None
            self.loaded()
            if s == seed:
                return

    def run_gens(self, n):
        """Run n generations. -> frames a generation."""
        g0, f0 = self.gen(), self.lab.n
        self.until(lambda: self.gen() >= g0 + n)
        return (self.lab.n - f0) / n

    def ok(self, good, text):
        self.results.append((bool(good), text))

    def text(self, row):
        return self.lab.text(row, make_font.G)


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(6):
        lab.press("D")                      # the menu's seventh room
    lab.press(fire=True)
    lab.frames(60)
    r.ok(lab.z("room") == 7 and lab.z("LROOM") == 0, "the menu's seventh room opens Life's help page")
    lab.press(fire=True)
    r.loaded()

    # The seeds, running. Every frame is checked by r.frame.
    seeds = lm.NAMES
    r.ok(r.z("LRUN") == 1 and lab.picture(lm.H) == lm.Life(0).cells or r.gen() > 0,
         "it opens on the R-pentomino, running")
    fpg = r.run_gens(60)
    r.ok(not r.bad, f"R-PENTOMINO: 60 generations, {60 / fpg:.1f} a second at first"
         + (f"; BUT wrong on {len(r.bad)} frames, first {r.bad[0]}" if r.bad else ""))
    r.ok(r.text(65) == f"GEN {r.gen():04d}    R-PENTOMINO " and r.text(72) == "FIRE: PAUSE RESET: SEED ",
         "the text: " + r.text(65) + " | " + r.text(72))

    n0 = len(r.bad)
    r.reset_to(seeds.index("GLIDER"))
    fpg = r.run_gens(40)
    r.ok(len(r.bad) == n0 and r.z("LSEED") == 1,
         f"RESET loads the GLIDER: 40 generations, {60 / fpg:.1f} a second, held to no more than 10")
    r.reset_to(seeds.index("GLIDER GUN"))
    fpg = r.run_gens(35)
    r.ok(len(r.bad) == n0, f"GLIDER GUN: 35 generations, {60 / fpg:.1f} a second")
    r.reset_to(seeds.index("ACORN"))
    fpg = r.run_gens(30)
    r.ok(len(r.bad) == n0, f"ACORN: 30 generations, {60 / fpg:.1f} a second")
    r.reset_to(seeds.index("DIEHARD"))
    r.run_gens(10)
    r.reset_to(seeds.index("SOUP"))
    alive = len(lab.picture(lm.H))
    fpg = r.run_gens(3)
    r.ok(len(r.bad) == n0, f"SOUP: {alive} cells as the model's, then 3 generations at {fpg:.0f} frames each, "
                           f"{60 / fpg:.1f} a second")

    # Pause waits for the generation in hand.
    r.until(lambda: r.z("LST") == 8)        # part way through one
    g = r.gen()
    r.press(fire=True)
    r.until(lambda: r.z("LRUN") == 0)
    r.ok(r.gen() == g + 1 and r.z("LST") == 0 and lab.z("cur") != 0xFF,
         "fire pauses once the generation in hand is done, and the cursor comes on")
    r.frames(20)
    r.ok(r.text(72) == "FIRE: DRAW  HOLD: RUN   ", "paused, the hint reads: " + r.text(72))

    # Drawing, on the EMPTY seed, paused.
    r.reset_to(seeds.index("EMPTY"))
    r.ok(r.z("LRUN") == 0 and not lab.picture(lm.H), "RESET while paused loads EMPTY and stays paused")
    r.check = False
    cx, cy = r.z("LCX"), r.z("LCY")
    r.tap()
    r.model.flip(cx, cy)
    r.frames(2)
    r.ok(lab.picture(lm.H) == {(cx, cy)}, f"a tap of fire makes the cell under the cursor, {cx}, {cy}, live")
    r.tap()
    r.model.flip(cx, cy)
    r.frames(2)
    r.ok(not lab.picture(lm.H), "and a second tap kills it")

    r.until(lambda: r.z("LCX") == 0, stick="L")         # held: it repeats
    r.frames(20)
    r.press("L")
    r.ok(r.z("LCX") == 95, "the cursor goes off the left edge and comes on at the right")
    r.until(lambda: r.z("LCY") == 0, stick="U")
    r.frames(20)
    r.press("U")
    r.ok(r.z("LCY") == 63, "and off the top to the bottom")
    r.tap()
    r.model.flip(95, 63)
    r.frames(2)
    r.ok(lab.picture(lm.H) == {(95, 63)}, "a cell in the last column of the last row")

    # Fire held while moving paints: a blinker across the corner, round the edge.
    r.frames(3, fire=True)
    for _ in range(2):
        r.frames(3, stick="R", fire=True)
        r.frames(3, fire=True)
    r.frames(3)
    for x in (95, 0, 1):
        r.model.put(x, 63)
    r.frames(2)
    r.ok(lab.picture(lm.H) == {(95, 63), (0, 63), (1, 63)} and r.z("LRUN") == 0,
         "fire held while the stick moves paints three cells, round the edge")

    # An R-pentomino by hand in the middle, then fire held still to run both.
    def go(x, y):
        while r.z("LCX") != x:
            r.press("R" if (x - r.z("LCX")) % 96 < 48 else "L")
        while r.z("LCY") != y:
            r.press("D" if (y - r.z("LCY")) % 64 < 32 else "U")
    for x, y in ((41, 20), (42, 20), (40, 21), (41, 21), (41, 22)):
        go(x, y)
        r.tap()
        r.model.flip(x, y)
    r.frames(2)
    r.ok(lab.picture(lm.H) == r.model.cells and len(r.model.cells) == 8, "an R-pentomino drawn by hand, a tap a cell")
    r.check = True
    r.frames(60, fire=True)
    r.frames(3)
    r.ok(r.z("LRUN") == 1 and lab.z("cur") == 0xFF, "fire held still for 40 frames runs it, and the cursor goes")
    n0 = len(r.bad)
    r.run_gens(40)
    r.ok(len(r.bad) == n0 and len(lab.picture(lm.H)) > 8,
         "the drawn pattern and the blinker on the corner run 40 generations as the model's do")

    r.ok(not r.bad, f"the grid was the model's on every one of {r.checked} frames checked"
         + (f"; NOT on {len(r.bad)}: {r.bad[:3]}" if r.bad else ""))
    r.results += lm.checks()                # what the seeds do, from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
