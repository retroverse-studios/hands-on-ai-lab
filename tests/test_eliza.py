"""Check ELIZA in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_eliza.py

Beside sims/eliza_model.py: after every push, once its work is done, all
ten lines of text are the model's: the log of eight, the sentence and the
knob line. Every start and every ending said, each start's answers round
more than once, the lists round both ways, the cursor under the word the
stick changes, the log scrolling, and RESET. Every frame is 262 lines.
"""
import random
from room_test import Room
import eliza_model as em


def push(r, what):
    if what == "F":
        r.lab.press(fire=True)
        r.m.say()
    elif what == "X":
        r.lab.press(reset=True)
        r.m.reset()
    else:
        r.lab.press(what)
        r.m.move(what)
    r.settle()


def cursor(r):
    x, y = r.m.cursor()
    return (r.z("cur") == 79 - y and r.v("SLOT") == r.m.slot, f"cursor row {79 - r.z('cur')}, slot {r.v('SLOT')}")


def main():
    r = Room("EZ", 2, 34)
    r.open(em.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = em.Room()
    r.settle()
    r.compare("the start: an empty log", rows=0, extra=[cursor(r)])
    push(r, "R")
    for k in range(5):                   # I AM A BANANA: the first ending is SAD, so down five
        push(r, "D")
    push(r, "F")
    r.compare("I AM A BANANA", rows=0, extra=[cursor(r)])
    rng = random.Random(3)
    for k in range(30):                  # every start and ending, at random
        for d in rng.choice(["L", "R"]) + rng.choice(["U", "D", "UU", "DD", "DDD", ""]):
            push(r, d)
        push(r, "F")
        if k % 3 == 2:
            r.compare(f"sentence {k + 2}", rows=0, extra=[cursor(r)])
    push(r, "L")
    for k in range(8):                   # the starts round, upwards
        push(r, "U")
    r.compare("the starts round, up", rows=0, extra=[cursor(r)])
    push(r, "X")
    r.compare("RESET: the log wiped", rows=0, extra=[cursor(r)])
    push(r, "F")
    r.compare("and a sentence after it", rows=0, extra=[cursor(r)])
    r.finish(em.checks())


if __name__ == "__main__":
    main()
