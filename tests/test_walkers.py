"""Check Random walkers in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_walkers.py

Beside sims/walkers_model.py: at each stop, 16, 64 and 256 steps, the
picture's top 64 rows dot for dot, both lines of text and every walker's
place are the model's; paused part way, the same; fire at the end does
nothing; RESET, at a stop and while they walk, starts again. Every frame
is 262 lines.
"""
from room_test import Room
import walkers_model as wm


def places(r):
    xs = [r.v("X", i) for i in range(wm.N)]
    ys = [r.v("Y", i) for i in range(wm.N)]
    return (xs == r.m.x and ys == r.m.y, "the walkers' places are not the model's")


def stops(r, what):
    n0 = r.lab.n
    for k, stop in enumerate(wm.STOPS):
        r.settle(most=2000)
        r.m.run_to_stop()
        r.compare(f"{what}, stop {k + 1}: {stop} steps, {r.lab.n - n0} frames in", extra=[places(r)])
        if k == 1:
            r.lab.press(fire=True)       # on, then paused part way
            r.lab.frames(20)
            r.lab.press(fire=True)
            r.settle()
            t = r.v("N") | r.v("N", 1) << 8
            r.m.fire()
            while r.m.t < t:
                r.m.step()
            r.m.running = False
            r.compare(f"paused by fire at {t} steps", extra=[places(r)])
        r.lab.press(fire=True)
        r.m.fire()


def main():
    r = Room("RW", 2, 31)
    r.open(wm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = wm.Room()
    stops(r, "first walk")
    r.settle()
    r.m.fire()                           # (fire at 256 does nothing)
    r.compare("fire at 256 steps: nothing more", extra=[places(r)])
    lab.frame(reset=True)
    r.m.reset()
    r.m.rng.v = r.v("RNG") | r.v("RNG", 1) << 8
    lab.frames(3)
    r.settle(most=2000)
    r.m.run_to_stop()
    r.compare("RESET: from the middle again", extra=[places(r)])
    lab.press(fire=True)
    r.m.fire()
    lab.frames(10)
    lab.frame(reset=True)                # RESET while they walk
    r.m.reset()
    r.m.rng.v = r.v("RNG") | r.v("RNG", 1) << 8
    lab.frames(3)
    stops(r, "RESET while walking")
    r.finish(wm.checks())


if __name__ == "__main__":
    main()
