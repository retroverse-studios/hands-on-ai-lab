"""Check the Word pieces room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_pieces.py

The room is driven with the joystick, beside sims/pieces_model.py. After every
push, once the room's work is done, every line of text, every underline, and
the stream of piece numbers in the cartridge's RAM must be the model's: each
step from letters to SPACE and on until no pair is found twice, a push after
that, RESET, and the whole run again with fire held.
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
import pieces_model as pm           # noqa: E402

LINE_ROWS = {8 * i + 6 for i in range(6)}


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = pm.Room()
        self.results = []
        self.slow = 0
        self.idle = self.lab.sym["PJ_IDLE"]

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=900):
        for _ in range(most):
            if (self.z("WPJOB") == self.idle and self.z("WPDIRTY") == 0 and self.z("WPDIRTY", 1) == 0
                    and self.z("WPBUILT") == 0):
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def push(self, what):
        if what == "F":
            self.lab.press(fire=True)
            self.m.glue()
        else:
            self.lab.press(reset=True)
            self.m.reset()
        self.settle()

    def look(self, what):
        m = self.m
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(80) if y in LINE_ROWS}
        if pic != m.underlines():
            want = m.underlines()
            bad.append(f"underlines: {len(pic - want)} extra, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        n = self.z("WPN")
        stream = list(self.lab.m.e3ram[1][:n])
        if stream != m.stream or self.z("WPV") != m.v:
            bad.append(f"stream of {n}, next piece {self.z('WPV')}: not the model's {len(m.stream)}, {m.v}")
        self.results.append((not bad, f"{what}: " + self.text(48).strip() + " | " + self.text(64).strip()
                             + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "job", r.z("WPJOB"), "I", r.z("WPI"), "A", r.z("WPA"))
        raise
    r.results.append((r.slow == 0, f"every push's work done within 900 frames: {r.slow} not"))
    r.results += pm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.enter(27)                        # through the harbour's list, A to Z
    lab.frames(60)
    r.results.append((lab.z("room") == 27 and r.z("WPROOM") == 0, "the harbour's list opens Word pieces' help page"))
    r.results.append((r.text(0) == pm.HELP[0] and r.text(72) == pm.HELP[9],
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    lab.press(fire=True)
    r.settle()
    r.look("letters only")
    k = 0
    while not r.m.done:
        n = lab.n
        r.push("F")
        k += 1
        r.look(f"step {k}, in {lab.n - n} frames")
    r.results.append((r.m.names[r.m.v - 1] == "STAR" and "SPACE" in r.m.names.values(),
                      "SPACE is one piece by step 7, and STAR the last"))
    r.push("F")
    r.look("fire once more: nothing")
    r.push("X")
    r.look("RESET: letters again")
    n = lab.n
    while r.z("WPDONE") == 0 and lab.n - n < 3000:
        lab.frame(fire=True)
    lab.frames(3)
    r.settle()
    while not r.m.done:
        r.m.glue()
    r.look(f"fire held: to the end in {(lab.n - n) / 60:.1f} seconds")


if __name__ == "__main__":
    main()
