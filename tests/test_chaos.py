"""Check the Chaos game room in the cycle-exact 6507 (tools/vcs/vcs.py).

    python3 tests/test_chaos.py

The room is driven with the joystick, as a player would. After every frame
the model in sims/chaos_model.py is brought to the same count of dots, and
at each checkpoint the picture in the cartridge's RAM must be the model's,
dot for dot, and the moving dot in the same place to the last fraction.

Covered: 3 corners at SLOW and FAST; 4 corners with SAME TWICE at NO;
5 corners with JUMP at .62 (the multiply); a corner moved with the stick;
RESET. Then the room's moment as numbers, from the model. Every frame
262 lines, no read or write out of bounds, the stack clear of the variables.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "sims"))
from test_lab import Lab            # noqa: E402
import chaos_model as cm            # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.model = None
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def corners(self):
        return [(self.z("CX", i), self.z("CY", i)) for i in range(self.z("CN"))]

    def dots(self):
        b = [self.z("CDOTS", i) for i in range(3)]
        return sum(((v >> 4) * 10 + (v & 15)) * 100 ** i for i, v in enumerate(b))

    def sync(self):
        """Bring the model to the cartridge's count. A count gone back to 0
        is a fresh picture: the model starts again from the cartridge's knobs
        and corners, and keeps its dice, as the cartridge does."""
        d = self.dots()
        if self.model is None:
            self.model = cm.Chaos(self.z("CN"), self.z("CJUMP"), bool(self.z("CSAME")), self.corners())
        if d == 0 or d < self.model.dots:
            m = self.model
            m.n, m.jump, m.same = self.z("CN"), self.z("CJUMP"), bool(self.z("CSAME"))
            m.restart(self.corners())
        while self.model.dots < d:
            self.model.step()

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        if self.z("CST") == 1:
            self.sync()

    def press(self, stick="", fire=False, reset=False):
        for _ in range(3):
            self.frame(stick, fire, reset)
        for _ in range(3):
            self.frame()

    def run(self, frames):
        for _ in range(frames):
            self.frame()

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

    def check(self, what):
        while self.z("CCLEAR"):             # let a clearing finish
            self.frame()
        got, want = self.picture(), self.model.lit
        pos = (self.z("PXH") << 8 | self.z("PXL"), self.z("PYH") << 8 | self.z("PYL"))
        ok = got == want and pos == (self.model.px, self.model.py)
        detail = f"{self.dots()} dots, {len(got)} lit"
        if got != want:
            detail += f"; {len(got - want)} extra, {len(want - got)} missing"
        if pos != (self.model.px, self.model.py):
            detail += f"; the dot is at {pos}, the model's at {(self.model.px, self.model.py)}"
        self.results.append((ok, f"{what}: the picture is the model's ({detail})"))


def main():
    r = Room()
    lab = r.lab
    for _ in range(30):
        lab.frame()
    lab.press("D")                          # the menu's second line
    lab.press(fire=True)
    for _ in range(40):
        lab.frame()
    r.results.append((lab.z("room") == 2 and lab.z("CST") == 0, "the menu's second line opens the Chaos game's help page"))
    r.press(fire=True)                      # into the room, running
    r.run(60)                               # past the clearing
    before = r.dots()
    r.run(600)
    r.check("3 corners, jump 1/2, SLOW")
    slow = r.dots() - before
    r.results.append((slow == 600, f"SLOW is a dot a frame: {slow} dots in 600 frames"))

    r.press(fire=True)                      # pause
    for _ in range(3):
        r.press("R")                        # to SPEED
    r.press("U")                            # FAST
    r.press(fire=True)
    before = r.dots()
    r.run(300)
    r.check("the same, FAST")
    r.results.append((r.dots() - before > 1500, f"FAST: {r.dots() - before} dots in 300 frames"))

    r.press(fire=True)                      # pause; CORNERS 4, SAME TWICE NO
    for _ in range(3):
        r.press("L")
    r.press("U")
    r.press("R"); r.press("R")
    r.press("D")
    r.press(fire=True)
    r.run(400)
    ok = (r.z("CN"), r.z("CSAME")) == (4, 0)
    r.results.append((ok, f"the knobs by joystick: CORNERS {r.z('CN')}, SAME TWICE {'YES' if r.z('CSAME') else 'NO'}"))
    r.check("4 corners, never the same twice")

    r.press(fire=True)                      # pause; CORNERS 5, JUMP .62, SAME TWICE YES
    r.press("L"); r.press("L")
    r.press("U")
    r.press("R")
    r.press("U"); r.press("U")
    r.press("R")
    r.press("U")
    r.press(fire=True)
    r.run(400)
    ok = (r.z("CN"), r.z("CJUMP"), r.z("CSAME")) == (5, 2, 1)
    r.results.append((ok, f"CORNERS {r.z('CN')}, JUMP {['1/2', '2/3', '.62'][r.z('CJUMP')]}"))
    r.check("5 corners, jump .62, by the multiply")

    was = r.corners()[0]                    # move corner 1 with the stick while it runs
    for _ in range(16):
        r.frame("RD")
    now = r.corners()[0]
    r.results.append((now == (was[0] + 8, was[1] + 8), f"16 frames of stick moved corner 1 from {was} to {now}"))
    held = r.dots()
    r.run(10)
    r.results.append((r.dots() == held, "no dots while a corner is being moved"))
    r.run(200)
    r.check("after the corner moved, a fresh picture")
    row = r.z("cur")
    r.results.append((row in (0xFF, 79 - now[1]), f"the cursor is on the moved corner's row, or blinked off"))

    r.press(reset=True)
    r.run(100)
    r.results.append((r.corners() == cm.default_corners(5), "RESET puts the corners back"))
    r.check("after RESET")

    r.results += cm.checks()                # the moment, from the model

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
