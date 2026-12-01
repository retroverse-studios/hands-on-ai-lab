"""The drink mixer: the reference model.

    python3 sims/drinks_model.py

A machine learns your taste. It offers a drink, says whether it thinks you
will like it, and you say whether you do. Each drink is four yes-or-no
ingredients: ice, sugar, fizz and lemon. The machine is one neuron:
four weights and a bias. When it guesses wrong it moves each weight one
step toward your answer, for the ingredients that drink has: the
perceptron's rule. The sixteen glasses show what it would say for each
drink, filled for yes, so you watch its idea of your taste change.

In whole numbers the 6507 does exactly:

- Drink d (0 to 15) has ice if bit 3 is set, sugar bit 2, fizz bit 1,
  lemon bit 0. Its sum is the bias plus the weights of what it has; the
  machine says yes if the sum is over 0.
- You answer yes (up) or no (down). If the machine was wrong, each weight
  of what the drink has, and the bias, go one step toward your answer,
  held within -9 and 9.
- The next drink offered is a roll of the shift register, & 15.
- Glass d is at column 24 (d % 4), row 16 (d // 4): its sides at columns
  x + 7 and x + 16, rows y to y + 6, its bottom at row y + 6; filled, the
  dots x + 8 to x + 15 of rows y + 2 to y + 5.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import Rng, help_ok, text_dots, WIDTH   # noqa: E402

SEED = 0x3D19
NAMES = "ISFL"                          # ice, sugar, fizz, lemon
LIMIT = 9
HELP = ["    THE DRINK MIXER     ", "", "IT OFFERS A DRINK AND   ", "GUESSES IF YOU WILL LIKE",
        "IT. TELL IT. ONE NEURON:", "A WEIGHT FOR ICE, SUGAR,", "FIZZ AND LEMON. FILLED  ",
        "GLASSES: IT THINKS YES. ", "UP: YES. DOWN: NO.      ", "FIRE TO START           "]
assert help_ok(HELP)


def label(d):
    return "".join(NAMES[i] if d & (8 >> i) else "." for i in range(4))


def labels_line(r):
    return "".join(label(4 * r + c) + "  " for c in range(4))


def has(d, i):
    return d >> (3 - i) & 1


class Room:
    def __init__(self):
        self.rng = Rng(SEED)
        self.reset()

    def reset(self):
        self.w = [0, 0, 0, 0]
        self.b = 0
        self.offer = self.rng.roll() & 15

    def says(self, d):
        return self.b + sum(self.w[i] for i in range(4) if has(d, i)) > 0

    def answer(self, yes):
        d = self.offer
        if self.says(d) != yes:
            step = 1 if yes else -1
            for i in range(4):
                if has(d, i):
                    self.w[i] = max(-LIMIT, min(LIMIT, self.w[i] + step))
            self.b = max(-LIMIT, min(LIMIT, self.b + step))
        self.offer = self.rng.roll() & 15

    def glass(self, d):
        x, y = 24 * (d % 4), 16 * (d // 4)
        dots = {(x + 7, y + k) for k in range(7)} | {(x + 16, y + k) for k in range(7)}
        dots |= {(x + k, y + 6) for k in range(7, 17)}
        if self.says(d):
            dots |= {(x + k, y + j) for k in range(8, 16) for j in range(2, 6)}
        return dots

    def picture(self):
        pic = set()
        for d in range(16):
            pic |= self.glass(d)
        for r in range(4):
            pic |= text_dots(labels_line(r), 0, 16 * r + 8)
        return pic

    def cursor(self):
        d = self.offer
        return 24 * (d % 4) + 11, 16 * (d // 4) + 1

    def lines(self):
        yes = "YES" if self.says(self.offer) else "NO "
        ws = " ".join(f"{NAMES[i]}{self.w[i]:+d}" for i in range(4))
        return {64: f"{label(self.offer)} I SAY {yes}. YOU?".ljust(WIDTH),
                72: f"{ws} BIAS{self.b:+d}".ljust(WIDTH)}


def play(taste, n, room=None):
    """n answers by a player whose taste is taste(d); how many the machine
    said right in the last ten."""
    r = room or Room()
    right = []
    for _ in range(n):
        d = r.offer
        right.append(r.says(d) == taste(d))
        r.answer(taste(d))
    return r, sum(right[-10:])


def checks():
    out = []
    ice_not_sugar = lambda d: has(d, 0) and not has(d, 1)
    r, k = play(ice_not_sugar, 40)
    full = all(r.says(d) == ice_not_sugar(d) for d in range(16))
    out.append((full, f"ice but not sugar: after 40 answers, right {k} of the last 10, every glass right: {full}"))
    xor = lambda d: has(d, 0) != has(d, 3)
    r, k = play(xor, 200)
    wrong = sum(r.says(d) != xor(d) for d in range(16))
    out.append((wrong > 0, f"ice or lemon, not both: after 200 answers still {wrong} glasses wrong. One neuron cannot"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    print(Room().lines())
