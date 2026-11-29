"""The reference model of Hands-on AI Lab's neural network.

This file is the specification of the network's arithmetic, written as code.
docs/04-maths-spec.md explains it in words. The 6507 code must give the same
bytes as this, step for step, so every operation here is one the 6507 does
exactly: whole numbers, exact products, and shifts that round down.

    python3 sims/nn_model.py stats        how often it learns, and how fast
    python3 sims/nn_model.py trace N      the weights after each of N steps: the answer key
    python3 sims/nn_model.py tables       write the two 256-byte tables as dasm source
"""
import math
import sys

# ---------------------------------------------------------------- the tables, in ROM

# SIG[i]: the squashing curve. Index 128 is a sum of 0, and each step of the
# index is a sum of 32 (one eighth of 1.0), so the table covers sums of -16.0
# to +16.0, laid over the usual sigmoid from -4 to +4: the curve is the
# textbook one stretched four times wider.
SIG = [min(255, max(0, round(255 / (1 + math.exp(-(i - 128) / 32))))) for i in range(256)]

# DER[a]: the slope of the curve at activation a, a(255-a)/256, rounded down.
DER = [(a * (255 - a)) >> 8 for a in range(256)]

WMIN, WMAX = -32768, 32767


# ---------------------------------------------------------------- the operations

def mul(w, b):
    """The one multiply: a signed 16-bit w times b, where b is 0 to 255, or
    -255 to 255 for a delta. The exact product, then rounded down by 256.
    The 6507 forms the exact 24-bit product and keeps its top two bytes."""
    assert WMIN <= w <= WMAX and -255 <= b <= 255
    return (w * b) >> 8


def squash(s):
    """A neuron's output from its sum s."""
    i = (s >> 5) + 128
    return SIG[0 if i < 0 else 255 if i > 255 else i]


def sat(w):
    return WMIN if w < WMIN else WMAX if w > WMAX else w


# ---------------------------------------------------------------- the random numbers

def lfsr(state):
    """One step of a 16-bit Galois LFSR, taps $B400. Never 0."""
    low = state & 1
    state >>= 1
    if low:
        state ^= 0xB400
    return state


# ---------------------------------------------------------------- the network

class Net:
    """N inputs, H hidden neurons (0 means one neuron, no hidden layer), one output.
    w1[j]: hidden neuron j's weights, one per input, then its bias.
    w2: the output's weights, one per hidden neuron (or per input if H = 0), then its bias.
    The bias works as an extra input that is always 255."""

    def __init__(self, n_in=2, hidden=2, seed=1, shift=3):
        self.n, self.h, self.shift = n_in, hidden, shift
        self.rng = seed
        self.w1 = [[self.rand() for _ in range(n_in + 1)] for _ in range(hidden)]
        self.w2 = [self.rand() for _ in range((hidden or n_in) + 1)]

    def rand(self):
        """A starting weight from -256 to 255: -1.0 to just under +1.0.
        Sixteen steps of the LFSR for each, so no two weights share bits:
        one step only shifts the state along by one bit."""
        for _ in range(16):
            self.rng = lfsr(self.rng)
        return (self.rng & 0x1FF) - 256

    def forward(self, x):
        xb = list(x) + [255]
        if self.h:
            hid = [squash(sum(mul(w, a) for w, a in zip(row, xb))) for row in self.w1]
            hb = hid + [255]
        else:
            hid, hb = [], xb
        out = squash(sum(mul(w, a) for w, a in zip(self.w2, hb)))
        return hid, hb, out

    def train(self, x, t):
        """One example: forward, then every weight moves once. Returns the output before the move."""
        xb = list(x) + [255]
        hid, hb, o = self.forward(x)
        d_o = mul(t - o, DER[o])                          # -63 to 63
        # hidden deltas from the old output weights, before any weight moves
        d_h = [mul(mul(self.w2[j], d_o), DER[hid[j]]) for j in range(self.h)]
        for j in range(self.h):
            row = self.w1[j]
            for k in range(self.n + 1):
                row[k] = sat(row[k] + (mul(d_h[j], xb[k]) << self.shift))
        for j in range(len(self.w2)):
            self.w2[j] = sat(self.w2[j] + (mul(d_o, hb[j]) << self.shift))
        return o

    def weights(self):
        return [w for row in self.w1 for w in row] + list(self.w2)


