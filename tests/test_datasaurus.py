"""Check the Datasaurus room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_datasaurus.py

The room is driven with the joystick through all thirteen sets. For each,
the cartridge's five sums must equal sims/datasaurus_model.py's to the last
bit, the five numbers it works out from them must be the model's, the text
must read them, and the picture must be the model's dot for dot.

Also: the numbers go blank while a set is added up; left goes back; the list
goes round at both ends; RESET returns to the dinosaur. Then the model's own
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
import datasaurus_model as dm       # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def num(self, name, size):
        return sum(self.z(name, i) << (8 * i) for i in range(size))

    def ready(self, limit=3000):
        """Run until the numbers are worked out and drawn. -> frames it took."""
        n = self.lab.n
        for _ in range(limit):
            self.lab.frame()
            if self.z("DREADY") and self.z("DJOB") == 0 and not (self.z("DLAB") | self.z("DNUMD")):
                return self.lab.n - n
        raise RuntimeError("the numbers never came")

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def check(self, i):
        """Set i, added up and shown. -> list of what is wrong."""
        name, pts = dm.SETS[i]
        want = dm.Stats(pts)
        bad = []
        if self.z("DSET") != i:
            bad.append(f"set {self.z('DSET')}")
        sums = (self.num("DSX", 3), self.num("DSY", 3), self.num("DSXX", 5), self.num("DSYY", 5), self.num("DSXY", 5))
        if sums != want.sums:
            bad.append(f"sums {sums}, the model's {want.sums}")
        got = (self.num("DMX", 2), self.num("DMY", 2), self.num("DDX", 2), self.num("DDY", 2),
               -self.z("DR") if self.z("DCS") else self.z("DR"))
        if got != (want.mean_x, want.mean_y, want.sd_x, want.sd_y, want.r):
            bad.append(f"numbers {got}")
        s = want.shown()
        lines = [self.text(56), self.text(64), self.text(72)]
        wanted = ["MEAN X" + f" {s[0]} " + "   Y" + f" {s[1]} " + "  ",
                  "SD   X" + f" {s[2]} " + "   Y" + f" {s[3]} " + "  ",
                  f"< {name:10s}" + "> R " + f" {s[4]} " + "  "]
        if lines != wanted:
            bad.append("text " + " | ".join(lines))
        pic, model = self.lab.picture(dm.ROWS), dm.picture(i)
        if pic != model:
            bad.append(f"picture: {len(pic - model)} extra dots, {len(model - pic)} missing")
        return bad


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(7):
        lab.press("D")                      # the menu's eighth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 8 and lab.z("DROOM") == 0, "the menu's eighth room opens Datasaurus's help page"))
    lab.press(fire=True)

    frames = [r.ready()]
    bad = r.check(0)
    r.results.append((not bad, "DINOSAUR: " + " | ".join(lab.text(row, make_font.G).strip() for row in (56, 64, 72))
                      + ("; BUT " + "; ".join(bad) if bad else "")))

    lab.press("R")                          # the next set
    lab.frames(12)
    blank = r.text(64)
    r.results.append((r.z("DREADY") == 0 and blank == "SD   X" + " " * 6 + "   Y" + " " * 8,
                      "while a set is being added up, the numbers are blank: '" + blank + "'"))
    wrong = []
    for i in range(1, len(dm.SETS)):
        if i > 1:
            lab.press("R" if i % 2 else "", fire=(i % 2 == 0))      # right and fire both go on a set
        frames.append(r.ready())
        wrong += [f"{dm.SETS[i][0]}: {b}" for b in r.check(i)]
    r.results.append((not wrong, f"the other {len(dm.SETS) - 1} sets: sums, numbers, text and picture all the model's, "
                                 f"and the numbers the same every time" + ("; BUT " + "; ".join(wrong[:4]) if wrong else "")))
    r.results.append((max(frames) < 150, f"a set takes {min(frames)} to {max(frames)} frames to add up and work out: "
                                         f"about {max(frames) / 60:.1f} seconds"))

    lab.press("R")
    r.ready()
    r.results.append((not r.check(0), "right from the last set comes round to the dinosaur"))
    lab.press("L")
    r.ready()
    r.results.append((not r.check(len(dm.SETS) - 1), "and left from the dinosaur to the last"))
    lab.press("L")
    r.ready()
    r.results.append((not r.check(len(dm.SETS) - 2), "left goes back a set"))
    lab.press(reset=True)
    r.ready()
    r.results.append((not r.check(0), "RESET: the dinosaur"))

    r.results += dm.checks()                # from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
