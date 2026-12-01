"""Check the drink mixer in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_drinks.py

Beside sims/drinks_model.py, answered by a player with a taste of their
own: after every answer, once the glasses are filled or emptied, the
picture's top 64 rows dot for dot, both lines of text, the weights and
the drink offered are the model's. A taste it can learn (ice, not sugar),
one it cannot (ice or lemon, not both), RESET part way, and the weights
against their ends. Every frame is 262 lines.
"""
from room_test import Room
import drinks_model as dm


def state(r):
    w = [(r.v("W", i) ^ 0x80) - 0x80 for i in range(4)]
    b = (r.v("B") ^ 0x80) - 0x80
    return (w == r.m.w and b == r.m.b and r.v("OFF") == r.m.offer,
            f"weights {w} bias {b} offer {r.v('OFF')}, not {r.m.w} {r.m.b} {r.m.offer}")


def answer(r, yes):
    r.lab.press("U" if yes else "D")
    r.m.answer(yes)
    r.settle()


def taste_run(r, taste, n, what, every=1):
    right = []
    for k in range(n):
        d = r.m.offer
        right.append(r.m.says(d) == taste(d))
        answer(r, taste(d))
        if k % every == every - 1 or k == n - 1:
            r.compare(f"{what}, answer {k + 1}: right {sum(right[-10:])} of the last {min(10, len(right))}",
                      extra=[state(r)])


def main():
    r = Room("DK", 3, 33)
    r.open(dm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = dm.Room()
    r.settle()
    r.compare("the first drink: it says no to all", extra=[state(r)])
    taste_run(r, lambda d: dm.has(d, 0) and not dm.has(d, 1), 30, "ice, not sugar")
    r.results.append((all(r.m.says(d) == (dm.has(d, 0) and not dm.has(d, 1)) for d in range(16)),
                      "after 30 answers every glass is what the player would say"))
    lab.press(reset=True)
    r.m.reset()
    r.settle()
    r.compare("RESET: it forgets", extra=[state(r)])
    taste_run(r, lambda d: dm.has(d, 0) != dm.has(d, 3), 60, "ice or lemon, not both", every=6)
    for k in range(25):                  # always yes: the weights run to their top
        answer(r, True)
    r.compare("yes to everything, 25 times", extra=[state(r)])
    for k in range(40):
        answer(r, False)
    r.compare("then no to everything, 40 times", extra=[state(r)])
    r.finish(dm.checks())


if __name__ == "__main__":
    main()
