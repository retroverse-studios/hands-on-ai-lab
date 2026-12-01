"""Darts for pi: the reference model.

    python3 sims/darts_model.py

Darts land at random in a square with a quarter circle in it. The share
that land inside is the circle's share of the square, pi / 4, so four
times it is an estimate of pi. It settles, slowly: a hundred times the
darts for one more right digit.

In whole numbers the 6507 does exactly:

- A dart is two rolls of the shift register, u = the first & 127 and
  v = the second & 127. It is inside if u * u + v * v < 16218. That
  circle, radius 127.35, holds 12867 of the 16384 places a dart can land:
  4 * 12867 / 16384 = 3.14136, the nearest the grid comes to pi.
- An inside dart lights the dot (u >> 1, 63 - (v >> 1)). Column 63 is
  the square's right edge, always lit.
- The estimate is 4 * inside / darts to four places, cut, not rounded:
  E = its digits as a whole number (31416 for 3.1416). Off by is
  |E - 31416|, also to four places.
- It stops by itself at 10, 100, 1000 and 10000 darts.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import Rng, dec, dec0, help_ok, text_dots, WIDTH   # noqa: E402

SEED = 0x1234
T = 16218
PI4 = 31416
STOPS = [10, 100, 1000, 10000]
PANEL = {8: "4 X IN  ", 16: "------  ", 24: " DARTS  ", 32: "= PI ?  "}
HELP = ["      DARTS FOR PI      ", "", "DARTS LAND AT RANDOM IN ", "A SQUARE. THE SHARE IN  ",
        "THE QUARTER CIRCLE IS PI", "OVER 4. IT STOPS AT 10, ", "100, 1000 AND 10000.    ",
        "FIRE: GO ON, OR PAUSE.  ", "RESET: START AGAIN.     ", "FIRE TO START           "]
assert help_ok(HELP)


def inside(u, v):
    return u * u + v * v < T


def estimate(inn, n):
    """E: 4 inn / n to four places, cut, as a whole number."""
    return 40000 * inn // n


def point(e):
    """A whole number of ten-thousandths as D.DDDD."""
    s = dec0(e, 5)
    return s[0] + "." + s[1:]


class Room:
    def __init__(self):
        self.rng = Rng(SEED)
        self.reset()

    def reset(self):
        self.n = 0
        self.inn = 0
        self.dots = set()
        self.running = True

    def dart(self):
        u = self.rng.roll() & 127
        v = self.rng.roll() & 127
        self.n += 1
        if inside(u, v):
            self.inn += 1
            self.dots.add((u >> 1, 63 - (v >> 1)))
        if self.n in STOPS:
            self.running = False

    def run_to_stop(self):
        while self.running:
            self.dart()

    def fire(self):
        if self.n < STOPS[-1]:
            self.running = not self.running

    def picture(self):
        pic = self.dots | {(63, y) for y in range(64)}
        for row, t in PANEL.items():
            pic |= text_dots(t, 16, row)
        return pic

    def lines(self):
        if self.n == 0:
            return {64: " " * WIDTH, 72: " " * WIDTH}
        e = estimate(self.inn, self.n)
        return {64: f"{dec(self.inn, 5)} IN {dec(self.n, 5)} DARTS".ljust(WIDTH),
                72: f"PI {point(e)} OFF BY {point(abs(e - PI4))}".ljust(WIDTH)}


def checks():
    out = []
    c = sum(inside(u, v) for u in range(128) for v in range(128))
    out.append((c == 12867, f"the circle holds {c} of 16384 places: 4 x that / 16384 = {4 * c / 16384:.5f}"))
    r = Room()
    offs = []
    for stop in STOPS:
        r.run_to_stop()
        offs.append(abs(estimate(r.inn, r.n) - PI4) / 10000)
        r.fire()
    out.append((offs[-1] < 0.05, "off by, at 10, 100, 1000 and 10000 darts: " + ", ".join(f"{o:.4f}" for o in offs)))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    r = Room()
    for s in STOPS:
        r.run_to_stop()
        print(r.lines())
        r.fire()
