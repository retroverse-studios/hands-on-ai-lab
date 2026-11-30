"""Check the One-line worlds room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_oneline.py

The room is driven with the joystick, and sims/oneline_model.py runs beside
it with the same dice. On every frame, once the model has made as many
rows, every dot must be the model's: the rule's eight patterns at the top,
and every row of the world.

Covered: rule 30 from one cell, past a full world; patterns flipped with the
cursor, new rules; the RULE knob, rule 90; START at random; SLOW; RESET; the
text. Then the model's own checks. Every frame 262 lines, no read or write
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
import oneline_model as om          # noqa: E402

OW_CLEAR, OW_RUN = 0, 3


def rule_dots(rule):
    out = set()
    for slot in range(8):
        x0, pat = 12 * slot + 2, 7 - slot

        def cell(x, y, on):
            out.update({(x, y), (x + 1, y), (x, y + 1), (x + 1, y + 1)} if on else {(x, y)})
        for bit, dx in ((2, 0), (1, 3), (0, 6)):
            cell(x0 + dx, 0, pat >> bit & 1)
        cell(x0 + 3, 3, rule >> pat & 1)
    return out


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
        self.dice = om.Dice()
        self.w = None
        self.pending = False
        self.bad = []
        self.looks = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, **k):
        self.lab.frame(**k)
        if self.pending and self.z("OLJOB") == OW_CLEAR:
            self.w = None
            self.pending = False
        if self.w is None and self.z("OLJOB") == OW_RUN:
            self.w = om.World(self.z("OLRULE"), bool(self.z("OLSTART")), self.dice)
        w = self.w
        if w is None or self.z("OLROOM") != 1:
            return
        gen = bcd(self.z, "OLGEN", 3)
        while w.gen < gen:
            w.step()
        self.looks += 1
        pic = self.lab.picture(64)
        want = w.lit() | rule_dots(w.rule)
        if (pic != want or self.z("OLRULE") != w.rule) and len(self.bad) < 4:
            self.bad.append((self.lab.n, w.gen, w.rule, len(pic - want), len(want - pic)))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def stage(self, what, ok=True):
        good = ok and not self.bad
        w = self.w
        self.results.append((good, f"{what}: rule {w.rule}, {w.gen} rows; the model's picture at {self.looks} looks"
                                   + ("" if not self.bad else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(18):
        lab.press("D")                      # the menu's nineteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 19 and r.z("OLROOM") == 0, "the menu's nineteenth room opens One-line worlds' help page"))
    r.results.append((r.text(0) == "    ONE-LINE WORLDS     " and r.text(48) == "STICK, FIRE: A NEW RULE.",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.pending = True
    r.press(fire=True)
    r.frames(300)
    r.stage("rule 30 from one cell, past a full world", r.w.gen > 56)
    r.pending = True                        # a tap: the pattern 111 turned over
    r.press(fire=True)
    r.frames(40)
    r.stage("the cursor's pattern, 111, turned over: rule 30 + 128", r.w.rule == 158)
    for _ in range(3):
        r.press("R")
    r.pending = True
    r.press(fire=True)
    r.frames(40)
    r.stage("and 100: its 16 taken away", r.w.rule == 142)
    r.hold()                                # RULE 90; START at random; SLOW
    r.frames(10)
    r.results.append((r.text(64).startswith("RULE   142 ROWS"), "paused, the status line: " + r.text(64)))
    r.pending = True
    r.press("U")
    r.results.append((r.text(72) == "< RULE        90 > FIRE ", "the knob line: " + r.text(72)))
    r.press("R")
    r.pending = True
    r.press("U")
    r.press("R")
    r.press("D")
    r.results.append((r.text(72) == "< SPEED     SLOW > FIRE ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    g0 = r.w.gen
    r.frames(240)
    r.stage("rule 90 at random, SLOW, 240 frames", r.w.rule == 90)
    r.results.append((29 <= r.w.gen - g0 <= 31, f"{r.w.gen - g0} rows in 240 frames at SLOW"))
    r.pending = True
    r.press(reset=True)
    r.frames(120)
    r.stage("RESET: again from a fresh roll of the dice")
    r.results += om.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
