"""Check the Good or bad room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_words.py

The room is driven with the joystick, beside sims/words_model.py. After every
push, once the room's work is done, every line of text, the meter and its
needle, the cursor, the weights and the phrase must be the model's: NOT GOOD
saying GOOD, the four phrases taught over and over and never all right,
weights held at -9 and 9, every word through the list both ways, and RESET.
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
import words_model as wm            # noqa: E402

METER_ROWS = range(53, 63)
NOT, GOOD, BAD, GREAT, AWFUL = 9, 1, 2, 3, 4   # words' places in the list, from 1


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = wm.Room()
        self.results = []
        self.slow = 0
        self.idle = self.lab.sym["GJ_IDLE"]

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=600):
        for _ in range(most):
            if (self.z("GBJOB") == self.idle and self.z("GBDIRTY") == 0 and self.z("GBDIRTY", 1) == 0
                    and self.z("GBBUILT") == 0):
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
            {"L": m.left, "R": m.right, "U": lambda: m.updown(1), "D": lambda: m.updown(-1)}[what]()
        self.settle()

    def word(self, slot, w):
        """Put word w (0 empty) in a place, the short way round."""
        while self.m.slot != slot:
            self.push("R")
        n = len(wm.WORDS) + 1
        up = (w - self.m.phrase[slot]) % n
        for _ in range(min(up, n - up)):
            self.push("U" if up <= n - up else "D")

    def teach(self, verdict):
        self.push("F")
        self.push("U" if verdict > 0 else "D")

    def look(self, what):
        m = self.m
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(80) if y in METER_ROWS}
        want = {(x, y) for (x, y) in m.dots() if y in METER_ROWS}
        if pic != want:
            bad.append(f"meter: {len(pic - want)} extra dots, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        if self.z("cur") != 79 - m.cursor()[1]:
            bad.append(f"cursor row {79 - self.z('cur')}")
        w = [(v - 256 if v > 127 else v) for v in (self.z("GBW", i) for i in range(12))]
        state = (w, [self.z("GBPH", i) for i in range(4)], self.z("GBSLOT"), self.z("GBASK"))
        if state != (m.w, m.phrase, m.slot, int(m.asking)):
            bad.append(f"weights, phrase, place, asking {state}, not {(m.w, m.phrase, m.slot, m.asking)}")
        self.results.append((not bad, f"{what}: " + self.text(64).strip() + " | " + self.text(72).strip()
                             + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "job", r.z("GBJOB"), "dirty", r.z("GBDIRTY"), r.z("GBDIRTY", 1))
        raise
    r.results.append((r.slow == 0, f"every push's work done within 600 frames: {r.slow} not"))
    r.results += wm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.enter(26)                        # through the harbour's list, A to Z
    lab.frames(60)
    r.results.append((lab.z("room") == 26 and r.z("GBROOM") == 0, "the harbour's list opens Good or bad's help page"))
    r.results.append((r.text(0) == wm.HELP[0] and r.text(72) == wm.HELP[9],
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    lab.press(fire=True)
    r.settle()
    r.look("an empty phrase: it cannot say")
    r.word(0, NOT)
    r.look("NOT")
    r.word(1, GOOD)
    r.look("NOT GOOD: it says GOOD, +2")
    r.results.append((r.m.says() == "GOOD", "the moment: NOT GOOD adds up to good"))
    # The four phrases, taught round and round.
    for lap in range(3):
        for first, second, verdict in ((0, GOOD, 1), (0, BAD, -1), (NOT, GOOD, -1), (NOT, BAD, 1)):
            r.word(0, first)
            r.word(1, second)
            r.look(f"lap {lap + 1}: the phrase")
            r.teach(verdict)
            r.look(f"  taught {'GOOD' if verdict > 0 else 'BAD'}")
    r.push("F")
    r.look("fire: asked")
    r.push("F")
    r.look("fire again: not asked")
    r.push("X")
    r.look("RESET: the weights as they started")
    # Every word, round the list both ways, in the last place.
    r.word(1, 0)
    r.word(0, 0)
    while r.m.slot != 3:
        r.push("L")
    for k in range(len(wm.WORDS) + 1):
        r.push("U")
        r.look(f"up {k + 1}")
    for k in range(3):
        r.push("D")
        r.look(f"down {k + 1}")
    # Two lessons that contradict each other, round and round, until a
    # weight reaches the end: AWFUL x 3 is BAD, AWFUL x 3 and GREAT is GOOD.
    for s_ in range(3):
        r.word(s_, AWFUL)
    for k in range(6):
        r.word(3, 0)
        r.teach(-1)
        r.look(f"lap {k + 1}: AWFUL AWFUL AWFUL, taught BAD")
        r.word(3, GREAT)
        r.teach(1)
        r.look(f"  and with GREAT, taught GOOD")
    r.results.append((9 in r.m.w or -9 in r.m.w, f"a weight held at the end: {r.m.w}"))
    r.push("X")
    r.look("RESET")


if __name__ == "__main__":
    main()
