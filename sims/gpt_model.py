"""Tiny GPT: the reference model, in whole numbers.

    python3 sims/gpt_model.py

The 4,688-weight transformer that notebooks/atari_titles_gpt.ipynb trains on
the 671 titles of data/titles.txt, run with nothing but whole-number sums,
the way the 6507 will run it. The weights are the notebook's, in a byte
each (notebooks/titles_gpt_8bit.npz). What is new here is everything between
the weights: the activations, attention's weighting, its division, and the
dice roll at the end, each defined to the bit.

The cartridge (src/rooms/gpt.inc) must write the same letters as this, from
the same dice.

The arithmetic, all of it:

- The running total for a letter (the "residual stream", 16 numbers) is
  signed 16-bit, in 256ths.
- Whatever goes into a layer is first cut to a signed byte, in 16ths: the
  total shifted down four, held to -127 to 127. Every multiply is then a
  signed byte by a signed byte, and two sizes add up to 254 at most, which
  is what lets the console multiply with one table of squares.
- A weight is a signed byte, in 64ths (proj's in 128ths).
- A layer's output is the exact sum of its products, shifted down to 256ths
  (rounded down). An input of 0 is skipped: ReLU makes many.
- The query, keys and values are bytes in 16ths. Keys and values are kept
  for every letter so far: they are what attention looks back at.
- A score is the query times a key, halved, in 16ths. Scores go through a
  table of e^-x, 256 bytes, for weights of 0 to 127. Attention's output is
  the weighted sum of the values divided by the weights' total: a byte.
- The next letter is picked from the same table, by a 16-bit roll of the
  lab's dice. TEMPERATURE scales the scores before the table.
"""
import math, os, random
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
ALPHA = " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
VOCAB = len(ALPHA) + 1      # 0: a title's start or end
EMBED, HEADS, HD, MLP = 16, 4, 4, 64
WIDTH = 23                  # letters in a title at most: the screen's line, less a mark for the start
BLOCK = WIDTH + 1           # places the room reads: the start, then the letters
TRAINED = 25                # and the model was trained on: scoring reads real titles of 24 letters
LINES = 6                   # finished titles on the page
SEED = 0x2600
TEMPS = (("0.5", 32), ("0.7", 23), ("1.0", 16), ("1.5", 11))   # the knob: 16 / temperature
A = ALPHA.index("A") + 1    # the symbol for A: FIRST's letters count on from it

# e^-x for x = 0 to 255 sixteenths, as 0 to 127: attention's weights and the dice's.
EXP = [round(127 * math.exp(-i / 16)) for i in range(256)]

NAMES = ("tok", "pos", "qkv", "proj", "fc", "out", "head")


def load():
    z = np.load(os.path.join(HERE, "..", "notebooks", "titles_gpt_8bit.npz"))
    assert str(z["chars"]) == ALPHA
    keys = ("tok_weight", "pos_weight", "blocks_0_qkv_weight", "blocks_0_proj_weight",
            "blocks_0_fc_weight", "blocks_0_out_weight", "head_weight")
    return {n: ([[int(x) for x in row] for row in z[k]], int(z[k + "_shift"])) for n, k in zip(NAMES, keys)}


W = load()


def titles():
    return [l.strip() for l in open(os.path.join(HERE, "..", "data", "titles.txt"))
            if l.strip() and not l.startswith("#")]


def split():
    """The notebook's test titles, kept back from training, and the rest."""
    t = titles()
    order = list(range(len(t)))
    random.Random(2600).shuffle(order)
    n = len(t) // 10
    return [t[i] for i in order[:n]], [t[i] for i in order[n:]]


class Count:
    def __init__(self):
        self.mults = self.divs = self.skipped = 0
        self.top = {}           # the largest size each kind of number reached

    def see(self, what, x):
        if abs(x) > self.top.get(what, 0):
            self.top[what] = abs(x)


def byte(x):
    """256ths to a signed byte in 16ths: rounded down, held to -127 to 127."""
    return max(-127, min(127, x >> 4))


def linear(x, name, count):
    """A layer. x: bytes in 16ths. Each output is the exact sum of x times its
    row of weights, shifted down to 256ths. An input of 0 is skipped, as the
    console skips it."""
    rows, shift = W[name]
    out = []
    for row in rows:
        acc = 0
        for xi, w in zip(x, row):
            if xi:
                count.mults += 1
                acc += xi * w
            else:
                count.skipped += 1
        count.see("sum", acc)
        out.append(acc >> (shift - 4))
    return out


