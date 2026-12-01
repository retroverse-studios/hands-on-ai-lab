"""Check the Ball on a slope room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_slope.py

The room is driven with the joystick, beside sims/slope_model.py driven the
same way. After every push, once the room's work is done, every dot of the
curve, the ball and the footprints, every text line, and where the ball is
must be the model's: the toy's shallow valley from 8.8, the deep one from
1.0, off the edge from 0.5, and 200 steps of bouncing from 2.2 at step size
2.5, run by holding fire.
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
import slope_model as sm            # noqa: E402

PIC_ROWS = set(range(6, 48)) | {53, 54, 55}


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = sm.Room()
        self.results = []
        self.idle = self.lab.sym["GD_IDLE"]
        self.slow = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def w(self):
        v = self.z("BSW") | self.z("BSW", 1) << 8
        return v - 65536 if v & 0x8000 else v

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=600):
        for _ in range(most):
            if self.z("BSJOB") == self.idle and self.z("BSDIRTY") == 0:
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def push(self, what):
        """One push on both: U, D, L, R, F(ire) or X (RESET)."""
        m = self.m
        if what == "F":
            self.lab.press(fire=True)
            m.fire()
        elif what == "X":
            self.lab.press(reset=True)
            m.reset()
        else:
            self.lab.press(what)
            if what in "LR":
                m.move_drop(-1 if what == "L" else 1)
            elif what == "U":
                m.rate = min(7, m.rate + 1)
            else:
                m.rate = max(0, m.rate - 1)
        self.settle()

    def drop_to(self, d):
        """Hold left or right until the drop point is near d, then push to it."""
        stick = "L" if d < self.m.drop else "R"
        while abs(self.z("BSDROP") - d) > 3:
            self.lab.frame(stick)
        self.lab.frames(3)
        self.settle()
        self.m.drop = self.z("BSDROP")
        self.m.place()
        self.look(f"held {stick}: dropped at {self.m.drop / 10}")
        while self.m.drop != d:
            self.push("L" if d < self.m.drop else "R")

    def run(self):
        """Hold fire until a verdict: a step every 8 frames."""
        self.lab.frame(fire=True)
        self.m.fire()
        for _ in range(2000):
            if self.z("BSVERD"):
                break
            self.lab.frame(fire=True)
        self.lab.frames(3)
        self.settle()
        while self.m.steps < self.z("BSSTEPS") and self.m.step():
            pass

    def look(self, what):
        m = self.m
        want = {0: m.readout(), 48: sm.LABELS, 56: m.counts(), 64: m.status(), 72: m.knob()}
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in want.items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(80) if y in PIC_ROWS}
        mine = {(x, y) for (x, y) in m.pic if y in PIC_ROWS}
        if pic != mine:
            bad.append(f"picture: {len(pic - mine)} extra dots, {len(mine - pic)} missing: "
                       f"{sorted(pic - mine)[:4]} {sorted(mine - pic)[:4]}")
        if (self.w(), self.z("BSSTEPS"), self.z("BSVERD"), self.z("BSRATE")) != (m.w, m.steps, m.verdict, m.rate):
            bad.append(f"W {self.w()} steps {self.z('BSSTEPS')} verdict {self.z('BSVERD')}, "
                       f"not {m.w} {m.steps} {m.verdict}")
        self.results.append((not bad, f"{what}: " + self.text(0).strip() + " | " + self.text(56).strip()
                             + " | " + self.text(64).strip() + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "job", r.z("BSJOB"), "K", r.z("BSK"), "dirty", r.z("BSDIRTY"),
              "W", r.w(), "steps", r.z("BSSTEPS"), "model", r.m.w, r.m.steps)
        raise
    r.results.append((r.slow == 0, f"every push's work done within 600 frames: {r.slow} not"))
    r.results += sm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.frames(30)
    for _ in range(22):
        lab.press("D")                      # the menu's twenty-third room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 23 and r.z("BSROOM") == 0, "the menu's twenty-third room opens Ball on a slope's help page"))
    r.results.append((r.text(0) == "    BALL ON A SLOPE     " and r.text(48) == "LEFT, RIGHT: DROP POINT ",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    lab.press(fire=True)
    r.settle()
    r.look("dropped at 8.8, step size 1")
    for k in range(14):
        r.push("F")
        r.look(f"  step {k + 1}")
    r.results.append((r.m.verdict == 2 and r.m.steps == 14, "the toy's first moment: the shallow valley in 14 steps"))
    r.push("F")
    r.look("fire after the verdict: dropped again")
    r.drop_to(10)
    r.look("dropped at 1.0")
    for k in range(7):
        r.push("F")
        r.look(f"  step {k + 1}")
    r.results.append((r.m.verdict == 1 and r.m.steps == 7, "and the second: the deep valley in 7 steps, from 1.0"))
    r.drop_to(5)
    r.push("F")
    r.look("from 0.5, one step")
    r.results.append((r.m.verdict == 3, "off the left edge in one step"))
    r.push("F")
    r.look("dropped again at 0.5")
    for _ in range(3):
        r.push("U")
    r.look("up three: step size 2.5")
    r.drop_to(22)
    r.run()
    r.look("from 2.2 at 2.5, fire held")
    r.results.append((r.m.verdict == 4 and r.m.steps == 200, "200 steps, still bouncing"))
    r.push("X")
    r.look("RESET: 8.8 and 1 again, no footprints")
    for rate in range(5):
        r.push("D")
    r.look("down five: the smallest step size, 0.05")
    for rate in range(8):
        for k in range(3):
            r.push("F")
        r.look(f"step size {sm.RATES[r.m.rate]}, three more steps")
        r.push("U")
    r.push("X")
    for d in (50, 100, 0):
        r.drop_to(d)
        r.run()
        r.look(f"from {d / 10}, run to the end")


if __name__ == "__main__":
    main()
