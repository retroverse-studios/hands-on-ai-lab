"""The reference model of the Flock room. docs/rooms/flock.md says it in
words; the 6507 code in src/rooms/flock.inc must match it bird for bird.

    python3 sims/flock_model.py        the flock in text after a while, and the checks of the room's moment

Craig Reynolds' three rules, in whole numbers a 6507 can do without
multiplying. Twelve birds. Each bird has a place in whole dots with a
sixteenth-of-a-dot fraction each way, and a speed each way in sixteenths
of a dot a turn. Birds take turns: one bird looks at the others, steers,
and moves; then the next.
"""
N = 12
W, H = 96, 64
SEED = 0x2600
NEAR = 4                 # closer than this each way, and they push apart
FEAR = 12                # the hawk is seen this far off
EDGE = 12                # this near an edge, a bird turns back
VMAX = (20, 28, 36)      # the SPEED knob: the most a bird moves each way, in sixteenths of a dot a turn
SIGHT = (5, 8, 11)       # the SIGHT knob: how far a bird sees, each way, in dots
POSTS = ((32, 24), (64, 40))    # the POSTS knob: none, the first, or both
POST_NEAR = 6            # a post is seen this far off
POST_PUSH = 16           # and pushes this hard: the hawk pushes 24


def sat(a, b):
    """a + b held to a signed byte, as the 6507 does it: past 127 is 127,
    past -128 is -127."""
    r = a + b
    return 127 if r > 127 else -127 if r < -128 else r


def part(a, k):
    """a over 2 to the k, rounded towards nought. Rounding down instead, as a
    plain shift does, pulls every bird up and to the left a little each
    turn, and the flock ends its days in the top left corner."""
    return -((-a) >> k) if a < 0 else a >> k


def post_dots(n):
    """The dots of the first n posts: a block three dots each way."""
    return {(x + dx, y + dy) for x, y in POSTS[:n] for dx in (-1, 0, 1) for dy in (-1, 0, 1)}


def sign_dead(v):
    """Which way a speed points, for the tail: 0 if it is under half a dot a turn."""
    return 0 if -8 < v < 8 else (1 if v > 0 else -1)


