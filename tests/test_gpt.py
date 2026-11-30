"""Check the Tiny GPT room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_gpt.py

The room is driven with the joystick. After every letter it writes, the
dice, the title on the bench, the finished titles above it, the odds on the
status line and the attention bars under the bench must be
sims/gpt_model.py's: the same letters from the same whole-number sums and
the same dice, through seven slices.

Covered: temperature 0.7 and head 3's bars, as it starts; 1.5 and 0.5,
through a full page and its clearing; FIRST at S; head 1's bars; pause;
RESET; the text. Then the
model's own checks. Every frame 262 lines, no read or write out of bounds.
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
import gpt_model as gm              # noqa: E402

GS_NEW, GS_SHOW, GS_END = 0, 19, 20
BENCH, BARS = 40, 53


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.model = gm.Writer()
        self.compared = 0
        self.seen = 0               # the last step compared
        self.bad = []
        self.wipes = 0
        self.head = 2               # HEAD as last seen,
        self.mixed = -1             # and the step whose bars it was turned during: two heads' weights

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def steps(self):
        return self.z("GSTEP") | self.z("GSTEP", 1) << 8

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def bars(self, pic, t):
        """The height of the bar under each place 0 to t."""
        return [sum((4 * p, BARS - r) in pic for r in range(7)) for p in range(t + 1)]

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        if self.z("GROOM") != 1:
            return
        m = self.model
        if self.z("GHEAD") != self.head:
            self.head = self.z("GHEAD")
            self.mixed = self.steps() + 1
        if self.steps() < m.steps:                      # RESET: the dice were set again
            m = self.model = gm.Writer()
            self.seen = 0
        while m.steps < self.steps():
            m.tk = self.z("GTK")                        # TEMP, as the room's dice used it for this letter
            if m.g is None:
                m.first = self.z("GFL")                 # FIRST, as this title began with it
            lines = len(m.lines)
            m.step()
            if len(m.lines) < lines:
                self.wipes += 1
        if self.seen == self.steps() or self.z("GST") in (GS_NEW, GS_SHOW, GS_END) or self.z("GDIRTY"):
            return                                      # nothing new, or the screen is behind
        self.seen = self.steps()
        self.compared += 1
        got = {"dice": self.z("GRNG") | self.z("GRNG", 1) << 8,
               "bench": self.text(BENCH),
               "lines": [self.text(6 * i) for i in range(gm.LINES)],
               "odds": self.text(64)}
        want = {"dice": m.rng,
                "bench": (">" + m.cur).ljust(24),
                "lines": [(m.lines[i] if i < len(m.lines) else "").ljust(24) for i in range(gm.LINES)],
                "odds": "".join(f"{gm.symbol(t)} {p:3d}%  " for t, p in m.odds) if m.odds else " " * 24}
        if m.cur and m.att:
            want["bars"] = [min(7, e // 16) for e in m.att[self.z("GHEAD")]]
            want["bars"] += [0] * (24 - len(want["bars"]))
        else:
            want["bars"] = [0] * 24
        got["bars"] = self.bars(self.lab.picture(64), 23)
        if self.steps() <= self.mixed:
            del want["bars"]
        for k in want:
            if got[k] != want[k] and len(self.bad) < 5:
                self.bad.append((self.lab.n, m.steps, k, got[k], want[k]))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def stage(self, what):
        ok = not self.bad
        self.results.append((ok, f"{what}: {self.model.steps} steps, the model's dice, titles, odds and bars at each of "
                                 f"{self.compared} looks" + ("" if ok else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(12):
        lab.press("D")                      # the menu's thirteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 13 and lab.z("GROOM") == 0, "the menu's thirteenth room opens Tiny GPT's help page"))
    r.results.append((r.text(0) == "        TINY GPT        " and r.text(72) == "FIRE TO START           ",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    r.press(fire=True)

    start = lab.n
    r.frames(4000)
    per = (lab.n - start) / max(1, r.model.steps)
    r.stage("temperature 0.7")
    r.results.append((len(r.model.made) >= 2, "it wrote: " + " / ".join(r.model.made[:5])))
    r.results.append((per < 150, f"about {per / 60:.1f} seconds a letter"))
    r.results.append((r.text(72) == "< TEMP       0.7 > FIRE ", "the knob line: " + r.text(72)))

    r.press("U"); r.press("U")              # TEMP 1.5
    r.frames(2500)
    r.stage("temperature 1.5")
    r.press("D"); r.press("D"); r.press("D")    # 0.5
    r.frames(6000)
    r.stage("temperature 0.5, past a full page")
    r.results.append((r.wipes >= 1, f"a full page is cleared for the next title: {r.wipes} times"))

    r.press("R")                            # FIRST
    for _ in range(19):
        r.press("U")                        # S
    k = len(r.model.made)
    r.frames(5000)
    new = r.model.made[k + 1:]
    r.stage("FIRST at S")
    r.results.append((r.z("GFIRST") == 19 and new and all(t[0] == "S" for t in new),
                      "FIRST at S: " + " / ".join(new[:4])))
    r.results.append((r.text(72) == "< FIRST        S > FIRE ", "the knob line: " + r.text(72)))

    r.press("R"); r.press("D"); r.press("D")    # HEAD 1
    r.frames(1500)
    r.stage("head 1's bars")
    r.results.append((r.z("GHEAD") == 0, "HEAD 1, by joystick"))

    r.press(fire=True)                      # pause
    n = r.steps()
    r.frames(300)
    r.results.append((r.steps() == n, "fire pauses it"))
    r.press(fire=True)
    r.frames(300)
    r.press(reset=True)
    r.frames(1500)
    r.results.append((r.model.made and r.model.made[0] == gm.Writer(r.model.tk, 19).title() or r.model.steps < 30,
                      "RESET sets the dice again and clears the page"))
    r.stage("after RESET")

    r.results += gm.checks()                # from the model
    r.results.append((r.compared > 150, f"{r.compared} looks in all"))
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
