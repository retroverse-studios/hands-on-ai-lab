"""Check the Breeding room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_breed.py

The room is driven with the joystick, beside sims/breed_model.py. After
every push, once the room's work is done, the picture's top 64 rows dot for
dot, both lines of text, and all nine creatures' genes in the cartridge's
RAM must be the model's: the first brood, the stick round all nine cells, a
run of picks, the middle one picked again, a move while a brood is being
drawn, and RESET.
"""
import os, random, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "sims"))
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
from test_lab import Lab            # noqa: E402
import labtest                      # noqa: E402
import make_font                    # noqa: E402
import breed_model as bm            # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = None
        self.results = []
        self.slow = 0
        self.longest = 0
        self.idle = self.lab.sym["BRJ_IDLE"]

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=600):
        n = self.lab.n
        for _ in range(most):
            if (self.z("BRJOB") == self.idle and self.z("BRMARK") == self.z("BRCELL")
                    and self.z("BRDIRTY") == 0 and self.z("BRBUILT") == 0):
                self.longest = max(self.longest, self.lab.n - n)
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def push(self, what):
        if what == "F":
            self.lab.press(fire=True)
            self.m.pick()
        elif what == "X":
            self.lab.press(reset=True)
            self.m.reset()
        else:
            self.lab.press(what)
            self.m.move(what)
        self.settle()

    def look(self, what):
        m = self.m
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        pic = {(x, y) for (x, y) in self.lab.picture(64)}
        want = m.picture()
        if pic != want:
            bad.append(f"picture: {len(pic - want)} extra, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        ram = list(self.lab.m.e3ram[1][:81])
        genes = [v & 255 for g in m.genes for v in g]
        if ram != genes:
            cells = [c for c in range(9) if ram[9 * c:9 * c + 9] != genes[9 * c:9 * c + 9]]
            bad.append(f"genes of cells {cells} not the model's")
        if self.z("BRCELL") != m.cursor:
            bad.append(f"stick at {self.z('BRCELL')}, not {m.cursor}")
        self.results.append((not bad, f"{what}: " + self.text(64).strip() + " | " + self.text(72).strip()
                             + ("" if not bad else " -- " + "; ".join(bad[:3]))))
        return not bad


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "job", r.z("BRJOB"), "at", r.z("BRAT"))
        raise
    r.results.append((r.slow == 0, f"every push's work done within 600 frames: {r.slow} not"))
    r.results.append((r.longest < 240, f"the longest brood took {r.longest} frames, {r.longest / 60:.1f} seconds"))
    r.results += bm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    lab = r.lab
    lab.enter(28)                        # through the harbour's list, A to Z
    lab.frames(60)
    r.results.append((lab.z("room") == 28 and r.z("BRROOM") == 0, "the harbour's list opens Breeding's help page"))
    r.results.append((r.text(0) == bm.HELP[0] and r.text(72) == bm.HELP[9],
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(72).strip()))
    lab.press(fire=True)
    r.m = bm.Room()
    n = lab.n
    r.settle()
    r.look(f"the first brood, in {lab.n - n} frames")
    for d in "ULLDDRRUR":                # round every cell, and against the edges
        r.push(d)
    r.look("the stick round all nine cells, and back")
    rng = random.Random(7)
    for k in range(12):                  # a run of picks
        for d in rng.choice(["U", "D", "L", "R", "UL", "UR", "DL", "DR"]):
            r.push(d)
        r.push("F")
        r.look(f"pick {k + 1}")
    r.push("F")
    r.look("the middle one again: eight new children")
    for k in range(20):                  # deeper each time, then the fewest dots
        best = max(bm.CHILDREN, key=lambda c: (r.m.genes[c][8], -len(bm.creature(r.m.genes[c], c)), -c))
        go(r, best)
        r.push("F")
        if k % 5 == 4:
            r.look(f"the deepest child picked {k + 1} times, {len(bm.creature(r.m.genes[4], 4))} dots in the middle")
    r.results.append((r.m.genes[4][8] == bm.DMAX, f"which reaches depth {r.m.genes[4][8]}"))
    for k in range(15):                  # then the most dots
        best = max(bm.CHILDREN, key=lambda c: (r.m.genes[c][8], len(bm.creature(r.m.genes[c], c)), -c))
        go(r, best)
        r.push("F")
        if k % 5 == 4:
            r.look(f"then the most dots {k + 1} times: {len(bm.creature(r.m.genes[4], 4))} in the middle")
    lab.press(fire=True)                 # a move while the brood is being drawn
    r.m.pick()
    lab.press("D")
    r.m.move("D")
    r.settle()
    r.look("the stick moved while the brood was drawn")
    r.push("X")
    r.look("RESET: the first creature again, new children")


def go(r, cell):
    while r.m.cursor != cell:
        bc, br, cc, cr = cell % 3, cell // 3, r.m.cursor % 3, r.m.cursor // 3
        r.push("R" if bc > cc else "L" if bc < cc else "D" if br > cr else "U")


if __name__ == "__main__":
    main()
