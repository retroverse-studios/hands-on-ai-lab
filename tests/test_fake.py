"""Check Real or fake in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_fake.py

Beside sims/fake_model.py: after every push, once its work is done, all
ten lines of text are the model's: every one of the 48 titles answered,
right and wrong, and the judge's answer and both scores each time; round
to the first title again; fire while a title waits for an answer, and
left or right once answered, doing nothing; RESET. The judge's sum for
every title is the model's. Every frame is 262 lines.
"""
import random
from room_test import Room
import fake_model as fm


def push(r, what):
    if what == "F":
        r.lab.press(fire=True)
        r.m.fire()
    elif what == "X":
        r.lab.press(reset=True)
        r.m.reset()
    else:
        r.lab.press(what)
        if r.m.state == fm.SHOW:
            r.m.answer(what == "R")
    r.settle()


def main():
    r = Room("RF", 1, 36)
    r.open(fm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = fm.Room()
    r.settle()
    r.compare("the first title", rows=0)
    rng = random.Random(5)
    sums = True
    for k in range(len(fm.TITLES) + 2):
        t, truth = fm.TITLES[r.m.i]
        push(r, "R" if rng.random() < 0.5 else "L")
        s = r.v("S") | r.v("S", 1) << 8
        s = s - 65536 if s & 0x8000 else s
        sums &= s == fm.score(t)
        if k % 4 == 0 or t in fm.STRANGE:
            r.compare(f"{t}: answered", rows=0)
        if k == 7:
            push(r, "L")                 # answered already: nothing
            r.compare("  left again: nothing", rows=0)
        push(r, "F")
        if k == 9:
            push(r, "F")                 # not answered yet: nothing
            r.compare("  fire before an answer: nothing", rows=0)
    r.results.append((sums, "the judge's sum is the model's for every title"))
    r.compare("round to the start again", rows=0)
    push(r, "X")
    r.compare("RESET: the first title, no scores", rows=0)
    r.finish(fm.checks())


if __name__ == "__main__":
    main()
