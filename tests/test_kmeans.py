"""Check the K-Means Stepper room in the cycle-exact 6507 (tools/vcs/vcs.py).

    python3 tests/test_kmeans.py

The room is driven with the joystick. After every step the cartridge's
centres, groups, counts and total distance must equal sims/kmeans_model.py's,
and its picture (points, spokes, marks) must be the model's dot for dot.

Covered: K 3 from start A and from start B, a step at a time, to convergence;
that the two disagree on 10 of 60 points; K 5 from start B and K 2 from
start C with AUTO; RESET. Then the room's moment as numbers, from the model.
Every frame 262 lines, no read or write out of bounds.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "sims"))
from test_lab import Lab            # noqa: E402
import kmeans_model as km           # noqa: E402

PHASE = {"assign": 0, "move": 1}


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def idle(self, limit=2000):
        """Run until no job is under way and no text waits to be drawn."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("KJOB") == 0 and self.z("KDIRTY") == 0:
                return
        raise RuntimeError("the room never came to rest")

    def groups(self):
        out = []
        for i in range(60):
            b = self.z("KA", i // 2)
            out.append((b >> 4) if i & 1 else (b & 15))
        return out

    def picture(self):
        ram = self.lab.m.e3ram[0]
        lit = set()
        for n in range(12):
            base = (n // 3) * 256 + (n % 3) * 81
            for row in range(64):
                b = ram[base + 79 - row]
                for bit in range(8):
                    if b & (0x80 >> bit):
                        lit.add((n * 8 + bit, row))
        return lit

    def check(self, model, what):
        k = self.z("KK")
        cents = [(self.z("KCX", i), self.z("KCY", i)) for i in range(k)]
        problems = []
        if cents != model.cents:
            problems.append(f"centres {cents}, the model's {model.cents}")
        if model.assign is not None and self.groups() != model.assign:
            problems.append("the groups differ")
        if model.assign is None and any(g != 15 for g in self.groups()):
            problems.append("groups before any assign")
        tot = self.z("KTOT") | self.z("KTOT", 1) << 8
        if tot != model.total:
            problems.append(f"total {tot}, the model's {model.total}")
        if model.assign is not None and self.z("KMOVED") != model.moved:
            problems.append(f"moved {self.z('KMOVED')}, the model's {model.moved}")
        if self.z("KITER") != model.iters:
            problems.append(f"{self.z('KITER')} assigns, the model's {model.iters}")
        want_phase = 2 if model.converged else PHASE[model.phase]
        if self.z("KPHASE") != want_phase:
            problems.append(f"phase {self.z('KPHASE')}, wanted {want_phase}")
        got, want = self.picture(), model.picture()
        if got != want:
            problems.append(f"picture: {len(got - want)} extra dots, {len(want - got)} missing")
        self.results.append((not problems, what + (": " + "; ".join(problems) if problems else "")))
        return not problems

    def stepped(self, k, start, what):
        """Step by fire to convergence, checking after every step."""
        model = km.KMeans(k, start)
        ok = self.check(model, f"{what}: the fresh picture")
        steps = 0
        while not model.converged and steps < 30:
            self.press(fire=True)
            self.idle()
            model.step()
            steps += 1
            ok &= self.check(model, f"{what}: after step {steps}")
        self.results = [r for r in self.results if not (r[0] and what in r[1])]     # one line when all pass
        self.results.append((ok, f"{what}: {steps} steps, each equal to the model's in state and picture; "
                                 f"groups {model.sizes()}, distance {model.shown() / 100:.2f}"))
        return model


def main():
    r = Room()
    lab = r.lab
    for _ in range(30):
        lab.frame()
    lab.press("D"); lab.press("D")          # the menu's third line
    lab.press(fire=True)
    for _ in range(60):
        lab.frame()
    r.results.append((lab.z("room") == 3 and lab.z("KST") == 0, "the menu's third line opens the K-Means Stepper's help page"))
    r.press(fire=True)
    r.idle()

    a = r.stepped(3, "A", "K 3, start A")
    groups_a = r.groups()
    r.press("R")                            # the START knob
    r.press("U")                            # B
    r.idle()
    b = r.stepped(3, "B", "K 3, start B")
    d = km.disagree(groups_a, r.groups(), 3)
    r.results.append((d == 10, f"on the cartridge, the two converged answers disagree on {d} of 60 points"))

    r.press("L")                            # K 5, AUTO yes: it runs by itself
    r.press("U"); r.press("U")
    r.press("R"); r.press("R")
    r.press("U")
    for _ in range(4000):
        lab.frame()
        if r.z("KPHASE") == 2:
            break
    r.idle()
    r.check(km.KMeans(5, "B").run(), "K 5, start B, by AUTO, converged")

    r.press("L")                            # START C, then K 2
    r.press("U")
    r.press("L")
    for _ in range(3):
        r.press("D")
    for _ in range(4000):
        lab.frame()
        if r.z("KPHASE") == 2 and r.z("KK") == 2:
            break
    r.idle()
    r.check(km.KMeans(2, "C").run(), "K 2, start C, by AUTO, converged")

    r.press("R"); r.press("R")              # AUTO off, then RESET
    r.press("D")
    r.press(reset=True)
    r.idle()
    r.check(km.KMeans(2, "C"), "RESET: a fresh picture, nothing assigned")

    r.results += km.checks()                # the moment, from the model

    m = lab.m
    r.results.append((not lab.bad_frames, f"{lab.n} frames, all 262 lines"
                      + (f"; NOT: {lab.bad_frames[:5]}" if lab.bad_frames else "")))
    r.results.append((not m.bad_reads and not m.bad_writes,
                      f"reads and writes in bounds ({len(m.bad_reads)} bad reads, {len(m.bad_writes)} bad writes)"))
    r.results.append((m.sp_low + 1 >= lab.sym["ZPEND"],
                      f"the stack's lowest byte ${m.sp_low + 1:02X}, the deepest variables end below ${lab.sym['ZPEND']:02X}"))
    ok = True
    for good, text in r.results:
        print(("  ok    " if good else "  FAIL  ") + text)
        ok &= good
    print("ALL PASS" if ok else "SOMETHING FAILED")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
