"""Check the Flock room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_flock.py

The room is driven with the joystick. After every frame the model in
sims/flock_model.py takes the turns the cartridge has taken, with the same
knobs and the hawk in the same place, and every bird's place, fractions
and speed must be equal, and the picture dot for dot.

Covered: the flock left alone; the hawk steered into it; ALIGN at 0;
SIGHT far and SPEED fast; SEPARATE at 0; RESET. Then the room's moment as
numbers, from the model. Every frame 262 lines, no read or write out of bounds.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "sims"))
from test_lab import Lab            # noqa: E402
import flock_model as fm            # noqa: E402


ALL_POSTS = fm.post_dots(len(fm.POSTS))


def s8(v):
    return v - 256 if v & 0x80 else v


class Room:
    def __init__(self):
        self.lab = Lab()
        self.model = None
        self.results = []
        self.first_bad = None
        self.compared = 0
        self.prev_clr = 0
        self.restarts = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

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

    def birds(self):
        return ([self.z("FX", i) for i in range(fm.N)], [self.z("FY", i) for i in range(fm.N)],
                [self.z("FF", i) >> 4 for i in range(fm.N)], [self.z("FF", i) & 15 for i in range(fm.N)],
                [s8(self.z("FVX", i)) for i in range(fm.N)], [s8(self.z("FVY", i)) for i in range(fm.N)])

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        if self.z("FST") != 1:
            return
        clr = self.z("FCLR")
        if clr and not self.prev_clr:           # a new flock is being made
            self.restarts += 1
            if self.model is None:
                self.model = fm.Flock()
            else:
                self.model.restart()
        self.prev_clr = clr
        m = self.model
        m.sep, m.ali, m.coh, m.sight, m.speed = (self.z(k) for k in ("FSEP", "FALI", "FCOH", "FSIGHT", "FSPEED"))
        m.hawk = (self.z("FHX"), self.z("FHY"))
        if self.z("FPOSTS") != m.posts:
            m.set_posts(self.z("FPOSTS"))
        if clr:
            return
        guard = 0
        while m.turn != self.z("FI") and guard < fm.N:
            m.step()
            guard += 1
        got, want = self.picture(), m.lit
        if self.z("FPH") >= 3:                  # the round's count and the posts' redrawing are still to come:
            got, want = got - ALL_POSTS, want - ALL_POSTS    # until then the posts' own dots may differ
        same = self.birds() == (m.x, m.y, m.fx, m.fy, m.vx, m.vy) and got == want
        if self.z("FPH") < 3 and m.turns >= fm.N:
            same &= self.z("FSTEP") == m.in_step
        self.compared += 1
        if not same and self.first_bad is None:
            self.first_bad = (self.lab.n, m.turns)

    def press(self, stick="", fire=False, reset=False):
        for _ in range(3):
            self.frame(stick, fire, reset)
        for _ in range(3):
            self.frame()

    def run(self, frames, stick=""):
        for _ in range(frames):
            self.frame(stick)

    def stage(self, what):
        ok = self.first_bad is None
        self.results.append((ok, f"{what}: birds and picture equal the model's through turn {self.model.turns}"
                             + ("" if ok else f"; FIRST DIFFERENCE at frame {self.first_bad[0]}, turn {self.first_bad[1]}")))


def main():
    r = Room()
    lab = r.lab
    for _ in range(30):
        lab.frame()
    for _ in range(3):
        lab.press("D")                      # the menu's fourth line
    lab.press(fire=True)
    for _ in range(60):
        lab.frame()
    r.results.append((lab.z("room") == 4 and lab.z("FST") == 0, "the menu's fourth line opens the Flock's help page"))
    r.press(fire=True)
    r.run(400)
    r.stage("left alone")
    turns = r.model.turns
    r.results.append((turns > 600, f"{turns} turns in 400 frames: each bird moves {turns / 12 / 400 * 60:.0f} times a second"))

    r.run(40, "R"); r.run(30, "RD"); r.run(60, "D")     # the hawk into the middle
    r.run(120)
    r.results.append(((r.z("FHX"), r.z("FHY")) == (72, 63), f"the stick moved the hawk to {(r.z('FHX'), r.z('FHY'))}"))
    r.stage("with the hawk among them")

    r.press(fire=True)                      # pause; ALIGN 0
    r.press("R")
    r.press("D"); r.press("D")
    r.press(fire=True)
    r.run(250)
    r.results.append((r.z("FALI") == 0, f"the knobs by joystick: ALIGN {r.z('FALI')}"))
    r.stage("ALIGN at 0")

    r.press(fire=True)                      # ALIGN 3, SIGHT far, SPEED fast
    for _ in range(3):
        r.press("U")
    r.press("R"); r.press("R")
    r.press("U")
    r.press("R")
    r.press("U")
    r.press(fire=True)
    r.run(250)
    r.results.append(((r.z("FALI"), r.z("FSIGHT"), r.z("FSPEED")) == (3, 2, 2), "ALIGN 3, SIGHT far, SPEED fast"))
    r.stage("far sight and fast")

    r.press(fire=True)                      # SEPARATE 0: they pile up
    r.press("R"); r.press("R")              # past POSTS, round to the first knob
    r.press("D"); r.press("D")
    r.press(fire=True)
    r.run(250)
    r.results.append((r.z("FSEP") == 0, f"SEPARATE {r.z('FSEP')}"))
    r.stage("SEPARATE at 0")

    r.press(reset=True)
    r.run(200)
    r.results.append((r.restarts == 2, "RESET makes a new flock"))
    r.stage("after RESET")

    r.press(fire=True)                      # SEPARATE back to 2, then POSTS 1
    r.press("U"); r.press("U")
    r.press("L")                            # the knob before the first is the last: POSTS
    r.press("U")
    r.run(10)
    one = fm.post_dots(1) <= r.picture() and not (fm.post_dots(2) - fm.post_dots(1)) & r.picture()
    r.press(fire=True)
    r.run(400)
    r.results.append((r.z("FPOSTS") == 1 and one, "POSTS 1: one post is drawn, while it is paused"))
    r.stage("with one post")
    r.press(fire=True)
    r.press("U")
    r.press(fire=True)
    r.run(500)
    near = sum(1 for x, y in zip(*r.birds()[:2]) for px, py in fm.POSTS if max(abs(x - px), abs(y - py)) <= 1)
    r.results.append((r.z("FPOSTS") == 2 and fm.post_dots(2) <= r.model.lit | ALL_POSTS,
                      f"POSTS 2: two posts, and {near} birds on one of them at the end"))
    r.stage("with two posts")
    r.press(reset=True)
    r.run(150)
    r.stage("a new flock with the posts still there")
    r.press(fire=True)
    r.press("D"); r.press("D")
    r.run(10)
    r.results.append((r.z("FPOSTS") == 0 and not ALL_POSTS & r.picture() - r.model.lit,
                      "POSTS 0: the posts are rubbed out"))
    r.press(fire=True)
    r.run(100)
    r.stage("and with none again")

    r.results += fm.checks()                # the moment, from the model

    m = lab.m
    r.results.append((r.compared > 1200, f"{r.compared} frames compared"))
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
