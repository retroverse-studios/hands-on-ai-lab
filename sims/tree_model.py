"""The reference model of the Decision tree room. docs/rooms/decision-tree.md
says it in words; the 6507 code in src/rooms/tree.inc must match it.

    python3 sims/tree_model.py        every set at several depths, and the checks of the room's moment

Two kinds of point, and a machine that separates them with yes or no
questions about one measurement at a time. Each question is a straight
line across or down the picture. All of it is counting: no multiplying.

A point is at even columns and rows, so that a question's line, on an odd
one, never lands on a point. 32 points to build the tree from and 32
fresh ones to try it on, for each of four sets.
"""
import random

N = 32
W, H = 96, 54            # the picture the tree works in: columns 0-95, rows 0-53
SETS = ("CLUMPS", "SLOPE", "ICED", "NOISY")
SLOPE_GAP = 250          # how far from the sloping line a point must be, so the two kinds do not touch
GAIN = 3                 # a question is worth asking if it puts this many more points right


def _even(v, lo, hi):
    return max(lo, min(hi, int(round(v / 2)) * 2))


def _blob(rnd, cx, cy, sx, sy):
    return _even(rnd.gauss(cx, sx), 2, 92), _even(rnd.gauss(cy, sy), 2, 50)


def make_set(name, seed):
    """-> [(x, y, kind)] of N points, no two in the same place."""
    rnd = random.Random(seed)
    pts, seen = [], set()

    def add(p, kind):
        if (p[0], p[1]) in seen:
            return False
        seen.add((p[0], p[1]))
        pts.append((p[0], p[1], kind))
        return True

    while len(pts) < N:
        kind = len(pts) % 2
        if name == "CLUMPS":            # left and right: one question does it
            add(_blob(rnd, 26 if kind == 0 else 70, 26, 7, 9), kind)
        elif name == "SLOPE":           # divided along a slope
            x, y = _even(rnd.uniform(4, 92), 2, 92), _even(rnd.uniform(4, 50), 2, 50)
            side = y * 96 - x * 54      # above or below the line from corner to corner
            if abs(side) > SLOPE_GAP:
                add((x, y), 1 if side > 0 else 0)
        elif name == "ICED":            # the XOR pattern: opposite corners agree
            q = len(pts) % 4            # eight in each corner
            cx, cy = (24, 72)[q % 2], (14, 40)[q // 2]
            add(_blob(rnd, cx, cy, 6, 5), 1 if q in (1, 2) else 0)
        else:                           # NOISY: two clumps, and a few points of the wrong kind in each
            p = _blob(rnd, 28 if kind == 0 else 68, 26, 8, 9)
            wrong = len(pts) in (6, 7, 14, 15, 22)
            add(p, kind ^ 1 if wrong else kind)
    return pts


# Each set's seed was chosen, from a few hundred, as one that shows its lesson
# cleanly. The fresh points come from the same recipe with another seed.
SEEDS = {"CLUMPS": 2, "SLOPE": 104, "ICED": 13, "NOISY": 59}
TRAIN = {s: make_set(s, SEEDS[s]) for s in SETS}
FRESH = {s: make_set(s, SEEDS[s] + 1000) for s in SETS}


class Tree:
    def __init__(self, name="CLUMPS", depth=3, ask=False):
        self.name, self.depth, self.ask = name, depth, ask
        self.pts, self.fresh = TRAIN[name], FRESH[name]
        self.stack = [(0, W - 1, 0, H - 1, 0)]      # regions still to look at: x0, x1, y0, y1, depth
        self.lines = []                              # the questions: (axis, where, from, to)
        self.asked = self.right = self.new = 0
        self.done = False

    @staticmethod
    def inside(p, r):
        return r[0] <= p[0] <= r[1] and r[2] <= p[1] <= r[3]

    def best(self, mine):
        """Try every question that these points allow. -> (sharp, even):
        sharp is the question that leaves the fewest on the wrong side (more
        even if there is a tie), even is the one that splits the points most
        evenly (fewer wrong if there is a tie). Each is (score, evenness,
        axis, t), or None if no question divides them at all."""
        sharp = even = None
        for axis in (0, 1):
            for p in mine:
                t = p[axis]
                left = [q for q in mine if q[axis] <= t]
                rightp = [q for q in mine if q[axis] > t]
                if not rightp:
                    continue
                la = sum(1 for q in left if q[2] == 0)
                ra = sum(1 for q in rightp if q[2] == 0)
                score = min(la, len(left) - la) + min(ra, len(rightp) - ra)
                ev = min(len(left), len(rightp))
                if sharp is None or score < sharp[0] or (score == sharp[0] and ev > sharp[1]):
                    sharp = (score, ev, axis, t)
                if even is None or ev > even[1] or (ev == even[1] and score < even[0]):
                    even = (score, ev, axis, t)
        return sharp, even

    def step(self):
        """Look at regions until one question is asked, or none are left."""
        while self.stack:
            r = self.stack.pop()
            mine = [p for p in self.pts if self.inside(p, r)]
            a = sum(1 for p in mine if p[2] == 0)
            b = len(mine) - a
            miss = min(a, b)
            q = None
            if miss and r[4] < self.depth:
                sharp, even = self.best(mine)
                if sharp and miss - sharp[0] >= GAIN:
                    q = sharp                       # a question worth asking
                elif self.ask:
                    q = even                        # none is: cut the points in half and try again
            if q is None:                           # a leaf: it answers with its larger kind
                kind = 1 if b > a else 0
                self.right += max(a, b)
                self.new += sum(1 for p in self.fresh if self.inside(p, r) and p[2] == kind)
                continue
            _, _, axis, t = q
            x0, x1, y0, y1, d = r
            if axis == 0:
                self.lines.append((0, t + 1, y0, y1))
                self.stack.append((t + 2, x1, y0, y1, d + 1))
                self.stack.append((x0, t, y0, y1, d + 1))
            else:
                self.lines.append((1, t + 1, x0, x1))
                self.stack.append((x0, x1, t + 2, y1, d + 1))
                self.stack.append((x0, x1, y0, t, d + 1))
            self.asked += 1
            return
        self.done = True

    def run(self):
        while not self.done:
            self.step()
        return self

    # ---- what is drawn
    @staticmethod
    def mark(p):
        """A point's dots: a plus for one kind, a small box for the other."""
        x, y, kind = p
        if kind == 0:
            return [(x, y), (x - 1, y), (x + 1, y), (x, y - 1), (x, y + 1)]
        return [(x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1) if dx or dy]

    @staticmethod
    def line_dots(line):
        """A question's line, dotted: every other dot."""
        axis, at, lo, hi = line
        return [(at, v) if axis == 0 else (v, at) for v in range(lo, hi + 1, 2)]

    def picture(self):
        lit = {d for p in self.pts for d in self.mark(p)}
        for line in self.lines:
            lit.update(self.line_dots(line))
        return lit

    def text(self):
        lit = self.picture()
        return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(H))


