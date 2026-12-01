"""Check Peg board in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_pegs.py

Beside sims/pegs_model.py: at each stop, 10, 100 and 500 balls, the
picture's top 64 rows dot for dot and both lines of text are the model's,
level and leaning both ways, with a pause part way, the lean against its
ends, and RESET. Every frame is 262 lines.
"""
from room_test import Room
import pegs_model as pm


def sync(r):
    r.m.rng.v = r.v("RNG") | r.v("RNG", 1) << 8


def push(r, stick="", reset=False):
    """A push whose restart the model follows from the register as it is then."""
    r.lab.frame(stick=stick, reset=reset)
    sync(r)
    r.lab.frames(3)


def all_stops(r, what):
    n0 = r.lab.n
    for k, stop in enumerate(pm.STOPS):
        r.settle(most=3000)
        r.m.run_to_stop()
        r.compare(f"{what}, stop {k + 1}: {stop} balls, {r.lab.n - n0} frames in")
        if k < 2:
            r.lab.press(fire=True)
            r.m.fire()


def main():
    r = Room("PG", 4, 30)
    r.open(pm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = pm.Room()
    all_stops(r, "level")
    lab.press(fire=True)
    r.settle()
    r.compare("fire at 500: nothing more")
    r.m.lean_by(1)
    push(r, "U")
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("up: leaning right, 5 in 8, from the start")
    lab.press(fire=True)                 # on, and paused part way
    r.m.fire()
    lab.frames(8)
    lab.press(fire=True)
    r.settle()
    n = r.v("N") | r.v("N", 1) << 8
    while r.m.n < n:
        r.m.ball()
    r.m.running = False
    r.compare(f"paused by fire at {n} balls")
    lab.press(fire=True)
    r.m.fire()
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("on to the stop")
    for d in range(3):
        r.m.lean_by(1)
        push(r, "U")
    push(r, "U")                         # 7 is the most: nothing
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("up to 7 in 8, and up again: still 7")
    lab.press(fire=True)
    r.m.fire()
    r.settle(most=3000)
    r.m.run_to_stop()
    lab.press(fire=True)
    r.m.fire()
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("7 in 8, 500 balls")
    for d in range(6):
        r.m.lean_by(-1)
        push(r, "D")
    push(r, "D")
    all_stops(r, "down to 1 in 8, and down again")
    push(r, reset=True)
    r.m.reset()
    sync(r)
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("RESET: empty bins, the lean kept")
    r.finish(pm.checks())


if __name__ == "__main__":
    main()