def divide(n, s):
    """n / s, n's sign kept, the size rounded down. A weighted average of bytes,
    so a byte: eight steps of the console's long division."""
    q = abs(n) // s
    assert q <= 127
    return -q if n < 0 else q


class GPT:
    def __init__(self):
        self.keys = []          # for each letter so far, 16 bytes
        self.vals = []
        self.count = Count()

    def step(self, token):
        """Read one more token. -> the 38 scores for the token after it, in 256ths."""
        c = self.count
        t = len(self.keys)
        assert t < TRAINED
        tok, _ = W["tok"]
        pos, _ = W["pos"]
        h = [(a + b) * 4 for a, b in zip(tok[token], pos[t])]          # 64ths to 256ths
        qkv = [byte(x) for x in linear([byte(x) for x in h], "qkv", c)]
        q = qkv[:EMBED]
        self.keys.append(qkv[EMBED:2 * EMBED])
        self.vals.append(qkv[2 * EMBED:])
        att = []
        self.weights = []
        for hd in range(HEADS):
            d = slice(HD * hd, HD * hd + HD)
            scores = []
            for k in self.keys:
                acc = 0
                for qi, ki in zip(q[d], k[d]):
                    if qi and ki:
                        c.mults += 1
                        acc += qi * ki
                scores.append(acc >> 5)                                 # 256ths, halved, to 16ths
                c.see("score", scores[-1])
            top = max(scores)
            e = [EXP[min(255, top - s)] for s in scores]
            self.weights.append(e)
            total = sum(e)
            for i in range(HD):
                acc = 0
                for ej, v in zip(e, self.vals):
                    if ej and v[HD * hd + i]:
                        c.mults += 1
                        acc += ej * v[HD * hd + i]
                c.divs += 1
                att.append(divide(acc, total))
        h = [a + b for a, b in zip(h, linear(att, "proj", c))]
        f = [max(0, byte(x)) for x in linear([byte(x) for x in h], "fc", c)]
        rows, _ = W["out"]
        for o in range(EMBED):                                          # the console adds into 4h, then shifts:
            c.see("4h + out", 4 * h[o] + sum(fi * w for fi, w in zip(f, rows[o])))     # it must fit
        h = [a + b for a, b in zip(h, linear(f, "out", c))]
        for x in h:
            c.see("activation", x)
        logits = linear([byte(x) for x in h], "head", c)
        for x in logits:
            c.see("logit", x)
        return logits


def shares(logits, tk=16):
    """Each token's share for the dice: e^-(how far below the best score), with
    the scores multiplied by tk / 16 first. tk is 16 / temperature."""
    top = max(logits)
    return [EXP[min(255, ((top - l) * tk) >> 8)] for l in logits]


