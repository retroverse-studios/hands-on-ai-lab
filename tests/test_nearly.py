"""Check the Nearly English room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_nearly.py

The room is driven with the joystick. Whenever it is between letters, the
ten lines of titles on the screen, the dice, the last three symbols and the
place on the page must be sims/nearly_model.py's: the same letters from the
same dice, read through the fourteen slices of tables.

Covered: looking back 2, slow; fast, through a full page and its clearing;
looking back 3, 0 and 1; FIRST at S; RESET; the text of the status and knob
lines. Then the model's own checks. Every frame 262 lines, no read or write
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
import nearly_model as nm           # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.model = nm.Writer()
        self.compared = 0
        self.bad = []
        self.wipes = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def picks(self):
        return self.z("NEPICK") | self.z("NEPICK", 1) << 8

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        if self.z("NEROOM") != 1:
            return
        m = self.model
        if self.picks() < m.picks:                      # RESET: the dice were set again
            m = self.model = nm.Writer(m.order, m.first)
        if (self.z("NEORD"), self.z("NEFIRST")) != (m.order, m.first):
            m.new_title()                               # a knob was turned
            m.order, m.first = self.z("NEORD"), self.z("NEFIRST")
        if m.line == nm.LINES and self.z("NELINE") == 0:
            m.wipe()
            self.wipes += 1
        while m.picks < self.picks():
            m.step()
        if self.z("NEST") or self.z("NEDIRTY") or self.z("NEJOB"):
            return                                      # a letter is half chosen, or the screen is behind
        got = [self.text(6 * i) for i in range(nm.LINES)]
        want = [line.ljust(nm.WIDTH) for line in m.lines]
        state = (self.z("NERNG") | self.z("NERNG", 1) << 8, (self.z("NEA"), self.z("NEB"), self.z("NEC")),
                 self.z("NELINE"), self.z("NECOL"))
        wanted = (m.rng, m.ctx, m.line, len(m.lines[m.line]) if m.line < nm.LINES else 0)
        self.compared += 1
        if (got != want or state != wanted) and len(self.bad) < 5:
            self.bad.append((self.lab.n, m.picks, state, wanted, [g for g, w in zip(got, want) if g != w][:2]))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def pause(self):
        """Fire, and wait for the letter in hand."""
        self.press(fire=True)
        for _ in range(200):
            self.frame()
            if not (self.z("NEST") or self.z("NEDIRTY") or self.z("NEJOB")):
                return

    def stage(self, what):
        ok = not self.bad
        self.results.append((ok, f"{what}: {self.model.picks} letters chosen, the page the model's on each of "
                                 f"{self.compared} looks" + ("" if ok else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(10):
        lab.press("D")                      # the menu's eleventh room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 11 and lab.z("NEROOM") == 0, "the menu's eleventh room opens Nearly English's help page"))
    r.press(fire=True)

    r.frames(400)
    r.stage("looking back 2, slow")
    made = list(r.model.made)
    r.results.append((len(made) >= 2, "it wrote: " + " / ".join(made[:4])))

    r.pause()
    ctx, x = r.model.last
    shown = "".join("-" if s == 0 else nm.ALPHA[s - 1] for s in ctx[1:])
    want = "AFTER " + " " + shown + " " + "COMES " + ("." if x == 0 else nm.ALPHA[x - 1]) + " " * 7
    r.results.append((r.text(64) == want and r.text(72) == "< LOOK BACK    2 > FIRE ",
                      "the text: " + r.text(64).rstrip() + " | " + r.text(72)))

    r.press("R"); r.press("R"); r.press("U")    # SPEED: fast
    r.press(fire=True)
    r.frames(1500)
    r.stage("fast")
    r.results.append((r.wipes >= 1, f"a full page stays a while and is cleared: {r.wipes} times so far"))

    for order, n in ((3, 500), (0, 300), (1, 300)):
        r.pause()
        r.press("L"); r.press("L")              # LOOK BACK
        while r.z("NEORD") != order:
            r.press("U" if order > r.z("NEORD") else "D")
        r.press("R"); r.press("R")              # (back to SPEED, to start from the same knob each time)
        k = len(r.model.made)
        r.press(fire=True)
        r.frames(n)
        r.stage(f"looking back {order}")
        r.results.append((True, f"looking back {order}: " + " / ".join(r.model.made[k + 1:k + 4])))

    r.pause()
    r.press("L")                                # FIRST
    for _ in range(19):
        r.press("U")                            # S
    k = len(r.model.made)
    r.press(fire=True)
    r.frames(500)
    new = r.model.made[k + 1:]
    r.stage("FIRST at S")
    r.results.append((r.z("NEFIRST") == 19 and new and all(t[0] == "S" for t in new),
                      "FIRST at S, looking back 1: " + " / ".join(new[:4])))

    r.press(reset=True)
    r.frames(200)
    r.results.append((r.model.picks < 120 and r.model.made[0] == nm.Writer(r.model.order, r.model.first).write(1)[0],
                      "RESET sets the dice again and clears the page: it begins " + r.model.made[0]))
    r.stage("after RESET")

    r.results += nm.checks()                # from the model
    r.results.append((r.compared > 400, f"{r.compared} looks at the page in all"))
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
