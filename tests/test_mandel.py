"""Check the Mandelbrot room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_mandel.py

The room is driven with the joystick. Every time it is between dots, the
picture so far and the count of multiplies must be sims/mandel_model.py's:
the same dots from the same 16-bit sums, and the same number of multiplies
to get them.

Covered: the whole set, plain, for a while; then with KNOWN and MIRROR, to
the end, where the picture is the plain one's dot for dot for a third of the
multiplies; bands; a zoomed view at high detail and a low limit; pause; the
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
        k = self.knobs()
        if m is None or k != (m.view, m.limit, m.use_known, m.mirror, m.bands, m.fine) or self.mults() < m.count.mults:
            m = self.model = mb.Mandel(*k)                  # a knob was turned, or RESET: the picture starts again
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
    r.results.append((r.text(0) == "       MANDELBROT       " and r.text(56) == "THE SAME FOR LESS WORK  ",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(56).strip()))
    r.press(fire=True)

    r.frames(600)
    r.stage("the whole set, plain, for ten seconds")
    rate = r.mults() / 600
    r.results.append((rate > 5, f"about {rate * 60:.0f} multiplies a second"))

    r.press(fire=True)                      # pause
    r.frames(10)
    before = r.mults()
    r.frames(40)
    r.results.append((r.mults() == before, "fire pauses it"))
    r.press(fire=True)

    for _ in range(3):
        r.press("R")                        # KNOWN
    r.press("U")
    r.press("R"); r.press("U")              # MIRROR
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
    want = f"MULTS {r.mults():6d}  SECS{secs:3d} " + "  "
    r.results.append((r.text(64) == want and r.text(72) == "< MIRROR     YES > FIRE ",
                      "the text: " + r.text(64) + " | " + r.text(72)))

    r.press("R"); r.press("U")              # SHADE: bands
    r.frames(300)
    r.stage("bands")
    r.press("R"); r.press("U")              # VIEW: SEAHORSE
    r.press("R"); r.press("U")              # DETAIL: high
    r.press("R"); r.press("D")              # LIMIT 8
    r.frames(400)
    r.results.append((r.knobs() == (1, 0, True, True, True, True), "SEAHORSE, high detail, LIMIT 8, by joystick"))
    r.stage("a zoomed view, a dot at a time")
    r.press(reset=True)
    r.frames(120)
    r.stage("RESET starts the picture again")

    r.results += mb.checks()                # from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
