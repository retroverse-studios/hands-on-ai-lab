"""Twelve steps: the reference model.

    python3 sims/drift_model.py

From AI Toys' Drift Compounds (its SPEC.md and index.html), with its data.
A workflow of 12 steps, each right with chance p. A run that goes wrong at
a step stays wrong: it does not crash, it carries on and delivers a
finished, plausible, wrong result. 100 runs, the beads. A checkpoint after
step c catches and fixes a run whose first uncaught error was at c - 2, c
- 1 or c: older drift has been built on and passes unseen.

The runs are the toy's: its mulberry32 dice, seed 7, one stream per
reliability, run by run, step by step: a step fails when a draw is above p.
The model works them out; the cartridge keeps them as a table, a bit a
step, and does the catching and counting itself.
"""
STOPS = (0.80, 0.85, 0.90, 0.95, 0.97, 0.99, 0.999)
LABELS = ("80%", "85%", "90%", "95%", "97%", "99%", "99.9")
HORIZON = 3
MAX_CP = 4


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


def trajectories(p):
    """For each of the 100 runs, the steps (1-12) that went wrong."""
    r = mulberry32(7)
    return [[s for s in range(1, 13) if r() > p] for _ in range(100)]


TRAJ = [trajectories(p) for p in STOPS]


def run(fails, cps):
    """True if the run ends right."""
    wrong = None
    for s in range(1, 13):
        if s in fails and wrong is None:
            wrong = s
        if s in cps and wrong is not None and wrong >= s - (HORIZON - 1):
            wrong = None
    return wrong is None


def tally(stop, cps):
    return [run(f, cps) for f in TRAJ[stop]]


def bits(fails):
    """A run as 12 bits: step s is bit s - 1."""
    return sum(1 << (s - 1) for s in fails)


def checks():
    out = []
    for stop, cps, want, what in ((3, (), 54, "95%, no checkpoints: the moment"), (5, (), 90, "99%, none"),
                                  (3, (12,), 64, "95%, one after 12: the review at the end"), (3, (6,), 65, "95%, one after 6"),
                                  (3, (3, 6, 9, 12), 100, "95%, after 3, 6, 9 and 12")):
        n = sum(tally(stop, cps))
        out.append((n == want, f"{what}: {n} of 100 right (the toy: {want})"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
