"""Check the Biased coin room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_coin.py

The room is driven with the joystick, beside sims/coin_model.py. After every
push, once the room's work is done, every dot of both curves, the axis and
the coin's mark, the three text lines, and the tosses must be the model's:
the moment at 10 tosses, 200 tosses by holding fire, every SURE, the coin
at both ends, and RESET.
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
import coin_model as cm             # noqa: E402

PIC_ROWS = range(0, 56)


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = cm.Room()
        self.results = []
        self.slow = 0
        self.idle = self.lab.sym["BJ_IDLE"]

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=900):
        for _ in range(most):
            if self.z("BCJOB") == self.idle and self.z("BCDIRTY") == 0 and self.z("BCBUILT") == 0:
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def push(self, what):
        """One push on both: U, D, L, R, F(ire) or X (RESET)."""
        m = self.m
        if what == "F":
            self.lab.press(fire=True)
            m.toss()
        elif what == "X":
            self.lab.press(reset=True)
            m.reset()
        else:
            self.lab.press(what)
            if what in "LR":
                m.move_coin(-1 if what == "L" else 1)
            elif what == "U":
                m.sure = min(len(cm.SURES) - 1, m.sure + 1)
            else:
                m.sure = max(0, m.sure - 1)
        self.settle()

    def hold(self, to):
        """Hold fire until `to` tosses, twenty at a time."""
        while self.z("BCN") < to:
            self.lab.frame(fire=True)
        self.lab.frames(3)
        self.settle()
        self.m.toss(self.z("BCN") - self.m.n)

    def look(self, what):
        m = self.m
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(80) if y in PIC_ROWS}
        want = {(x, y) for (x, y) in m.picture() if y in PIC_ROWS}
        if pic != want:
            bad.append(f"picture: {len(pic - want)} extra dots, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        state = (self.z("BCN"), self.z("BCH"), self.z("BCCOIN"), self.z("BCSURE"))
        if state != (m.n, m.h, m.coin, m.sure):
            bad.append(f"tosses, heads, coin, sure {state}, not {(m.n, m.h, m.coin, m.sure)}")
        self.results.append((not bad, f"{what}: " + self.text(56).strip() + " | " + self.text(64).strip()
                             + " | " + self.text(72).strip() + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "job", r.z("BCJOB"), "K", r.z("BCK"), "N", r.z("BCN"))
        raise
    r.results.append((r.slow == 0, f"every push's work done within 900 frames: {r.slow} not"))
    r.results += cm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.enter(25)                        # through the harbour's list, A to Z
    lab.frames(60)
    r.results.append((lab.z("room") == 25 and r.z("BCROOM") == 0, "the harbour's list opens Biased coin's help page"))
    r.results.append((r.text(0) == cm.HELP[0] and r.text(72) == cm.HELP[9],
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    lab.press(fire=True)
    n = lab.n
    r.settle()
    r.results.append((True, f"drawn in {lab.n - n} frames"))
    r.look("no tosses: OPEN flat, SURE a hump at a half")
    for k in range(10):
        r.push("F")
        r.look(f"  toss {k + 1}")
    r.results.append((r.m.h == 7, "the moment: 7 heads in 10, OPEN at 0.67, SURE still at 0.53"))
    n = lab.n
    r.hold(200)
    r.look("fire held to 200 tosses: they agree")
    r.results.append((r.m.n == 200 and lab.n - n < 900, f"190 more tosses in {(lab.n - n) / 60:.1f} seconds"))
    r.push("F")
    r.look("fire at 200: no more")
    r.push("U")
    r.look("up: SURE as sure as 100 tosses")
    for _ in range(6):
        r.push("D")
        r.look(f"down: SURE as {cm.SURES[r.m.sure]}")
    r.push("X")
    r.look("RESET: no tosses")
    r.push("R")
    r.look("right: a new coin, 0.75")
    for _ in range(19):
        r.push("L")
    r.look("left to the end: 0.05")
    for _ in range(5):
        r.push("F")
    r.look("  five tosses")
    for _ in range(19):
        r.push("R")
    r.look("right to the end: 0.95")
    for _ in range(5):
        r.push("F")
    r.look("  five tosses")
    r.push("X")
    r.look("RESET")


if __name__ == "__main__":
    main()