# Iced or hot: inputs are how hot the day is and how hot the drink is.
# You enjoy it when exactly one is hot. That is XOR.
XOR = [((0, 0), 0), ((0, 255), 255), ((255, 0), 255), ((255, 255), 0)]


def right(o, t):
    return (o >= 128) == (t >= 128)


def sure(o, t):
    return abs(o - t) < 64


def learn(hidden, seed, shift, max_epochs=3000, data=XOR):
    """Epochs until all four are right, and until all four are right by a
    clear margin (within a quarter of the target). None if never."""
    net = Net(2, hidden, seed, shift)
    first_right = first_sure = None
    for ep in range(1, max_epochs + 1):
        for x, t in data:
            net.train(x, t)
        outs = [(net.forward(x)[2], t) for x, t in data]
        if first_right is None and all(right(o, t) for o, t in outs):
            first_right = ep
        if all(sure(o, t) for o, t in outs):
            first_sure = ep
            break
    return first_right, first_sure


def _one(args):
    return learn(*args)


# Starting seeds for the statistics: random 16-bit values, not 1, 2, 3...,
# because nearby seeds give nearby weights.
import random as _random
SEEDS = _random.Random(2600).sample(range(1, 65536), 5000)


def stats(seeds=200):
    from multiprocessing import Pool
    cases = [(h, s) for h in (0, 2, 3, 4) for s in (1, 2, 3, 4)]
    print(f"XOR, {seeds} random starts each, up to 3000 epochs (an epoch is all four drinks once)")
    print("hidden  rate   all right       median epochs   all sure        median epochs")
    with Pool() as pool:
        for h, s in cases:
            res = pool.map(_one, [(h, seed, s) for seed in SEEDS[:seeds]])
            r = sorted(e for e, _ in res if e)
            u = sorted(e for _, e in res if e)
            med = lambda v: str(v[len(v) // 2]) if v else "-"
            print(f"{h:>6}  {1 << s:>4}   {len(r):>4} of {seeds}     {med(r):>8}        "
                  f"{len(u):>4} of {seeds}     {med(u):>8}")


def trace(steps, hidden=2, seed=1, shift=3):
    net = Net(2, hidden, seed, shift)
    print(f"# hidden {hidden}, seed {seed}, rate {1 << shift}. Step 0 is the starting weights.")
    print("0 " + " ".join(str(w) for w in net.weights()))
    for i in range(steps):
        x, t = XOR[i % 4]
        o = net.train(x, t)
        print(f"{i + 1} out {o} " + " ".join(str(w) for w in net.weights()))


def tables(path):
    with open(path, "w") as f:
        f.write("; made by sims/nn_model.py tables. Do not edit.\n")
        for name, tab in (("Sig", SIG), ("Der", DER)):
            f.write(f"{name}\n")
            for i in range(0, 256, 16):
                f.write("        .byte " + ",".join(f"${v:02X}" for v in tab[i:i + 16]) + "\n")
    print("wrote", path)


if __name__ == "__main__":
    cmd = sys.argv[1] if len(sys.argv) > 1 else "stats"
    if cmd == "stats":
        stats(int(sys.argv[2]) if len(sys.argv) > 2 else 200)
    elif cmd == "trace":
        trace(int(sys.argv[2]) if len(sys.argv) > 2 else 20)
    elif cmd == "tables":
        tables(sys.argv[2] if len(sys.argv) > 2 else "nn_tables.inc")
