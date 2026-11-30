"""Check the Mandelbrot room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_mandel.py

The room is driven with the joystick. Every time it is between dots, the
picture so far and the count of multiplies must be sims/mandel_model.py's:
the same dots from the same 16-bit sums, and the same number of multiplies
to get them.

Covered: the whole set, plain, for a while; fire held, a pause; then with
KNOWN and MIRROR, to the end, where the picture is the plain one's dot for
dot for a third of the multiplies; eight zooms on the cursor, each view the
model's, the eighth at the smallest step; VIEW back out; bands; a fixed view
at high detail and a low limit, zoomed once; RESET; the text. Then the
model's own checks. Every frame 262 lines, no read or write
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
import mandel_model as mb           # noqa: E402

MS_NEW, MS_DONE = 0, 9


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.model = None
        self.compared = 0
        self.bad = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def mults(self):
        return self.z("MBMUL") | self.z("MBMUL", 1) << 8 | self.z("MBMUL", 2) << 16

    def place(self):
        s16 = lambda v: v - 65536 if v >= 32768 else v
        return (s16(self.z("MBVX0") | self.z("MBVX0", 1) << 8), s16(self.z("MBVY0") | self.z("MBVY0", 1) << 8),
                self.z("MBVSX"), self.z("MBVSY"))

    def knobs(self):
        return (self.z("MBVIEW"), self.z("MBLIMK"), bool(self.z("MBKNOWN")), bool(self.z("MBMIRR")),
                bool(self.z("MBBAND")), bool(self.z("MBFINE")))

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        if self.z("MBROOM") != 1 or self.z("MBJOB"):
            return
        m = self.model
        k, place = self.knobs(), self.place()
        if (m is None or k != (m.view, m.limit, m.use_known, m.mirror, m.bands, m.fine) or place != m.place
                or self.mults() < m.count.mults):
            m = self.model = mb.Mandel(*k, place=place)     # a knob, a zoom or RESET: the picture starts again
        st = self.z("MBST")
        while not m.done and (m.row, m.col) != (self.z("MBROW"), self.z("MBCOL")):
            m.dot()                                         # the dots before the one being worked out
        if st == MS_DONE:
            while m.dot():
                pass
        self.compared += 1
        pic = self.lab.picture(mb.H)
        between = st in (MS_NEW, MS_DONE)                   # only between dots is the count a whole number of dots'
        if (pic != m.lit or (between and self.mults() != m.count.mults)) and len(self.bad) < 4:
            self.bad.append((self.lab.n, (m.row, m.col), self.mults(), m.count.mults,
                             len(pic - m.lit), len(m.lit - pic)))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        """Fire held for most of a second: a pause."""
        self.frames(45, fire=True)
        self.frames(3)

    def goto(self, col, row):
        """The cursor to a dot, by stick, a dot a frame."""
        for _ in range(200):
            c, w = self.z("MBCC"), self.z("MBCR")
            if (c, w) == (col, row):
                return True
            self.frame("R" if c < col else "L" if c > col else "D" if w < row else "U")
        return False

    def stage(self, what):
        ok = not self.bad
        m = self.model
        self.results.append((ok, f"{what}: to row {m.row}, {m.count.mults:,} multiplies, the model's picture and count "
                                 f"at each of {self.compared} looks" + ("" if ok else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(11):
        lab.press("D")                      # the menu's twelfth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 12 and lab.z("MBROOM") == 0, "the menu's twelfth room opens Mandelbrot's help page"))
    r.results.append((r.text(0) == "       MANDELBROT       " and r.text(48) == "MOVE THE DOT, FIRE: ZOOM",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.press(fire=True)

    r.frames(600)
    r.stage("the whole set, plain, for ten seconds")
    rate = r.mults() / 600
    r.results.append((rate > 5, f"about {rate * 60:.0f} multiplies a second"))
    r.results.append((lab.z("cur") == 79 - 32 and r.z("MBZ") == 0, "the cursor in the middle, not zoomed"))

    r.hold()                                # pause
    before = r.mults()
    r.frames(40)
    r.results.append((r.mults() == before and r.z("MBRUN") == 0 and r.place() == mb.VIEWS[0][1:],
                      "fire held pauses it, and does not zoom"))
    for _ in range(3):
        r.press("R")                        # KNOWN
    r.press("U")
    r.press("R"); r.press("U")              # MIRROR
    r.results.append((r.z("MBRUN") == 0, "turning knobs leaves it paused"))
    r.press(fire=True)                      # go on
    r.results.append((r.z("MBRUN") == 1 and r.place() == mb.VIEWS[0][1:], "a tap of fire goes on, and does not zoom"))
    for _ in range(4000):
        r.frame()
        if r.z("MBST") == MS_DONE:
            break
    r.frames(30)
    secs = (r.z("MBSEC", 1) & 15) * 100 + (r.z("MBSEC") >> 4) * 10 + (r.z("MBSEC") & 15)
    plain = mb.Mandel(0, 1).run()
    r.stage("with KNOWN and MIRROR, to the end")
    r.results.append((r.z("MBST") == MS_DONE and lab.picture(mb.H) == plain.lit and r.mults() * 3 < plain.count.mults,
                      f"the finished picture is the plain one's dot for dot: {r.mults():,} multiplies in {secs} seconds, "
                      f"where plain takes {plain.count.mults:,}"))
    want = f"MULTS {r.mults():6d} SECS {secs:3d} " + "  "
    r.results.append((r.text(64) == want and r.text(72) == "< MIRROR     YES > FIRE ",
                      "the text: " + r.text(64) + " | " + r.text(72)))

    place, moved, places = mb.VIEWS[0][1:], True, []
    for col, row in mb.ZOOMS:               # eight zooms into the seahorse valley
        moved &= r.goto(col, row)
        r.frames(20)
        r.press(fire=True)
        place = mb.zoom(place, col, row)
        places.append((r.place(), place, r.z("MBCC"), r.z("MBCR")))
        r.frames(20)
    r.results.append((moved and all(got == want and (c, w) == (48, 32) for got, want, c, w in places),
                      f"eight taps of fire, eight zooms on the cursor, each the model's view, and the cursor back in the middle: "
                      f"steps {[p[0][2] for p in places]}"))
    r.results.append((r.z("MBZ") == 7, f"seven times closer, and the eighth only moved: ZOOM {r.z('MBZ')}"))
    r.frames(600)
    r.stage("zoomed in seven times")
    r.hold()
    for _ in range(4):
        r.press("L")                        # back to VIEW
    r.results.append((r.text(72) == "< VIEW ZOOM    7 > FIRE ", "the knob line: " + r.text(72)))
    r.press("U")
    r.results.append((r.z("MBZ") == 0 and r.place() == mb.VIEWS[0][1:] and r.z("MBVIEW") == 0
                      and r.text(72) == "< VIEW WHOLE     > FIRE ",
                      "up on VIEW goes back out to the whole set: " + r.text(72)))

    r.press("L"); r.press("U")              # SHADE: bands
    r.press(fire=True)
    r.frames(300)
    r.stage("bands")
    r.hold()
    r.press("R"); r.press("U")              # VIEW: SEAHORSE
    r.press("R"); r.press("U")              # DETAIL: high
    r.press("R"); r.press("D")              # LIMIT 8
    r.press(fire=True)
    r.frames(300)
    r.results.append((r.knobs() == (1, 0, True, True, True, True), "SEAHORSE, high detail, LIMIT 8, by joystick"))
    r.stage("a fixed view, a dot at a time")
    r.goto(20, 50)
    r.press(fire=True)
    want = mb.zoom(mb.VIEWS[1][1:], 20, 50)
    r.frames(300)
    r.results.append((r.place() == want and want[2:] == (6, 7), f"zoomed once from it: {r.place()}"))
    r.stage("and zoomed")
    r.press(reset=True)
    r.frames(120)
    r.results.append((r.place() == mb.VIEWS[1][1:] and r.z("MBZ") == 0, "RESET goes back to the view, not zoomed"))
    r.stage("RESET starts the picture again")

    r.results += mb.checks()                # from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
