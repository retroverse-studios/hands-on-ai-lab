"""Check the Mouse in a maze room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_maze.py

The room is driven with the joystick, and sims/maze_model.py runs beside it
with the same dice. On every frame, once the model has taken as many steps:
where the mouse is, all 384 of its numbers in the cartridge's RAM, the
runs, the last run's steps and the dice must be the model's; and whenever
the mouse is moving, the picture: every wall, every square shaded by its
best number, and the cheese's mark.

Covered: the first maze at FAST until the mouse has learned the way; the
cheese moved, and the mouse relearning; pause; RATE and SPEED changed;
RESET, and it forgets; the second maze. Then the model's own checks. Every
frame 262 lines, no read or write out of bounds.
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
import maze_model as mm             # noqa: E402

MJ_FORGET, MJ_RUN = 0, 3
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def bcd(lo, hi):
    return (hi >> 4) * 1000 + (hi & 15) * 100 + (lo >> 4) * 10 + (lo & 15)


def picture(m):
    out = set()
    for y in range(mm.H):
        for x in range(mm.W):
            if (x, y) == m.cheese:
                continue
            level = 16 if m.wall[y][x] else mm.level(m.value(x, y))
            out |= {(8 * x + dx, 8 * y + dy) for dy in range(8) for dx in range(8) if level > BAYER[dy % 4][dx % 4]}
    cx, cy = 8 * m.cheese[0], 8 * m.cheese[1]
    for d in range(6):
        out |= {(cx + 1 + d, cy + 1), (cx + 1 + d, cy + 6), (cx + 1, cy + 1 + d), (cx + 6, cy + 1 + d)}
    return out


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.m = mm.Mouse()
        self.pending = None
        self.bad = []
        self.looks = self.pictures = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def ram(self, page, i):
        return self.lab.m.e3ram[1][page * 256 + i]

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def frame(self, **k):
        self.lab.frame(**k)
        m = self.m
        job = self.z("MZJOB")
        if self.pending in ("forget", "maze") and job == MJ_FORGET:
            if self.pending == "maze":
                m.new_maze(self.z("MZMAZE"))
            else:
                m.forget()
            self.pending = None
        if self.pending == "cheese" and self.z("MZSPOT") != m.spot:
            m.move_cheese()
            self.pending = None
        if self.z("MZROOM") != 1 or job < MJ_RUN:
            return
        m.explore, m.rate = self.z("MZEXP"), self.z("MZRATE")
        runs, steps = bcd(self.z("MZRUNS"), self.z("MZRUNS", 1)), bcd(self.z("MZSTEPS"), self.z("MZSTEPS", 1))
        for _ in range(100):
            if (m.runs, m.steps) == (runs, steps):
                break
            m.step()
        got = ((self.z("MZX"), self.z("MZY")), runs, steps, bcd(self.z("MZLAST"), self.z("MZLAST", 1)),
               (self.z("MZCX"), self.z("MZCY")), self.z("MZRNG") | self.z("MZRNG", 1) << 8)
        want = (m.at, m.runs, m.steps, m.last, m.cheese, m.dice.rng)
        q = [[[self.ram(a, 12 * y + x) for a in range(4)] for x in range(mm.W)] for y in range(mm.H)]
        self.looks += 1
        if (got != want or q != m.q) and len(self.bad) < 4:
            self.bad.append((self.lab.n, got, want, q == m.q))
        if job == MJ_RUN:
            self.pictures += 1
            p, w = self.lab.picture(64), picture(m)
            if p != w and len(self.bad) < 4:
                self.bad.append((self.lab.n, "picture", sorted(p - w)[:4], sorted(w - p)[:4]))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def until(self, test, most):
        for _ in range(most):
            if test():
                return True
            self.frame()
        return False

    def stage(self, what, ok=True):
        good = ok and not self.bad
        m = self.m
        self.results.append((good, f"{what}: {m.runs} runs, the last {m.last} steps; the model's mouse, numbers and "
                                   f"counts at {self.looks} looks, its picture at {self.pictures}"
                                   + ("" if not self.bad else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    m = r.m
    lab.frames(30)
    for _ in range(15):
        lab.press("D")                      # the menu's sixteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 16 and r.z("MZROOM") == 0, "the menu's sixteenth room opens Mouse in a maze's help page"))
    r.results.append((r.text(0) == "     MOUSE IN A MAZE    " and r.text(48) == "FIRE MOVES THE CHEESE.  ",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.press(fire=True)
    r.results.append((r.text(72) == "< EXPLORE    10% > FIRE ", "the knob line: " + r.text(72)))

    best = mm.shortest(m)
    r.until(lambda: m.runs >= 30, 8000)
    r.stage("the first maze, FAST, 30 runs", m.runs >= 30)
    r.results.append((m.record[0] > 10 * best and m.last <= best + 4,
                      f"the first run took {m.record[0]} steps; the thirtieth {m.last}; the shortest way is {best}"))

    r.pending = "cheese"                    # a tap: the cheese moves
    r.press(fire=True)
    n = m.runs
    r.until(lambda: m.runs > n, 8000)
    moved = m.last
    r.until(lambda: m.runs >= n + 25, 12000)
    r.stage("the cheese moved, 25 runs", m.runs >= n + 25)
    r.results.append((moved > 3 * m.last, f"the first run after the cheese moved took {moved} steps; 25 runs on, {m.last}"))

    r.hold()                                # pause: RATE 1/2, SPEED SLOW
    r.results.append((r.z("MZGO") == 0, "fire held pauses it"))
    r.frames(10)
    want = f"RUN {m.runs:<4d}NOW {m.steps:<4d}LAST{m.last:4d}"
    r.results.append((r.text(64) == want, "the status line: " + r.text(64)))
    r.press("R"); r.press("U")
    r.press("R"); r.press("D")
    r.results.append((r.text(72) == "< SPEED     SLOW > FIRE ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    s0 = sum(m.record) + m.steps
    r.frames(400)
    r.stage("RATE 1/2, SLOW, 400 frames")
    n = sum(m.record) + m.steps - s0
    r.results.append((40 <= n <= 52, f"{n} steps in 400 frames at SLOW, {n / 400 * 60:.1f} a second"))

    r.pending = "forget"                    # RESET: it forgets
    r.press(reset=True)
    r.frames(60)
    r.results.append((r.pending is None and m.runs == 0 and r.ram(0, 25) == 0, "RESET: every number back to nought, no runs"))
    r.hold()                                # SPEED FAST (the knob chosen), then MAZE 2
    r.press("U")
    r.results.append((r.text(72) == "< SPEED     FAST > FIRE ", "the knob line: " + r.text(72)))
    r.press("R"); r.pending = "maze"; r.press("U")
    r.results.append((r.text(72) == "< MAZE         2 > FIRE ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    r.until(lambda: m.runs >= 15, 8000)
    r.stage("the second maze, 15 runs", m.runs >= 15 and m.maze == 1)

    r.results += mm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
