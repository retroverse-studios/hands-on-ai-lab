"""What the tests of rooms 29 on share: they are built on
src/rooms/room_base.tpl, so a room's work is done when its job is idle and
no line of text is asked for or half drawn."""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "sims"))
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
from test_lab import Lab            # noqa: E402
import labtest                      # noqa: E402
import make_font                    # noqa: E402


class Room:
    def __init__(self, zz, idle, room):
        self.lab = Lab()
        self.zz = zz
        self.idle = idle
        self.room = room
        self.m = None
        self.results = []
        self.slow = 0
        self.longest = 0

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def v(self, name, i=0):
        return self.lab.z(self.zz + name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def done(self):
        return (self.v("JOB") == self.idle and self.v("DIRTY") == 0 and self.v("DIRTY", 1) == 0
                and self.v("HALF") == 0)

    def settle(self, most=900, done=None):
        done = done or self.done
        n = self.lab.n
        for _ in range(most):
            if done():
                self.longest = max(self.longest, self.lab.n - n)
                return True
            self.lab.frame()
        self.slow += 1
        return False

    def open(self, help_lines):
        """Into the room from the harbour's list; its help page."""
        self.lab.enter(self.room)
        self.lab.frames(60)
        self.results.append((self.z("room") == self.room and self.v("ROOM") == 0,
                             "the harbour's list opens its help page"))
        self.results.append((self.text(0) == help_lines[0].ljust(24) and self.text(72) == help_lines[9].ljust(24),
                             "which it draws itself: " + self.text(0).strip() + " ... " + self.text(72).strip()))

    def compare(self, what, rows=64, extra=()):
        m = self.m
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in m.lines().items() if self.text(y) != t]
        if rows:
            pic = set(self.lab.picture(rows))
            want = {(x, y) for (x, y) in m.picture() if y < rows}
            if pic != want:
                bad.append(f"picture: {len(pic - want)} extra, {len(want - pic)} missing: "
                           f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        for good, t in extra:
            if not good:
                bad.append(t)
        shown = " | ".join(self.text(y).strip() for y in sorted(m.lines()) if y >= 64)
        self.results.append((not bad, f"{what}: {shown}" + ("" if not bad else " -- " + "; ".join(bad[:3]))))
        return not bad

    def finish(self, checks, most=600):
        self.results.append((self.slow == 0, f"every push's work done within the frames allowed: {self.slow} not"))
        self.results += checks
        self.lab.finish(self.results)
        labtest.report(self.results)
