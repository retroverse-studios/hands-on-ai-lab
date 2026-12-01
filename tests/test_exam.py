"""Check the Rigged exam room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_exam.py

The room is driven with the joystick, beside sims/exam_model.py. After every
push, once the room's work is done, every dot of the map and the points,
the three text lines, and which points blink must be the model's: the
toy's sweet spot at k = 9, its 100% on the training points and 73.3% on
the test points at k = 1, every k both ways, and RESET. The console finds
every point's k nearest itself; its scores must be the toy's table.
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
import exam_model as em             # noqa: E402

MAP_ROWS = range(0, 55)


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = em.Room()
        self.results = []
        self.slow = 0
        self.idle = self.lab.sym["EF_IDLE"]

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=6000):
        for _ in range(most):
            if (self.z("EFG") == self.idle and self.z("EBSW") == 0xFF and self.z("EDIRTY") == 0
                    and self.z("EBUILT") == 0 and self.z("EALL") == 1):
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def push(self, what):
        """One push on both: L, R, F(ire) or X (RESET)."""
        m = self.m
        if what == "F":
            self.lab.press(fire=True)
            m.view ^= 1
        elif what == "X":
            self.lab.press(reset=True)
            m.stop, m.view = em.START_STOP, 0
        else:
            self.lab.press(what)
            m.stop = max(0, min(6, m.stop + (1 if what == "R" else -1)))
        self.settle()

    def look(self, what):
        m = self.m
        m.blink = self.z("EBLINK")
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(80) if y in MAP_ROWS}
        want = m.picture()
        if pic != want:
            bad.append(f"picture: {len(pic - want)} extra dots, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        if (self.z("ESTOP"), self.z("EVIEW")) != (m.stop, m.view):
            bad.append(f"k stop {self.z('ESTOP')}, view {self.z('EVIEW')}, not {m.stop} {m.view}")
        self.results.append((not bad, f"{what}: " + self.text(56).strip() + " | " + self.text(64).strip()
                             + " | " + self.text(72).strip() + ("" if not bad else " -- " + "; ".join(bad[:3]))))

    def blink(self, what):
        """Wait for the blink to turn over, then look again."""
        was = self.z("EBLINK")
        for _ in range(60):
            if self.z("EBLINK") != was and self.z("EBSW") == 0xFF:
                break
            self.lab.frame()
        self.look(what)


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "EFG", r.z("EFG"), "EQS", r.z("EQS"), "ESS", r.z("ESS"),
              "ESP", r.z("ESP"), "EFC", r.z("EFC") | r.z("EFC", 1) << 8)
        raise
    r.results.append((r.slow == 0, f"every push's work done within 6000 frames: {r.slow} not"))
    r.results += em.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.enter(24)                        # through the harbour's list, A to Z
    lab.frames(60)
    r.results.append((lab.z("room") == 24 and r.z("EXROOM") == 0, "the harbour's list opens Rigged exam's help page"))
    r.results.append((r.text(0) == em.HELP[0] and r.text(72) == em.HELP[9],
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    lab.press(fire=True)
    n = lab.n
    r.settle()
    r.results.append((True, f"every k scored and the map at k = 9 drawn in {lab.n - n} frames"))
    r.look("k = 9, the training points: the sweet spot")
    r.blink("  the blink: the points it gets wrong put out")
    r.blink("  and back")
    r.push("F")
    r.look("fire: the test points")
    for _ in range(3):
        r.push("R")
        r.look(f"right: k = {em.KS[r.m.stop]}")
    r.results.append((r.text(56) == "TRAIN 100.0% TEST  73.3%", "the toy's moment: 100% on what it learnt, 73.3% on the test"))
    r.blink("  the test points it gets wrong, put out")
    r.push("F")
    r.look("fire: the training points, every one right")
    r.push("R")
    r.look("right at k = 1: nothing more")
    for _ in range(7):
        r.push("L")
        r.look(f"left: k = {em.KS[r.m.stop]}")
    r.push("F")
    for _ in range(6):
        r.push("R")
        r.look(f"right, the test points, from memory: k = {em.KS[r.m.stop]}")
    r.push("X")
    r.look("RESET: k = 9, the training points")


if __name__ == "__main__":
    main()