class Flock:
    def __init__(self, sep=2, ali=2, coh=2, sight=1, speed=1, rng=SEED, hawk=(2, 2), posts=0):
        self.sep, self.ali, self.coh, self.sight, self.speed = sep, ali, coh, sight, speed
        self.posts = posts
        self.rng = rng
        self.hawk = hawk
        self.restart()

    def restart(self):
        """Twelve birds at random, from the dice as they stand."""
        self.x, self.y, self.fx, self.fy, self.vx, self.vy = [], [], [], [], [], []
        for _ in range(N):
            self.x.append(8 + self.rand8() % 80)
            self.y.append(8 + self.rand8() % 48)
            self.fx.append(0)
            self.fy.append(0)
            self.vx.append((self.rand8() & 31) - 16)
            self.vy.append((self.rand8() & 31) - 16)
        self.turn = 0                        # whose turn it is
        self.turns = 0
        self.in_step = 0
        self.lit = set()
        for i in range(N):
            self.lit.update(self.marks(i))
        self.lit |= post_dots(self.posts)

    def set_posts(self, n):
        """The POSTS knob: every post is rubbed out, and those there now are drawn."""
        self.posts = n
        self.lit -= post_dots(len(POSTS))
        self.lit |= post_dots(n)

    def rand8(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF

    def step(self):
        """One bird's turn: look, steer, move."""
        i = self.turn
        x, y, vx, vy = self.x[i], self.y[i], self.vx[i], self.vy[i]
        old = self.marks(i)
        sight = SIGHT[self.sight]
        cx = cy = ax = ay = sx = sy = 0
        for j in range(N):
            if j == i:
                continue
            dx, dy = self.x[j] - x, self.y[j] - y
            if abs(dx) >= sight or abs(dy) >= sight:
                continue
            cx += dx                         # COHERE: towards the middle of those it sees
            cy += dy
            ax += part(self.vx[j] - vx, 3)   # ALIGN: towards their speed, an eighth of the way
            ay += part(self.vy[j] - vy, 3)
            if abs(dx) < NEAR and abs(dy) < NEAR:
                sx -= dx                     # SEPARATE: away from the ones too near
                sy -= dy
        sx = max(-31, min(31, sx)) * 4
        sy = max(-31, min(31, sy)) * 4
        for _ in range(self.coh):
            vx, vy = sat(vx, part(cx, 2)), sat(vy, part(cy, 2))
        for _ in range(self.ali):
            vx, vy = sat(vx, ax), sat(vy, ay)
        for _ in range(self.sep):
            vx, vy = sat(vx, sx), sat(vy, sy)
        hx, hy = self.hawk[0] - x, self.hawk[1] - y
        if abs(hx) < FEAR and abs(hy) < FEAR:          # away from the hawk
            vx = sat(vx, -24 if hx >= 0 else 24)
            vy = sat(vy, -24 if hy >= 0 else 24)
        for px, py in reversed(POSTS[:self.posts]):    # and from each post, less hard
            dx, dy = px - x, py - y
            if abs(dx) < POST_NEAR and abs(dy) < POST_NEAR:
                vx = sat(vx, -POST_PUSH if dx >= 0 else POST_PUSH)
                vy = sat(vy, -POST_PUSH if dy >= 0 else POST_PUSH)
        if x < EDGE:                                   # and back from the edges
            vx = sat(vx, 10)
        if x >= W - EDGE:
            vx = sat(vx, -10)
        if y < EDGE:
            vy = sat(vy, 10)
        if y >= H - EDGE:
            vy = sat(vy, -10)
        top = VMAX[self.speed]
        vx = max(-top, min(top, vx))
        vy = max(-top, min(top, vy))
        if -6 < vx < 6 and -6 < vy < 6:                # a bird never hovers
            vx = vx * 2 + (1 if vx >= 0 else -1)
            vy = vy * 2
        px = x * 16 + self.fx[i] + vx                  # move, in sixteenths of a dot
        py = y * 16 + self.fy[i] + vy
        if not 0 <= px < W * 16:                       # a wall: stay, and turn back
            px = x * 16 + self.fx[i]
            vx = -vx
        if not 0 <= py < H * 16:
            py = y * 16 + self.fy[i]
            vy = -vy
        self.x[i], self.fx[i] = px >> 4, px & 15
        self.y[i], self.fy[i] = py >> 4, py & 15
        self.vx[i], self.vy[i] = vx, vy
        for m in old:                                  # the picture: its old dots out, its new ones in
            self.lit.discard(m)
        self.lit.update(self.marks(i))
        self.turn = (i + 1) % N
        self.turns += 1
        if self.turn == 0:                             # a round is over: the posts are drawn again, in case a bird crossed one,
            self.lit |= post_dots(self.posts)          # and how many fly the flock's way?
            tx, ty = sum(self.vx) >= 0, sum(self.vy) >= 0
            self.in_step = sum((a >= 0) == tx and (b >= 0) == ty for a, b in zip(self.vx, self.vy))

    def run(self, rounds):
        for _ in range(rounds * N):
            self.step()
        return self

    # ---- what is drawn
    def marks(self, i):
        """A bird's dots: its head, and a tail behind it if it is in the picture."""
        x, y = self.x[i], self.y[i]
        out = [(x, y)]
        tx, ty = x - sign_dead(self.vx[i]), y - sign_dead(self.vy[i])
        if (tx, ty) != (x, y) and 0 <= tx < W and 0 <= ty < H:
            out.append((tx, ty))
        return out

    def text(self):
        lit = self.lit
        return "\n".join("".join("#" if (x, y) in lit else "." for x in range(W)) for y in range(H))

    # ---- measures of a flock
    def together(self):
        """How much they fly the same way: 1 all the same, 0 every which way."""
        tx, ty = sum(self.vx), sum(self.vy)
        each = sum((a * a + b * b) ** 0.5 for a, b in zip(self.vx, self.vy))
        return (tx * tx + ty * ty) ** 0.5 / each if each else 0

    def spread(self):
        """The mean distance from a bird to its nearest neighbour, in dots."""
        out = 0
        for i in range(N):
            out += min(max(abs(self.x[i] - self.x[j]), abs(self.y[i] - self.y[j])) for j in range(N) if j != i)
        return out / N


def roam(rounds=3000, **knobs):
    """The share of the birds' time spent in the fullest quarter of the picture."""
    f = Flock(**knobs).run(100)
    q = [0, 0, 0, 0]
    for _ in range(rounds):
        f.run(1)
        for x, y in zip(f.x, f.y):
            q[(x >= W // 2) + 2 * (y >= H // 2)] += 1
    return max(q) / sum(q)


def crossings(rounds=3000, **knobs):
    """How often a bird is on a post, and how often within sight of one, as shares of all bird turns."""
    f = Flock(**knobs).run(100)
    on = near = 0
    for _ in range(rounds):
        f.run(1)
        for x, y in zip(f.x, f.y):
            d = min(max(abs(x - px), abs(y - py)) for px, py in POSTS[:f.posts])
            on += d <= 1
            near += d < POST_NEAR
    return on / (rounds * N), near / (rounds * N)


def measure(rounds=400, **knobs):
    f = Flock(**knobs).run(200)
    tog = spr = 0
    for _ in range(rounds):
        f.run(1)
        tog += f.together()
        spr += f.spread()
    return tog / rounds, spr / rounds


def checks():
    """The room's moment, as numbers. -> list of (ok, text)."""
    out = []
    alone, _ = measure(sep=0, ali=0, coh=0)
    t, sp = measure()
    out.append((t > 0.7 and alone < 0.35, f"all three rules: they fly together {t:.2f} (1 is all one way); with no rules {alone:.2f}"))
    na, _ = measure(ali=0)
    out.append((na < 0.5, f"ALIGN at 0: together falls to {na:.2f}"))
    _, nc = measure(coh=0)
    out.append((nc > sp * 1.4, f"COHERE at 0: the nearest neighbour is {nc:.1f} dots off, not {sp:.1f}"))
    _, ns = measure(sep=0)
    out.append((ns < 1.2, f"SEPARATE at 0: they pile up, {ns:.1f} dots apart"))
    full = roam()
    out.append((full < 0.4, f"left alone they roam: the fullest quarter of the picture has {100 * full:.0f}% of their time"))
    on, near = crossings(posts=2)
    tp, _ = measure(posts=2)
    out.append((on < 0.002 and near > 0.01 and tp > 0.6,
                f"two posts: a bird is within sight of one {100 * near:.1f}% of the time and on one {100 * on:.2f}%; "
                f"they still fly together, {tp:.2f}"))
    return out


if __name__ == "__main__":
    for ok, text in checks():
        print(("ok    " if ok else "FAIL  ") + text)
    print(Flock().run(300).text())