def checks():
    """The room's moment, as numbers. -> list of (ok, text)."""
    out = []
    c = Tree("CLUMPS", 3).run()
    out.append((c.asked == 1 and c.right == N, f"CLUMPS: {c.asked} question, {c.right} of {N} right"))
    stop, ask = Tree("ICED", 3, ask=False).run(), Tree("ICED", 3, ask=True).run()
    out.append((stop.asked == 0 and stop.right == N // 2 and ask.asked == 3 and ask.right == N,
                f"ICED: no one question helps, so it asks {stop.asked} and gets {stop.right} right. "
                f"Told to ask anyway: {ask.asked} questions, {ask.right} right"))
    s1, s5 = Tree("SLOPE", 5).run(), Tree("SLOPE", 5, ask=True).run()
    out.append((s1.asked == 1 and s1.right < N and s5.asked >= 12 and s5.right == N,
                f"SLOPE: one question gets {s1.right}. All {N} takes {s5.asked} questions"))
    n1, n5 = Tree("NOISY", 1).run(), Tree("NOISY", 5, ask=True).run()
    out.append((n5.right == N and n5.new <= n1.new - 6,
                f"NOISY: one question gets {n1.right} right and {n1.new} of the fresh points. "
                f"{n5.asked} questions get {n5.right} right and {n5.new} of the fresh points"))
    deep = max(len_stack(s, d, a) for s in SETS for d in (1, 2, 3, 4, 5) for a in (False, True))
    out.append((deep <= 6, f"the most regions ever waiting is {deep}: the cartridge keeps room for 6"))
    return out


def len_stack(name, depth, ask):
    t, most = Tree(name, depth, ask), 1
    while not t.done:
        t.step()
        most = max(most, len(t.stack))
    return most


if __name__ == "__main__":
    for s in SETS:
        for d in (1, 2, 3, 5):
            for ask in (False, True):
                t = Tree(s, d, ask).run()
                print(f"{s:<7} depth {d} {'ask ' if ask else 'stop'}: asked {t.asked:>2}, right {t.right:>2}, fresh {t.new:>2}")
    for ok, text in checks():
        print(("ok    " if ok else "FAIL  ") + text)
