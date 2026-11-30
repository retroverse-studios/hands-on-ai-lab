"""Langton's ant: the reference model.

    python3 sims/ant_model.py

An ant on a grid of dots, 96 by 64, the edges joined round. On an empty
dot it turns right, on a lit one left; it turns the dot over and steps
forward. That is all. For about ten thousand steps it makes a mess; then
it starts building a highway, a pattern of 104 steps that repeats and
marches off for ever. Nobody knows a proof that every start ends that way.

With more ants, each takes its step in turn. A dot changed by hand, with
the cursor, is just a dot: the ants go on from it.

The cartridge (src/rooms/ant.inc) must match this dot for dot.
"""
W, H = 96, 64
DX = (0, 1, 0, -1)              # up, right, down, left
DY = (-1, 0, 1, 0)
STARTS = ((48, 32, 0), (32, 20, 1), (64, 44, 3), (40, 48, 2))   # where ants 1 to 4 start, and which way they face


class Ants:
    def __init__(self, n=1):
        self.grid = [[0] * W for _ in range(H)]
        self.ants = [list(STARTS[k]) for k in range(n)]
        self.steps = 0

    def step(self):
        """Every ant takes one step, in order."""
        for a in self.ants:
            x, y, d = a
            if self.grid[y][x]:
                d = (d + 3) & 3                 # lit: left
            else:
                d = (d + 1) & 3                 # empty: right
            self.grid[y][x] ^= 1
            a[0], a[1], a[2] = (x + DX[d]) % W, (y + DY[d]) % H, d
        self.steps += 1

    def flip(self, x, y):
        self.grid[y][x] ^= 1

    def lit(self):
        return {(x, y) for y in range(H) for x in range(W) if self.grid[y][x]}


def highway(a, period=104):
    """Has a single ant settled into the highway: does it move the same way
    every 104 steps, and have the last few hundred steps repeated exactly?"""
    trace = []
    for _ in range(4 * period):
        x, y, _d = a.ants[0]
        a.step()
        trace.append((a.ants[0][0] - x) % W * 1000 + (a.ants[0][1] - y) % H)
    return trace[:period] == trace[period:2 * period] == trace[2 * period:3 * period]


def checks():
    out = []
    a = Ants()
    while a.steps < 9000:
        a.step()
    out.append((not highway(Ants()), "at the start, no highway"))
    first = None
    a = Ants()
    for s in range(0, 13000, 104):
        b = Ants()
        while b.steps < s:
            b.step()
        if highway(b):
            first = s
            break
    out.append((first is not None and 9000 < first < 11000, f"one ant: the highway has begun by step {first}"))
    a = Ants()
    while a.steps < 10000:
        a.step()
    xs = [x for x, y in a.lit()]
    ys = [y for x, y in a.lit()]
    out.append((min(xs) > 0 and max(xs) < W - 1 and min(ys) > 0 and max(ys) < H - 1,
                f"at 10,000 steps its mess, {len(a.lit())} dots, fits the screen: columns {min(xs)}-{max(xs)}, rows {min(ys)}-{max(ys)}"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
