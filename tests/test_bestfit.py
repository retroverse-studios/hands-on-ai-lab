"""Check the Best fit room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_bestfit.py

The room is driven with the joystick. The machine's line, which the
cartridge works out for itself from the points, must be
sims/bestfit_model.py's, sum for sum. Then, for every line the test sets,
the squares' total area must be the model's and the picture (points, line,
squares, and the machine's line when shown) must be the model's dot for dot.

Covered: the level line the room opens on; an end moved a push at a time,
first with no squares and then with them; both ends moved with the stick
held, to the machine's own line, which matches its area; the machine's line
shown and hidden; an end at its limit; RESET; the text. Then the model's own
checks. Every frame 262 lines, no read or write out of bounds.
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
import bestfit_model as bf          # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def num(self, name, size=2):
        return sum(self.z(name, i) << (8 * i) for i in range(size))

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def drawn(self, limit=3000):
        """Run until the line is drawn and its area is shown, squares or not."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("BFJOB") == 0 and self.z("BFDIRTY") == 0:
                return
        raise RuntimeError("the room never came to rest")

    def rest(self, limit=3000):
        """Run until the squares are drawn too."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("BFJOB") == 0 and self.z("BFDIRTY") == 0 and self.z("BFSQ") == 1:
                return
        raise RuntimeError("the squares never came")

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def problems(self, squares=True):
        model = bf.BestFit(self.z("BFL"), self.z("BFR"), bool(self.z("BFSHOW")), squares)
        bad = []
        if self.num("BFYOURS") != model.area():
            bad.append(f"area {self.num('BFYOURS')}, the model's {model.area()}")
        if self.num("BFBEST") != bf.MACHINE.area:
            bad.append(f"best {self.num('BFBEST')}")
        got, want = self.lab.picture(bf.H), model.picture()
        if got != want:
            bad.append(f"picture: {len(got - want)} extra dots, {len(want - got)} missing")
        return bad

    def check(self, what, squares=True, ends=None):
        bad = self.problems(squares)
        here = (self.z("BFL"), self.z("BFR"))
        if ends and here != ends:
            bad.append(f"ends {here}")
        self.results.append((not bad, f"{what}: ends {here[0]} and {here[1]}, area {self.num('BFYOURS')}"
                             + ("; BUT " + "; ".join(bad) if bad else "")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(8):
        lab.press("D")                      # the menu's ninth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 9 and lab.z("BFROOM") == 0, "the menu's ninth room opens Best fit's help page"))
    lab.press(fire=True)
    r.rest()

    m = bf.MACHINE
    sums = (r.z("BFSH"), r.num("BFSY"), r.num("BFSHH"), r.num("BFSHY"))
    mid = (r.num("BFXX", 3), r.num("BFXY", 3))
    r.results.append((sums == m.sums and mid == m.s and (r.z("BFMA"), r.z("BFMB")) == (m.left, m.right)
                      and r.num("BFBEST") == m.area,
                      f"the machine's line, worked out on the cartridge: sums {sums}, then {mid}, "
                      f"ends {r.z('BFMA')} and {r.z('BFMB')}, area {r.num('BFBEST')}"))
    r.check("the level line it opens on, with its squares", ends=(59, 59))
    lines = [r.text(64), r.text(72)]
    want = ["YOURS " + " 2014 " + "BEST  " + "  108 ", "< LEFT      " + "  59" + " > FIRE "]
    r.results.append((lines == want, "the text: " + " | ".join(lines)))

    r.press("D")                            # the left end down a point of score
    r.drawn()
    r.check("a push down: the line moves and the squares go", squares=False, ends=(58, 59))
    r.rest()
    r.check("left alone a third of a second, the squares come back", ends=(58, 59))

    for _ in range(600):                    # the stick held: down to the machine's left end
        if r.z("BFL") == m.left:
            break
        lab.frame("D")
    r.rest()
    r.press("R")                            # the right end
    for _ in range(600):
        if r.z("BFR") == m.right:
            break
        lab.frame("U")
    r.rest()
    r.check("both ends moved with the stick held, to the machine's line", ends=(m.left, m.right))
    r.results.append((r.num("BFYOURS") == r.num("BFBEST") == 108,
                      "there the player's area is the machine's, 108: matched, and nothing beats it"))

    r.press("U"); r.press("U")              # the right end two up, so the two lines part
    r.rest()
    r.press(fire=True)                      # show the machine's line
    r.rest()
    r.results.append((r.z("BFSHOW") == 1, "fire shows the machine's line"))
    r.check("with the machine's line dotted beside the player's", ends=(m.left, m.right + 2))
    r.press(fire=True)
    r.rest()
    r.check("fire again hides it", ends=(m.left, m.right + 2))

    r.press("L")                            # the left end, down to its limit
    for _ in range(900):
        lab.frame("D")
        if r.z("BFL") == bf.LO:
            break
    lab.frames(40, ) if False else None
    for _ in range(40):
        lab.frame("D")
    r.rest()
    r.check("an end stops at 30", ends=(bf.LO, m.right + 2))

    r.press(reset=True)
    r.rest()
    r.check("RESET: the level line again", ends=(59, 59))

    r.results += bf.checks()                # from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
