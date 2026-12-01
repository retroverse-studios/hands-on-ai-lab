"""Check Darts for pi in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_darts.py

Beside sims/darts_model.py: at each stop, 10, 100, 1000 and 10000 darts,
the picture's top 64 rows dot for dot and both lines of text are the
model's. Paused by fire part way, the darts so far are the model's dart
for dart. Fire at 10000 does nothing; RESET starts again. Every frame is
262 lines.
"""
from room_test import Room
import darts_model as dm


def main():
    r = Room("DT", 3, 29)
    r.open(dm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = dm.Room()
    n0 = lab.n
    for k, stop in enumerate(dm.STOPS):
        r.settle(most=3000)
        r.m.run_to_stop()
        same = r.v("N") | r.v("N", 1) << 8
        r.compare(f"stop {k + 1}, {stop} darts, {lab.n - n0} frames in", extra=[(same == stop, f"{same} darts, not {stop}")])
        if k == 1:                       # part way to 1000: paused, and on again
            lab.press(fire=True)
            lab.frames(12)
            lab.press(fire=True)
            n = r.v("N") | r.v("N", 1) << 8
            r.m.fire()
            while r.m.n < n:
                r.m.dart()
            r.m.running = False
            r.settle()
            r.compare(f"paused by fire at {n} darts")
        lab.press(fire=True)
        if k < 3:
            r.m.fire()
    r.settle()
    r.compare("fire at 10000 darts: nothing more")
    lab.frames(30)
    lab.press(reset=True)                # RESET: again, the register running on
    r.m.reset()
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("RESET: the first stop again, with new darts")
    lab.press(fire=True)                 # on, and RESET while the darts fly
    lab.frames(3)
    lab.frame(reset=True)
    r.m.reset()
    r.m.rng.v = r.v("RNG") | r.v("RNG", 1) << 8
    r.settle(most=3000)
    r.m.run_to_stop()
    r.compare("RESET while the darts fly")
    r.finish(dm.checks())


if __name__ == "__main__":
    main()
