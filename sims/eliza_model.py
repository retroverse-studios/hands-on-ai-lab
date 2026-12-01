"""ELIZA: the reference model.

    python3 sims/eliza_model.py

Joseph Weizenbaum's ELIZA (1966), as its DOCTOR script: a therapist that
answers by turning your own words round. You build a sentence from two
lists with the stick; it finds the start of the sentence, picks the next
of that start's answers, and puts your words, with MY made YOUR, into it.
It understands nothing: tell it you are a banana and it asks how long you
have been one.

What the 6507 does, exactly:

- A sentence is a start (6 to choose from) and an ending (8). The stick:
  left and right choose which, up and down change it, round the list.
- Fire says it. The log gets three lines: "> " and the sentence, then
  the answer's two lines. Each start's answers are taken in turn, round.
  An answer's second line is its words before, the ending made yours,
  and its words after; or only fixed words.
- The log shows the last eight lines, newest at the bottom.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import help_ok, WIDTH   # noqa: E402

STARTS = ["I AM", "I FEEL", "I WANT", "YOU ARE", "MY MOTHER IS", "I REMEMBER"]
ENDINGS = ["SAD", "HAPPY", "TIRED", "ANGRY", "LONELY", "A BANANA", "A ROBOT", "MY DOG"]
YOURS = {"MY DOG": "YOUR DOG"}
# Each start's answers: (first line, before, uses the ending, after).
ANSWERS = [
    [("HOW LONG HAVE YOU BEEN", "", True, "?"), ("DO YOU ENJOY BEING", "", True, "?"),
     ("WHY DO YOU SAY YOU ARE", "", True, "?")],
    [("TELL ME MORE ABOUT", "FEELING ", True, "."), ("DO YOU OFTEN FEEL", "", True, "?")],
    [("WHY DO YOU WANT", "", True, "?"), ("WHAT WOULD IT MEAN IF", "YOU GOT ", True, "?")],
    [("WHAT MAKES YOU THINK I", "AM ", True, "?"), ("DOES IT PLEASE YOU TO", "THINK I AM ", True, "?")],
    [("TELL ME MORE ABOUT", "YOUR FAMILY.", False, ""), ("WHO ELSE IN YOUR FAMILY", "IS ", True, "?")],
    [("DO YOU OFTEN THINK OF", "", True, "?"), ("WHY DO YOU REMEMBER", "", True, " JUST NOW?")],
]
LOG = 8
KNOB = "STICK: WORDS  FIRE: SAY"
HELP = ["         ELIZA          ", "", "A THERAPIST FROM 1966.  ", "SAY SOMETHING. IT TURNS ",
        "YOUR WORDS ROUND, AND IT", "UNDERSTANDS NOTHING.    ", "", "STICK: CHOOSE WORDS.    ",
        "FIRE: SAY IT. RESET: NEW", "FIRE TO START           "]
assert help_ok(HELP) and len(KNOB) <= WIDTH
assert all(len(s) <= 12 for s in STARTS) and all(len(e) <= 8 for e in ENDINGS)


def answer_lines(start, ending, k):
    first, before, uses, after = ANSWERS[start][k]
    second = before + (YOURS.get(ENDINGS[ending], ENDINGS[ending]) if uses else "") + after
    assert len(first) <= WIDTH and len(second) <= WIDTH, (first, second)
    return [first, second]


class Room:
    def __init__(self):
        self.slot = 0
        self.pick = [0, 0]
        self.reset()

    def reset(self):
        self.log = [""] * LOG
        self.turn = [0] * len(STARTS)

    def sentence(self):
        return f"> {STARTS[self.pick[0]]} {ENDINGS[self.pick[1]]}"

    def move(self, d):
        if d in "LR":
            self.slot = 0 if d == "L" else 1
        else:
            n = len(STARTS) if self.slot == 0 else len(ENDINGS)
            self.pick[self.slot] = (self.pick[self.slot] + (1 if d == "D" else -1)) % n

    def say(self):
        s = self.pick[0]
        new = [self.sentence()] + answer_lines(s, self.pick[1], self.turn[s])
        self.turn[s] = (self.turn[s] + 1) % len(ANSWERS[s])
        self.log = (self.log + new)[-LOG:]

    def cursor(self):
        col = 2 if self.slot == 0 else 3 + len(STARTS[self.pick[0]])
        return 4 * col, 70

    def lines(self):
        out = {8 * i: t.ljust(WIDTH) for i, t in enumerate(self.log)}
        out[64] = self.sentence().ljust(WIDTH)
        out[72] = KNOB.ljust(WIDTH)
        return out


def checks():
    out = []
    worst = max(len(l) for s in range(len(STARTS)) for e in range(len(ENDINGS))
                for k in range(len(ANSWERS[s])) for l in answer_lines(s, e, k))
    longest = max(len(f"> {a} {b}") for a in STARTS for b in ENDINGS)
    out.append((worst <= WIDTH and longest <= WIDTH, f"every answer's lines fit: {worst} characters at most; sentences {longest}"))
    r = Room()
    r.pick = [0, 5]
    r.say()
    out.append((r.log[-1] == "A BANANA?", "I AM A BANANA: " + " / ".join(r.log[-2:])))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