def odds(e):
    """The three biggest shares, the lower token first on a tie, each as
    (token, percent of all the shares, rounded down)."""
    total = sum(e)
    best = sorted(range(VOCAB), key=lambda i: (-e[i], i))[:3]
    return [(i, e[i] * 100 // total) for i in best]


def symbol(x):
    """How a token is shown on the screen: the end as a full stop, a space as _."""
    return "." if x == 0 else "_" if x == 1 else ALPHA[x - 1]


class Writer:
    """Titles, a letter at a time, from the same dice as Nearly English. A
    step is one letter written, or the title ended; the cartridge counts them."""

    def __init__(self, tk=23, first=0, rng=SEED):
        self.tk, self.first, self.rng = tk, first, rng
        self.g = None           # the model reading the title being written; None between titles
        self.last = 0           # the token it reads next
        self.cur = ""           # the title being written
        self.lines = []         # the finished titles on the page
        self.made = []          # every title finished
        self.steps = 0
        self.odds = None        # the last pick's three biggest shares
        self.att = None         # the last step's attention weights, a list for each head

    def roll(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF

    def pick(self, logits):
        e = shares(logits, self.tk)
        self.odds = odds(e)
        total = sum(e)
        r = self.roll() | self.roll() << 8
        target = (total * r) >> 16                  # 0 to total - 1
        for x, w in enumerate(e):
            if target < w:
                return x
            target -= w

    def step(self):
        self.steps += 1
        if self.g is None:                          # a title starts
            self.g = GPT()
            self.last = 0
            if self.first:                          # its first letter is given: no dice
                self.g.step(0)
                self.last = A + self.first - 1
                self.cur = ALPHA[self.last - 1]
                self.att = None
                return
        logits = self.g.step(self.last)
        self.att = self.g.weights
        x = self.pick(logits)
        if x:
            self.cur += ALPHA[x - 1]
            self.last = x
        if x == 0 or len(self.cur) == WIDTH:
            if self.cur:
                if len(self.lines) == LINES:        # the page is full: it is cleared first
                    self.lines = []
                self.lines.append(self.cur)
            self.made.append(self.cur)
            self.cur = ""
            self.g = None

    def title(self):
        n = len(self.made)
        while len(self.made) == n:
            self.step()
        return self.made[-1]


def complete(start, tk=23, rng=SEED, n=4):
    """n titles that begin with start, as the notebook's prompts do."""
    w = Writer(tk, rng=rng)
    out = []
    for _ in range(n):
        g = GPT()
        s = [0] + [ALPHA.index(ch) + 1 for ch in start]
        for x in s[:-1]:
            g.step(x)
        t, x = start, s[-1]
        while len(t) < WIDTH:
            x = w.pick(g.step(x))
            if x == 0:
                break
            t += ALPHA[x - 1]
        out.append(t)
    return out


def bits(names, count=None):
    """Bits per letter on the titles, from the shares the dice would use at
    temperature 1. A share of 0 is the console never writing that letter; the
    score counts it as half of the smallest share, and says how often."""
    tot = n = zeros = 0
    for t in names:
        g = GPT()
        s = [0] + [ALPHA.index(ch) + 1 for ch in t] + [0]
        for i in range(len(s) - 1):
            e = shares(g.step(s[i]))
            w = e[s[i + 1]]
            if not w:
                zeros += 1
                w = 0.5
            tot -= math.log2(w / sum(e))
            n += 1
        if count is not None:
            for k, v in g.count.top.items():
                count.see(k, v)
    return tot / n, zeros, n


def checks():
    out = []
    test, train = split()
    top = Count()
    b, zeros, n = bits(test, top)
    out.append((b < 3.6, f"on the 67 test titles: {b:.2f} bits per letter, in whole numbers "
                         f"(the notebook's, in floating point: 3.52); {zeros} of {n} letters had a share of 0"))
    bt, _, _ = bits(train, top)
    out.append((True, f"on the 604 titles it learned from: {bt:.2f}"))
    out.append((max(top.top.values()) < 1 << 15,
                "the largest numbers: " + ", ".join(f"{k} {v:,}" for k, v in sorted(top.top.items()))))
    w = Writer(16)
    made = [w.title() for _ in range(300)]
    real = set(titles())
    out.append((sum(m in real for m in made) < 10, f"of 300 titles written, {sum(m in real for m in made)} are real ones: "
                + " / ".join(made[:8])))
    for name, tk in TEMPS:
        w = Writer(tk)
        out.append((True, f"temperature {name}: " + " / ".join(w.title() for _ in range(6))))
    for start in ("SPACE ", "STAR ", "Q"):
        out.append((True, f"from {start.strip()}: " + " / ".join(complete(start))))
    w = Writer(23, first=19)
    fm = [w.title() for _ in range(20)]
    out.append((all(t[0] == "S" for t in fm), "with FIRST at S: " + " / ".join(fm[:5])))
    top = Count()
    for tk in (32, 11):
        w = Writer(tk)
        for _ in range(300):
            w.title()
            if w.g:
                pass
        for t in w.made:
            g = GPT()
            for x in [0] + [ALPHA.index(ch) + 1 for ch in t][:WIDTH - 1]:
                g.step(x)
            for k, v in g.count.top.items():
                top.see(k, v)
    out.append((max(top.top.values()) < 1 << 15, "and over 600 titles of its own, at temperatures 0.5 and 1.5: "
                + ", ".join(f"{k} {v:,}" for k, v in sorted(top.top.items()))))
    g = GPT()
    for x in [0] + [ALPHA.index(ch) + 1 for ch in "SPACE INVADERS"]:
        g.step(x)
    c = g.count
    out.append((True, f"the 15 steps of SPACE INVADERS: {c.mults:,} multiplies ({c.mults // 15} a letter), "
                      f"{c.skipped:,} skipped for a 0, {c.divs} divisions"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
