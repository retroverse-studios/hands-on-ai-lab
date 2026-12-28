"""Threshold dial: the reference model.

    python3 sims/threshold_model.py

From AI Toys' Threshold Dial (its SPEC.md and index.html), with the toy's
own data: 1,000 units off a line in a day, 50 of them faulty. A model gives
each a fault score, 0 to 100; every unit at or above the threshold is
flagged. The headline accuracy is how many it gets right of the 1,000.

The good units are the toy's: 950 scores from its mulberry32 dice, seed 41,
a bell curve of mean 30 and spread 14 by Box-Muller, rounded and held to 0
to 100. The faulty ones are the toy's frozen scores, 30 from line A and 20
from line B. The cartridge keeps these as tables and does every count, sum
and division itself.
"""
import math

N_GOOD, N_FAULT = 950, 50
LINE_A = [35, 50, 50, 54, 56, 57, 58, 58, 59, 61, 62, 63, 64, 65, 65, 65, 65, 70, 71, 71, 72, 72, 73, 74, 78, 78, 79, 80, 83, 92]
LINE_B = [31, 38, 42, 45, 45, 46, 47, 48, 50, 50, 52, 52, 57, 60, 60, 60, 61, 67, 69, 76]
MISS, ALARM = 400, 5            # what a missed fault costs, and a false alarm, in dollars
PRESETS = (64, 31, 42, 100)     # fire: highest accuracy, catch every fault, cheapest, flag nothing


def mulberry32(a):
    a &= 0xFFFFFFFF

    def imul(x, y):
        return (x * y) & 0xFFFFFFFF

    def nxt():
        nonlocal a
        a = (a + 0x6D2B79F5) & 0xFFFFFFFF
        t = imul(a ^ (a >> 15), 1 | a)
        t = ((t + imul(t ^ (t >> 7), 61 | t)) & 0xFFFFFFFF) ^ t
        return ((t ^ (t >> 14)) & 0xFFFFFFFF) / 4294967296
    return nxt


def good_histogram():
    rnd = mulberry32(41)
    h = [0] * 101
    for _ in range(N_GOOD):
        u = max(rnd(), 1e-9)
        v = rnd()
        z = math.sqrt(-2 * math.log(u)) * math.cos(2 * math.pi * v)
        s = min(100, max(0, 30 + z * 14))
        h[int(math.floor(s + 0.5))] += 1        # JavaScript's Math.round
    return h


GOOD = good_histogram()


def stats(t):
    tp_a = sum(s >= t for s in LINE_A)
    tp_b = sum(s >= t for s in LINE_B)
    tp = tp_a + tp_b
    fp = sum(GOOD[t:])
    fn, tn = N_FAULT - tp, N_GOOD - fp
    return dict(tp=tp, fp=fp, fn=fn, tn=tn, tp_a=tp_a, tp_b=tp_b, right=tp + tn,
                cost=fn * MISS + fp * ALARM)


def cheapest():
    """The threshold with the lowest cost, the lowest of a tie."""
    return min(range(101), key=lambda t: (stats(t)["cost"], t))


def best_accuracy():
    return max(range(101), key=lambda t: (stats(t)["right"], -t))


def tables():
    """What the cartridge keeps: the good units and the faults by score, line
    A's and line B's, a row's table and count, and line A's percents."""
    fault = [0] * 101
    fa = [0] * 101
    fb = [0] * 101
    for s in LINE_A:
        fault[s] += 1
        fa[s] += 1
    for s in LINE_B:
        fault[s] += 1
        fb[s] += 1
    row_t, row_k = [], []
    for y in range(64):
        if 26 <= y <= 62:                           # the bars stand on row 62: one dark row above the text
            row_t.append(0); row_k.append(63 - y)
        elif y in (1, 3, 5, 7):
            row_t.append(1); row_k.append((y + 1) // 2)
        elif y in (11, 13, 15):
            row_t.append(2); row_k.append((y - 9) // 2)
        else:
            row_t.append(0); row_k.append(0)
    pct_a = [int(n / 30 * 100 + 0.5) for n in range(31)]
    return dict(good=GOOD, fault=fault, fa=fa, fb=fb, row_t=row_t, row_k=row_k, pct_a=pct_a)


def picture(t):
    """The dots: the bars and pins, and the dotted line turned over on them."""
    tb = tables()
    src = (tb["good"], tb["fa"], tb["fb"])
    out = set()
    for y in range(64):
        k = tb["row_k"][y]
        if k:
            out |= {(x, y) for x in range(96) if src[tb["row_t"][y]][x] >= k}
    if t <= 95:
        out ^= {(t, y) for y in range(0, 64, 2)}
    return out


def checks():
    out = []
    s = stats(64)
    out.append((best_accuracy() == 64 and s["right"] == 965 and s["tp"] == 21 and s["cost"] == 11630
                and round(s["tp_a"] / 30 * 100) == 60 and round(s["tp_b"] / 20 * 100) == 15,
                f"highest accuracy at {best_accuracy()}: 96.5%, {s['tp']} of 50 caught, line A {s['tp_a']} of 30, B {s['tp_b']} of 20, ${s['cost']:,}"))
    s = stats(100)
    out.append((s["right"] == 950 and s["cost"] == 20000, f"flag nothing: {s['right'] / 10}%, ${s['cost']:,}"))
    s = stats(42)
    out.append((cheapest() == 42 and s["right"] == 816 and s["tp"] == 47 and s["cost"] == 2105,
                f"cheapest at {cheapest()}: {s['right'] / 10}%, {s['tp']} of 50, ${s['cost']:,}"))
    s = stats(31)
    out.append((s["right"] == 564 and s["tp"] == 50 and s["cost"] == 2180, f"catch every fault at 31: {s['right'] / 10}%, ${s['cost']:,}"))
    out.append((sum(GOOD) == 950 and max(GOOD) < 40, f"the good units' tallest bar: {max(GOOD)}, at score {GOOD.index(max(GOOD))}"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
