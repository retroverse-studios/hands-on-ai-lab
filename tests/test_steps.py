"""Check the Twelve steps room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_steps.py

The room is driven with the joystick. After every change, once its 100
runs are through, how many came out right, every bead, every flag and
bracket, and the text must be sims/drift_model.py's, which reproduces the
toy's numbers: 54 at 95% with no checkpoints, 90 at 99%, 64 with one after
step 12, 65 with one after 6, 100 with them after 3, 6, 9 and 12.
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
import drift_model as dm            # noqa: E402

WJ_IDLE = 4
STOP_TEXT = ("  80% ", "  85% ", "  90% ", "  95% ", "  97% ", "  99% ", " 99.9%")


def picture(stop, cps):
    out = set()
    for k in range(12):
        x0 = 8 * k + 1
        for d in range(6):
            out |= {(x0 + d, 9), (x0 + d, 14), (x0, 9 + d), (x0 + 5, 9 + d)}
    for c in cps:
        x = 8 * c - 1
        out |= {(x, y) for y in range(1, 8)} | {(x - 1, 1), (x - 1, 2)}
        left = 8 * max(1, c - 2) - 7
        out |= {(xx, 17) for xx in range(left, 8 * c - 1)} | {(8 * c - 2, 16)}
    for b, ok in enumerate(dm.tally(stop, cps)):
        x, y = 28 + 4 * (b % 10), 24 + 4 * (b // 10)
        out |= {(x + i, y + j) for i in range(3) for j in range(3) if ok or (i, j) != (1, 1)}
    return out


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=400):
        for _ in range(most):
            if self.z("WSJOB") == WJ_IDLE and not self.z("WSDIRTY"):
                return True
            self.lab.frame()
        return False

    def look(self, what, stop, cps, want=None):
        ok_n = sum(dm.tally(stop, cps))
        cp_bits = self.z("WSCP") | self.z("WSCP", 1) << 8
        status = f"CORRECT {ok_n:4d}  WRONG {100 - ok_n:4d}"
        knob = "STEP" + STOP_TEXT[stop] + "  " + (f" {len(cps)}00" if cps else "   0") + " REVIEWS"
        pic = self.lab.picture(64)
        good = (self.z("WSOK") == ok_n and self.z("WSSTOP") == stop and cp_bits == sum(1 << (c - 1) for c in cps)
                and self.text(64) == status and self.text(72) == knob and pic == picture(stop, cps)
                and (want is None or ok_n == want))
        self.results.append((good, f"{what}: {self.text(64)!r} | {self.text(72)!r}"
                                   + ("" if pic == picture(stop, cps) else f"; BUT the picture: {len(pic - picture(stop, cps))}, {len(picture(stop, cps) - pic)}")))

    def goto(self, c):
        while self.z("WSCUR") != c:
            self.lab.press("R" if self.z("WSCUR") < c else "L")


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(20):
        lab.press("D")                      # the menu's twenty-first room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 21 and r.z("WSROOM") == 0, "the menu's twenty-first room opens Twelve steps' help page"))
    r.results.append((r.text(0) == "      TWELVE STEPS      " and r.text(48) == "LEFT, RIGHT, FIRE: CHECK",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    lab.press(fire=True)
    r.settle(600)
    r.look("95%, no checkpoints: the moment", 3, (), 54)
    lab.press("U")
    lab.press("U")
    r.settle()
    r.look("up twice: 99%", 5, (), 90)
    lab.press("U")
    r.settle()
    r.look("99.9%", 6, ())
    lab.press("D")
    lab.press("D")
    lab.press("D")
    r.settle()
    r.look("back to 95%", 3, ())
    lab.press(fire=True)                    # the cursor starts after step 6
    r.settle()
    r.look("a checkpoint after 6", 3, (6,), 65)
    r.goto(12)
    lab.press(fire=True)
    r.settle()
    r.look("and after 12", 3, (6, 12))
    r.goto(6)
    lab.press(fire=True)
    r.settle()
    r.look("6 taken away: only the review at the end", 3, (12,), 64)
    for c in (3, 6, 9):
        r.goto(c)
        lab.press(fire=True)
        r.settle()
    r.look("after 3, 6, 9 and 12", 3, (3, 6, 9, 12), 100)
    r.goto(1)
    lab.press(fire=True)
    r.settle()
    r.look("a fifth: refused", 3, (3, 6, 9, 12))
    lab.press(reset=True)
    r.settle(600)
    r.look("RESET: none again", 3, (), 54)
    r.results += dm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
