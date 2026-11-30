"""Check the Every town room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_route.py

The room is driven with the joystick, and sims/route_model.py is run beside
it with the same dice. On every frame the room's route, its length, its
tries, its stage and whether it is done must be the model's after as many
tries; its towns and their distances the model's; and whenever the drawing
has caught up, the picture must be the model's roads and towns, dot for dot.

Covered: 12 towns untangled to the end, with no roads crossing; the same
towns cooled; a town moved by the cursor and untangled again; 16 towns, a
while; RESET, new towns; pause; the text. Then the model's own checks.
Every frame 262 lines, no read or write out of bounds.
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
import route_model as rm            # noqa: E402

RJ_TOWNS, RJ_DIST, RJ_LEN, RJ_SEARCH = 0, 1, 2, 6


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.dice = rm.Dice()
        self.search = None
        self.looks = 0
        self.pictures = 0
        self.bad = []
        self.pending = None             # "new" or "restart": the room will do it in the next frames

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def ram(self, page, i):
        return self.lab.m.e3ram[1][page * 256 + i]

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def tries(self):
        lo, hi = self.z("RTTRY"), self.z("RTTRY", 1)
        return (hi >> 4) * 1000 + (hi & 15) * 100 + (lo >> 4) * 10 + (lo & 15)

    # What the room is asked to do, done to the model too.
    def new_towns(self):
        n = rm.TOWNS[self.z("RTTOWN")]
        towns = rm.make_towns(n, self.dice)
        self.search = rm.Search(towns, bool(self.z("RTMETH")), self.dice)

    def restart(self):
        self.search = rm.Search(self.search.towns, bool(self.z("RTMETH")), self.dice)

    def frame(self, stick="", fire=False, reset=False):
        self.lab.frame(stick, fire, reset)
        job = self.z("RTJOB")
        if self.pending == "new" and job == RJ_TOWNS:
            self.pending = None
            self.new_towns()
        elif self.pending == "restart" and self.tries() == 0 and job in (2, 3):
            self.pending = None
            self.restart()
        s = self.search
        if s is None or self.z("RTROOM") != 1 or self.z("RTJOB") in (RJ_TOWNS, RJ_DIST, RJ_LEN):
            return
        n = s.n
        towns = [(self.ram(1, k), self.ram(1, 16 + k)) for k in range(n)]
        d = [[self.ram(0, a * 16 + b) for b in range(n)] for a in range(n)]
        while s.tried < self.tries() and not s.done:
            s.step()
        got = (list(self.z("RTR", k) for k in range(n)), self.z("RTLEN") | self.z("RTLEN", 1) << 8,
               self.tries(), self.z("RTSTAGE"), bool(self.z("RTDONE")), self.z("RTRNG") | self.z("RTRNG", 1) << 8)
        want = (list(s.route), s.length, min(s.tried, 9999), s.stage, s.done, s.dice.rng)
        dd = [[s.d[a][b] if a != b else d[a][b] for b in range(n)] for a in range(n)]
        self.looks += 1
        if (got != want or towns != s.towns or d != dd) and len(self.bad) < 4:
            self.bad.append((self.lab.n, "state", got, want, towns == s.towns, d == dd))
        if self.z("RTJOB") == RJ_SEARCH:
            self.pictures += 1
            pic = self.lab.picture(rm.H)
            want_pic = rm.picture(s.towns, s.route)
            if pic != want_pic and len(self.bad) < 4:
                self.bad.append((self.lab.n, "picture", len(pic - want_pic), len(want_pic - pic)))

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def until_done(self, most):
        for _ in range(most):
            self.frame()
            if self.z("RTDONE") and self.z("RTJOB") == RJ_SEARCH:
                return True
        return False

    def stage(self, what):
        ok = not self.bad
        s = self.search
        self.results.append((ok, f"{what}: {s.n} towns, length {s.length}, {s.tried:,} tries, {s.made} changes; the model's "
                                 f"route and count at {self.looks} looks, its picture at {self.pictures}"
                            + ("" if ok else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(13):
        lab.press("D")                      # the menu's fourteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 14 and r.z("RTROOM") == 0, "the menu's fourteenth room opens Every town's help page"))
    r.results.append((r.text(0) == "       EVERY TOWN       " and r.text(48) == "MOVE THE DOT, FIRE: MOVE",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    r.pending = "new"
    r.press(fire=True)
    r.results.append((r.text(72) == "< TOWNS 12: 20 MILLION  ", "the knob line: " + r.text(72)))

    done = r.until_done(3000)
    s = r.search
    r.stage("UNTANGLE, to the end")
    r.results.append((done and rm.crosses(s.route, s.towns) == 0 and s.length < rm.length(list(range(s.n)), s.d),
                      f"it stops, from {rm.length(list(range(s.n)), s.d)} to {s.length}, and no roads cross"))
    r.frames(20)
    want = f"LEN {s.length:<3d} TRIES {s.tried:<4d}  DONE"
    r.results.append((r.text(64) == want, "the status line: " + r.text(64)))
    untangled = s.length

    r.hold()                                # pause, METHOD: COOLING
    r.results.append((r.z("RTRUN") == 0, "fire held pauses it"))
    r.press("R")
    r.pending = "restart"
    r.press("U")
    r.results.append((r.text(72) == "< METHOD  COOLING > FIRE", "the knob line: " + r.text(72)))
    r.frames(60)
    r.results.append((r.tries() == 0, "paused, it does not search"))
    r.press(fire=True)
    done = r.until_done(9000)
    s = r.search
    r.stage("COOLING, the same towns, to the end")
    r.results.append((done and rm.crosses(s.route, s.towns) == 0,
                      f"cooled and untangled: length {s.length}, against {untangled} untangling"))

    k = rm.nearest(s.towns, 70, 20)         # a town moved
    for _ in range(200):
        cx, cy = r.z("RTCX"), r.z("RTCY")
        if (cx, cy) == (70, 20):
            break
        r.frame("R" if cx < 70 else "L" if cx > 70 else "D" if cy < 20 else "U")
    r.frames(5)
    r.press(fire=True)
    s.moved(k, 70, 20)
    r.results.append((r.ram(1, k) == 70 and r.ram(1, 16 + k) == 20, f"a tap of fire moves town {k}, the nearest, to the cursor"))
    done = r.until_done(3000)
    r.stage("a town moved, untangled again")
    r.results.append((done and rm.crosses(s.route, s.towns) == 0, "and it stops with no roads crossing"))

    r.hold()                                # TOWNS: 16
    r.press("L")
    r.pending = "new"
    r.press("U")
    r.results.append((r.text(72) == "< TOWNS 16: 654 BILLION ", "the knob line: " + r.text(72)))
    r.press(fire=True)
    r.frames(1500)
    r.stage("16 towns, cooling, a while")
    r.pending = "new"
    r.press(reset=True)
    r.frames(800)
    r.stage("RESET: new towns")

    r.results.append((r.pending is None, "each restart and new set of towns came when asked"))
    r.results += rm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
