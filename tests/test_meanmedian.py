"""Check the Mean vs median room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_meanmedian.py

The room is driven with the joystick. For every pay the test sets, the sum,
the mean, the median and the count above the mean must be
sims/meanmedian_model.py's, the text must read them, and the picture (the
staff's dots, the owner's mark and the two lines) must be the model's dot
for dot.

Covered: the pay it opens on; a push each way; the stick held to the top of
the range, where only the owner is above the mean; both axes; the bottom of
the range, where the median moves; the three pays round the middle wage;
RESET. Then the model's own checks. Every frame 262 lines, no read or write
out of bounds.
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
import meanmedian_model as mm       # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def owner(self):
        return self.z("MMO") | self.z("MMO", 1) << 8

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def rest(self, limit=3000):
        """Run until the picture and the text are done. -> frames it took."""
        n = self.lab.n
        for _ in range(limit):
            self.lab.frame()
            if self.z("MMJOB") == 0 and self.z("MMDIRTY") == 0 and self.z("MMLAB") == 0:
                return self.lab.n - n
        raise RuntimeError("the room never came to rest")

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def check(self, what, owner=None, axis=None):
        self.rest()
        m = mm.Pay(self.owner(), self.z("MMAXIS"))
        bad = []
        if owner is not None and m.owner != owner:
            bad.append(f"owner {m.owner}")
        if axis is not None and m.axis != axis:
            bad.append(f"axis {m.axis}")
        got = (self.z("MMSUM") | self.z("MMSUM", 1) << 8, self.z("MMMEAN"), self.z("MMMED"), self.z("MMABOVE"))
        if got != (m.total, m.mean, m.median, m.above):
            bad.append(f"sum, mean, median, above {got}, the model's {(m.total, m.mean, m.median, m.above)}")
        lines = [self.text(56), self.text(64), self.text(72)]
        want = [f"MEAN  {m.mean:4d}  MEDIAN{m.median:4d}  ", f"ABOVE THE MEAN{m.above:4d} OF 21",
                f"OWNER {m.owner:4d}  AXIS  {(2000 if m.axis else 200):4d}  "]
        if lines != want:
            bad.append("text " + " | ".join(lines))
        pic, model = self.lab.picture(mm.H), m.picture()
        if pic != model:
            bad.append(f"picture: {len(pic - model)} extra dots, {len(model - pic)} missing")
        self.results.append((not bad, f"{what}: owner {m.owner}, mean {m.mean}, median {m.median}, "
                                      f"{m.above} of 21 above the mean" + ("; BUT " + "; ".join(bad) if bad else "")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(9):
        lab.press("D")                      # the menu's tenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 10 and lab.z("MMROOM") == 0, "the menu's tenth room opens Mean vs median's help page"))
    lab.press(fire=True)

    r.check("as it opens", owner=mm.START, axis=mm.NEAR)
    r.results.append((r.text(56) == "MEAN    83  MEDIAN  65  " and r.text(72) == "OWNER  260  AXIS   200  ",
                      "the text: " + r.text(56) + " | " + r.text(64) + " | " + r.text(72)))
    r.press("R")
    r.check("a push right", owner=265)
    r.press("L"); r.press("L")
    r.check("two pushes left", owner=255)

    n = lab.n
    for _ in range(3000):                   # the stick held right, to the top
        if r.owner() >= mm.HI:
            break
        lab.frame("R")
    held = lab.n - n
    r.check("the stick held to the top of the range", owner=mm.HI)
    r.results.append((r.z("MMABOVE") == 1 and r.z("MMMED") == 65 and held < 900,
                      f"there the mean is 166 and only the owner is above it; the median has not moved. "
                      f"The stick took {held / 60:.0f} seconds to get there"))
    r.press(fire=True)
    r.check("fire: the wider axis", owner=mm.HI, axis=mm.WIDE)

    for _ in range(3000):                   # and held left, to the bottom
        if r.owner() <= mm.LO:
            break
        lab.frame("L")
    r.check("the stick held to the bottom, on the wider axis", owner=mm.LO, axis=mm.WIDE)
    r.results.append((r.z("MMMED") == 62, "at the bottom the median has moved too, to 62"))
    r.press(fire=True)
    r.check("fire again: the near axis", owner=mm.LO, axis=mm.NEAR)

    for want in (60, 65, 70):               # round the middle wage: the owner is the median at 65
        while r.owner() < want:
            r.press("R")
            r.rest()
            lab.frames(3)                   # (let go, so the next push is a new one)
        r.check(f"at {want}", owner=want)

    r.press(reset=True)
    r.check("RESET", owner=mm.START, axis=mm.NEAR)

    r.results += mm.checks()                # from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
