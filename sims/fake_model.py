"""Real or fake: the reference model.

    python3 sims/fake_model.py

A title appears. Was it a real Atari 2600 game, or did Tiny GPT, the
cartridge's own transformer, make it up? You say, then a small judge
says: a count of which pairs of letters turn up in real titles and which
in made-up ones. Both scores are kept. Real titles are often stranger than
the fakes (TAX AVOIDERS, KWIBBLE, MARINEFLIEGER were all sold), and the
judge, knowing only letter pairs, does about as well as people do. One
model's output is another's test: the idea behind training a generator
against a judge.

What the 6507 does, exactly:

- 48 titles, 24 real (from data/titles.txt) and 24 made up (sims/gpt_model.py
  at temperature 0.5, none of them real), in a fixed shuffled order.
- The judge: each character is a class, 0 the start or end, 1 a space, 2 a
  digit, 3 to 28 the letters. Each pair of neighbours, the start and end
  included, has a weight, a signed byte: 8 times the natural log of how
  much likelier it is in made-up titles than real ones, counted on 647 real
  titles and 600 made-up ones that are not among the 48. The sum over a
  title, over 0, says made up.
- Left says real, right says made up. Then fire for the next title, round.
  The scores count to 99.
"""
import math, os, random, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import help_ok, WIDTH   # noqa: E402
import gpt_model as gpt                # noqa: E402

N = 29
SHOW, REVEAL = 0, 1
STRANGE = ["TAX AVOIDERS", "JOURNEY ESCAPE", "KWIBBLE", "MARINEFLIEGER"]
KNOBS = {SHOW: "LEFT: REAL  RIGHT: FAKE", REVEAL: "FIRE: NEXT TITLE"}
SAID = {False: "IT WAS A REAL GAME.", True: "TINY GPT MADE IT UP."}
HELP = ["      REAL OR FAKE      ", "", "A REAL ATARI GAME, OR   ", "ONE TINY GPT MADE UP?   ",
        "YOU SAY, THEN A JUDGE   ", "THAT KNOWS ONLY WHICH   ", "LETTER PAIRS ARE COMMON.",
        "LEFT: REAL. RIGHT: FAKE.", "FIRE: NEXT. RESET: AGAIN", "FIRE TO START           "]
assert help_ok(HELP)


def made_up(seed, n, real, avoid=()):
    w = gpt.Writer(32, rng=seed)
    out = []
    while len(out) < n:
        t = w.title()
        if t and t not in real and len(t) >= 4 and t not in out and t not in avoid:
            out.append(t)
    return out


def build():
    real = gpt.titles()
    rs = set(real)
    shown_fake = made_up(0x1F2E, 24, rs)
    rnd = random.Random(1982)
    pool = [t for t in real if len(t) <= 23 and t not in STRANGE]
    shown_real = STRANGE + rnd.sample(pool, 24 - len(STRANGE))
    train_fake = made_up(0x5A11, 600, rs, shown_fake)
    train_real = [t for t in real if t not in shown_real]
    order = [(t, False) for t in shown_real] + [(t, True) for t in shown_fake]
    random.Random(2600).shuffle(order)
    return order, train_real, train_fake


def cls(c):
    if c == " ":
        return 1
    if c.isdigit():
        return 2
    return 3 + ord(c) - 65


def pairs(t):
    s = [0] + [cls(c) for c in t] + [0]
    return list(zip(s, s[1:]))


def weights(train_real, train_fake):
    def counts(ts):
        c = [[1] * N for _ in range(N)]
        for t in ts:
            for a, b in pairs(t):
                c[a][b] += 1
        return c
    cf, cr = counts(train_fake), counts(train_real)
    tf, tr = sum(map(sum, cf)), sum(map(sum, cr))
    return [[max(-127, min(127, round(8 * math.log((cf[a][b] / tf) / (cr[a][b] / tr))))) for b in range(N)]
            for a in range(N)]


TITLES, TRAIN_REAL, TRAIN_FAKE = build()
W = weights(TRAIN_REAL, TRAIN_FAKE)


def score(t):
    return sum(W[a][b] for a, b in pairs(t))


def judge(t):
    """True: the judge says made up."""
    return score(t) > 0


class Room:
    def __init__(self):
        self.reset()

    def reset(self):
        self.i = 0
        self.state = SHOW
        self.you = self.machine = self.n = 0
        self.said = None

    def answer(self, fake):
        if self.state != SHOW:
            return
        t, truth = TITLES[self.i]
        self.said = fake
        self.machine_said = judge(t)
        if self.n < 99:
            self.n += 1
            self.you += fake == truth
            self.machine += self.machine_said == truth
        self.state = REVEAL

    def fire(self):
        if self.state == REVEAL:
            self.i = (self.i + 1) % len(TITLES)
            self.state = SHOW

    def lines(self):
        t, truth = TITLES[self.i]
        out = {8 * k: "" for k in range(10)}
        out[0] = f"TITLE {self.i + 1:2d}: REAL OR FAKE?"
        out[16] = " " * ((WIDTH - len(t)) // 2) + t
        if self.state == REVEAL:
            word = {False: "REAL", True: "FAKE"}
            out[32] = f"YOU: {word[self.said]}  MACHINE: {word[self.machine_said]}"
            out[40] = SAID[truth]
        out[64] = f"YOU {self.you:2d}/{self.n:2d}  MACHINE {self.machine:2d}/{self.n:2d}"
        out[72] = KNOBS[self.state]
        return {k: v.ljust(WIDTH) for k, v in out.items()}


def checks():
    out = []
    right = sum(judge(t) == f for t, f in TITLES)
    trained = (sum(judge(t) for t in TRAIN_FAKE) + sum(not judge(t) for t in TRAIN_REAL)) / (len(TRAIN_FAKE) + len(TRAIN_REAL))
    out.append((right > 24, f"the judge is right on {right} of the 48 shown, {100 * trained:.0f}% of the titles it counted"))
    worst = max(abs(score(t)) for t, _ in TITLES)
    out.append((worst < 32000 and all(len(t) <= 23 for t, _ in TITLES), f"every sum fits 16 bits: {worst} at most"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    print(TITLES[:6])
