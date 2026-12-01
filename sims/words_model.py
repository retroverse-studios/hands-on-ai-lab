"""Good or bad: the reference model.

    python3 sims/words_model.py

A sentiment model of the simplest kind: every word has a weight, and a
phrase's score is the sum of its words' weights. Above 0 it says GOOD,
below 0 BAD, at 0 it cannot say. It has no idea of order: NOT GOOD is
NOT plus GOOD, and NOT starts at 0, so NOT GOOD is good.

It learns as the perceptron does: you give your verdict, thumb up or down,
and if it was wrong (or could not say), each word in the phrase moves one
step your way, to -9 or 9 at most. If it was right, nothing changes.

No weights can get GOOD, BAD, NOT GOOD and NOT BAD all right, because
NOT would have to be below -GOOD (so below 0) and above -BAD (so above 0).
A sum of words cannot say "not".
"""
WORDS = ("GOOD", "BAD", "GREAT", "AWFUL", "FUN", "DULL", "LOVE", "HATE", "NOT", "VERY", "GAME", "MUSIC")
START = (2, -2, 3, -3, 2, -2, 3, -3, 0, 0, 0, 0)
SLOTS = 4
WIDTH = 24
METER_ROW, NEEDLE_TOP, NEEDLE_BOT = 57, 54, 60
HELP = ["       GOOD OR BAD      ", "", "EVERY WORD HAS A WEIGHT.", "A PHRASE IS GOOD IF ITS ",
        "WORDS ADD UP ABOVE 0.   ", "LEFT, RIGHT: A WORD'S   ", "PLACE. UP, DOWN: ITS    ",
        "WORD. FIRE, THEN UP OR  ", "DOWN: TEACH IT GOOD/BAD.", "FIRE TO START           "]
assert all(len(t) <= WIDTH for t in HELP) and all(len(w) <= 5 for w in WORDS)


def fw(v):
    """A weight in two characters: +2, -3, or a space and 0."""
    return f"+{v}" if v > 0 else f"-{-v}" if v < 0 else " 0"


class Room:
    def __init__(self):
        self.w = list(START)
        self.phrase = [0] * SLOTS                   # 0 empty, else a word's index + 1
        self.slot = 0
        self.asking = False
        self.taught = 0

    def reset(self):
        """RESET: the words' weights as they started. The phrase stays."""
        self.w = list(START)
        self.taught = 0
        self.asking = False

    def score(self):
        return sum(self.w[p - 1] for p in self.phrase if p)

    def says(self):
        s = self.score()
        return "GOOD" if s > 0 else "BAD" if s < 0 else "???"

    # --- the controls
    def left(self):
        if not self.asking:
            self.slot = (self.slot - 1) % SLOTS

    def right(self):
        if not self.asking:
            self.slot = (self.slot + 1) % SLOTS

    def updown(self, d):
        """Up is +1. Asking: up teaches GOOD, down BAD. Otherwise: the next
        or the last word in the slot, round through empty."""
        if self.asking:
            self.teach(1 if d > 0 else -1)
            return
        self.phrase[self.slot] = (self.phrase[self.slot] + d) % (len(WORDS) + 1)

    def fire(self):
        self.asking = not self.asking

    def teach(self, y):
        s = self.score()
        if (s > 0 and y > 0) or (s < 0 and y < 0):
            pass                                    # right: nothing to learn
        else:
            for p in self.phrase:
                if p:
                    self.w[p - 1] = max(-9, min(9, self.w[p - 1] + y))
        self.taught = min(99, self.taught + 1)
        self.asking = False

    # --- the screen
    def lines(self):
        out = {}
        used = {p - 1 for p in self.phrase if p}
        for i in range(len(WORDS) // 2):
            a, b = 2 * i, 2 * i + 1
            out[8 * i] = ("  " + (">" if a in used else " ") + WORDS[a].ljust(6) + fw(self.w[a]) + "   "
                          + (">" if b in used else " ") + WORDS[b].ljust(6) + fw(self.w[b])).ljust(WIDTH)
        out[48] = "BAD                 GOOD"
        out[64] = "".join((WORDS[p - 1] if p else ".....").ljust(6) for p in self.phrase)[:WIDTH]
        if self.asking:
            out[72] = "UP: GOOD     DOWN: BAD".ljust(WIDTH)
        else:
            out[72] = f"SAYS {self.says():<4}{self.score():+4d}  TAUGHT {self.taught:2d}".ljust(WIDTH)
        return out

    def needle(self):
        return 48 + 4 * max(-10, min(10, self.score()))

    def dots(self):
        """The meter: its scale, its three marks and the needle."""
        pic = {(x, METER_ROW) for x in range(8, 89)}
        pic |= {(x, y) for x in (8, 48, 88) for y in (METER_ROW - 1, METER_ROW + 1)}
        x = self.needle()
        pic |= {(x, y) for y in range(NEEDLE_TOP, NEEDLE_BOT + 1)}
        pic |= {(x - 1, NEEDLE_TOP), (x + 1, NEEDLE_TOP)}
        return pic

    def cursor(self):
        """The cursor under the slot being changed: (column, row)."""
        return 24 * self.slot, 70


def checks():
    out = []
    r = Room()
    r.phrase = [9, 1, 0, 0]
    out.append((r.says() == "GOOD" and r.score() == 2, f"NOT GOOD says {r.says()}, {r.score():+d}: it adds, it does not read"))
    r.phrase = [9, 2, 0, 0]
    out.append((r.says() == "BAD", "and NOT BAD says BAD"))
    # Teach it the four phrases, over and over: it never gets all four.
    r = Room()
    want = [((1, 0, 0, 0), 1), ((2, 0, 0, 0), -1), ((9, 1, 0, 0), -1), ((9, 2, 0, 0), 1)]
    best = 0
    for _ in range(50):
        for ph, y in want:
            r.phrase = list(ph)
            r.teach(y)
        right = 0
        for ph, y in want:
            r.phrase = list(ph)
            right += (r.score() > 0) == (y > 0) and r.score() != 0
        best = max(best, right)
    out.append((best < 4, f"taught GOOD, BAD, NOT GOOD and NOT BAD 50 times over: never all four right, at best {best}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    r = Room()
    r.phrase = [9, 1, 0, 0]
    for row, t in sorted(r.lines().items()):
        print(f"{row:2d} |{t}|")
