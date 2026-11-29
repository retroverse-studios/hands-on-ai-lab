"""Check the K-Means Stepper room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_kmeans.py

The room is driven with the joystick. After every step the cartridge's
points, centres, groups, counts and total distance must equal
sims/kmeans_model.py's, and its picture (each point as its group's mark, the
centres' tracks and their marks) must be the model's dot for dot.

Covered: TOY at K 3 from start A and from start B, a step at a time, and
that the two disagree on 10 of 60 points; THREE, FOUR and BANDS by AUTO;
centres placed with the stick, then stepped; points placed with the stick,
then stepped; RESET; the text. Then the room's moments as numbers, from the
model. Every frame 262 lines, no read or write out of bounds.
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
import kmeans_model as km           # noqa: E402

PHASE = {"assign": 0, "move": 1}
GRP, PY = 128, 64                   # where the groups and the rows are in the room's RAM


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def ram(self, off, page=0):
        return self.lab.m.e3ram[1][page * 256 + off]

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def idle(self, limit=4000):
        """Run until no job is under way and no text waits to be drawn."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("KJOB") == 0 and self.z("KDIRTY") == 0:
                return
        raise RuntimeError("the room never came to rest")

    def groups(self):
        return [self.ram(GRP + i) for i in range(self.z("KN"))]

    def problems(self, model):
        out = []
        n = self.z("KN")
        pts = [(self.ram(i), self.ram(PY + i)) for i in range(n)]
        if pts != model.points:
            out.append(f"{n} points, not the model's {len(model.points)}" if n != len(model.points)
                       else "the points differ")
        k = self.z("KK")
        cents = [(self.z("KCX", i), self.z("KCY", i)) for i in range(k)]
        if cents != model.cents:
            out.append(f"centres {cents}, the model's {model.cents}")
        if model.assign is not None and self.groups() != model.assign:
            out.append("the groups differ")
        if model.assign is None and any(g != 255 for g in self.groups()):
            out.append("groups before any assign")
        tot = self.z("KTOT") | self.z("KTOT", 1) << 8
        if tot != model.total:
            out.append(f"total {tot}, the model's {model.total}")
        if model.assign is not None and self.z("KMOVED") != model.moved:
            out.append(f"moved {self.z('KMOVED')}, the model's {model.moved}")
        if self.z("KITER") != model.iters:
            out.append(f"{self.z('KITER')} assigns, the model's {model.iters}")
        want_phase = 2 if model.converged else PHASE[model.phase]
        if self.z("KPHASE") != want_phase:
            out.append(f"phase {self.z('KPHASE')}, wanted {want_phase}")
        got, want = self.lab.picture(64), model.picture()
        if got != want:
            out.append(f"picture: {len(got - want)} extra dots, {len(want - got)} missing")
        return out

    def check(self, model, what):
        self.idle()
        bad = self.problems(model)
        self.results.append((not bad, what + ("; BUT " + "; ".join(bad) if bad else "")))
        return not bad

    def stepped(self, model, what):
        """Step by fire to convergence, checking after every step."""
        self.idle()
        bad = [f"fresh: {b}" for b in self.problems(model)]
        steps = 0
        while not model.converged and steps < 40:
            self.press(fire=True)
            self.idle()
            model.step()
            steps += 1
            bad += [f"step {steps}: {b}" for b in self.problems(model)]
        self.results.append((not bad, f"{what}: {steps} steps, each equal to the model's in state and picture; "
                                      f"groups {model.sizes()}, distance {model.shown() / 100:.2f}"
                             + ("; BUT " + "; ".join(bad[:4]) if bad else "")))
        return model

    def auto(self, model, what):
        """With AUTO on: wait for it to converge, then check."""
        for _ in range(6000):
            self.lab.frame()
            if self.z("KPHASE") == 2 and self.z("KJOB") == 0:
                break
        model.run()
        self.check(model, f"{what}, by AUTO: converged after {model.iters} assigns, groups {model.sizes()}")

    def go(self, x, y):
        """Move the placing cursor, a push a step."""
        while self.z("KCUX") != x:
            self.press("R" if x > self.z("KCUX") else "L")
        while self.z("KCUY") != y:
            self.press("D" if y > self.z("KCUY") else "U")

    def text(self, row):
        return self.lab.text(row, make_font.G)


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    lab.press("D"); lab.press("D")          # the menu's third line
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 3 and lab.z("KST") == 0, "the menu's third line opens the K-Means Stepper's help page"))
    r.press(fire=True)

    # The knobs, left to right: SET, K, START, AUTO.
    r.stepped(km.KMeans(3, "A"), "TOY, K 3, start A")
    groups_a = r.groups()
    line = r.text(64)
    r.results.append((line.startswith("CONVERGED   DIST  6.15"), "the status line: " + line))
    r.press("R"); r.press("R")              # START
    r.press("U")                            # B
    r.stepped(km.KMeans(3, "B"), "TOY, K 3, start B")
    d = km.disagree(groups_a, r.groups(), 3)
    r.results.append((d == 10, f"on the cartridge, the two converged answers disagree on {d} of 60 points"))

    r.press("U")                            # START C
    r.press("R"); r.press("U")              # AUTO yes
    r.press("R"); r.press("U"); r.press("U")    # SET: THREE
    r.auto(km.KMeans(3, "C", "THREE"), "THREE, K 3, start C")
    r.press("U")                            # SET: FOUR
    r.press("R"); r.press("U")              # K 4
    r.auto(km.KMeans(4, "C", "FOUR"), "FOUR, K 4, start C")
    r.press("L"); r.press("U")              # SET: BANDS
    r.press("R"); r.press("D"); r.press("D")    # K 2
    r.auto(km.KMeans(2, "C", "BANDS"), "BANDS, K 2, start C")
    r.results.append((r.text(72) == "< K            2 > FIRE ", "the knob line: " + r.text(72)))

    # Centres by hand: one in each band.
    r.press("L"); r.press("L"); r.press("D")    # AUTO off
    r.press("L")                            # START
    r.press("U")                            # OWN: the player places them
    r.idle()
    r.results.append((r.z("KMODE") == 1 and lab.z("cur") != 0xFF
                      and r.text(64).startswith("CENTRE 1/2") and r.text(72) == "STICK MOVES FIRE: DROP  ",
                      "START OWN: the cursor comes on, and the text reads " + r.text(64).strip() + " | " + r.text(72)))
    cents = []
    for x, y in ((48, 22), (48, 41)):
        r.go(x, y)
        r.press(fire=True)
        r.idle()
        cents.append(km.place(x, y))
    r.results.append((r.z("KMODE") == 0 and lab.z("cur") == 0xFF, "two drops, and the stepper is back"))
    m = r.stepped(km.KMeans(2, "OWN", "BANDS", cents), "BANDS with a centre placed in each band")
    r.results.append((km.disagree(m.assign, km.truth("BANDS"), 2) <= 2,
                      f"from there it keeps the two bands: {km.disagree(m.assign, km.truth('BANDS'), 2)} points in the wrong one"))

    # Points by hand: two little clumps.
    r.press("L"); r.press("L")              # SET
    r.press("U")                            # OWN: the player places them
    r.idle()
    r.results.append((r.z("KMODE") == 2 and r.z("KN") == 0 and not lab.picture(64)
                      and r.text(72) == "FIRE: POINT HOLD: DONE  ",
                      "SET OWN: an empty picture, and the text reads " + r.text(72)))
    spots = [(20, 20), (22, 23), (18, 24), (24, 19), (70, 44), (72, 41), (68, 45), (74, 46), (71, 48)]
    for x, y in spots:
        r.go(x, y)
        r.press(fire=True)
        r.idle()
    r.results.append((r.z("KN") == len(spots) and r.text(64).startswith(" 9 POINTS"),
                      f"nine taps of fire place {r.z('KN')} points: " + r.text(64).strip()))
    for _ in range(60):
        lab.frame(fire=True)                # fire held still: done
    lab.frames(3)
    r.idle()
    mine = [km.place(x, y) for x, y in spots]
    r.results.append((r.z("KMODE") == 0, "fire held still ends the placing"))
    r.stepped(km.KMeans(2, "OWN", mine, cents), "nine points of the player's own, the centres where they were placed")

    r.press(reset=True)
    r.check(km.KMeans(2, "OWN", mine, cents), "RESET: the same points and starts, nothing assigned")

    r.results += km.checks()                # the moments, from the model
    m = lab.m
    r.results.append((not lab.bad_frames, f"{lab.n} frames, all 262 lines"
                      + (f"; NOT: {lab.bad_frames[:5]}" if lab.bad_frames else "")))
    r.results.append((not m.bad_reads and not m.bad_writes,
                      f"reads and writes in bounds ({len(m.bad_reads)} bad reads, {len(m.bad_writes)} bad writes)"))
    end = lab.sym["KMEANSZP_END"]           # this room calls deeper than most, through its second slice
    r.results.append((m.sp_low + 1 >= end,
                      f"the stack's lowest byte ${m.sp_low + 1:02X}, this room's variables end below ${end:02X}"))
    labtest.report(r.results)


if __name__ == "__main__":
    main()
