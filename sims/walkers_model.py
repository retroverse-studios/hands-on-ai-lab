"""Random walkers: the reference model.

    python3 sims/walkers_model.py

Sixteen walkers leave the middle, each step one dot right, left, down or
up at random, and their trails spread. How far they get, typically, grows
as the square root of the steps: four times the steps, twice as far. It
stops by itself at 16, 64 and 256 steps.

In whole numbers the 6507 does exactly:

- A step moves the walkers in fours: a roll of the shift register, and
  walker 4 i + k goes by bits 2k and 2k + 1 of it: 0 right, 1 left,
  2 down, 3 up. A walker at the edge does not leave the picture.
- Each place a walker comes to is lit; they start at (48, 32).
- About so far away: the whole square root of the mean, cut to a whole
  number, of each walker's (x - 48)^2 + (y - 32)^2.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import Rng, help_ok, WIDTH   # noqa: E402

SEED = 0x1234
N = 16
STOPS = [16, 64, 256]
HELP = ["     RANDOM WALKERS     ", "", "SIXTEEN WALKERS LEAVE   ", "THE MIDDLE. EACH STEP   ",
        "EACH GOES ONE DOT ANY   ", "WAY AT RANDOM. IT STOPS ", "AT 16, 64 AND 256 STEPS.",
        "", "FIRE: ON. RESET: AGAIN. ", "FIRE TO START           "]
assert help_ok(HELP)


def isqrt(m):
    d = 0
    while (d + 1) * (d + 1) <= m:
        d += 1
    return d


class Room:
    def __init__(self):
        self.rng = Rng(SEED)
        self.reset()

    def reset(self):
        self.t = 0
        self.x = [48] * N
        self.y = [32] * N
        self.lit = {(48, 32)}
        self.running = True

    def step(self):
        for w in range(0, N, 4):
            r = self.rng.roll()
            for k in range(4):
                i = w + k
                d = (r >> (2 * k)) & 3
                if d == 0 and self.x[i] < 95:
                    self.x[i] += 1
                elif d == 1 and self.x[i] > 0:
                    self.x[i] -= 1
                elif d == 2 and self.y[i] < 63:
                    self.y[i] += 1
                elif d == 3 and self.y[i] > 0:
                    self.y[i] -= 1
                self.lit.add((self.x[i], self.y[i]))
        self.t += 1
        if self.t in STOPS:
            self.running = False

    def run_to_stop(self):
        while self.running:
            self.step()

    def fire(self):
        if self.t < STOPS[-1]:
            self.running = not self.running

    def away(self):
        return isqrt(sum((x - 48) ** 2 + (y - 32) ** 2 for x, y in zip(self.x, self.y)) // N)

    def picture(self):
        return set(self.lit)

    def lines(self):
        return {64: f"{self.t:3d} STEPS: ABOUT {self.away():2d} AWAY".ljust(WIDTH),
                72: f"SQUARE ROOT OF {self.t:3d} IS {isqrt(self.t):2d}".ljust(WIDTH)}


def checks():
    out = []
    r = Room()
    seen = []
    for s in STOPS:
        r.run_to_stop()
        seen.append(r.away())
        r.fire()
    out.append((seen[0] < seen[1] < seen[2], f"about so far away at 16, 64 and 256 steps: {seen}; their roots 4, 8, 16"))
    worst = 0
    for seed in range(1, 200):
        r = Room()
        r.rng.v = seed * 331 & 0xFFFF or 1
        for s in STOPS:
            r.run_to_stop()
            r.fire()
        worst = max(worst, sum((x - 48) ** 2 + (y - 32) ** 2 for x, y in zip(r.x, r.y)))
    out.append((worst < 65536, f"the sum of squares stays in 16 bits: {worst} at most in 199 runs"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    for seed in (0x6C1B, 0x1234, 0x2B91, 0x51C3, 0xACE1):
        r = Room(); r.rng.v = seed; s = []
        for _ in STOPS:
            r.run_to_stop(); s.append(r.away()); r.fire()
        print(hex(seed), s)
