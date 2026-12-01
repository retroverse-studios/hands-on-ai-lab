"""Twenty questions: the reference model.

    python3 sims/animals_model.py

The old game Animal, played since the 1970s on computers that learn: think
of an animal, and it asks yes-or-no questions down a tree, then guesses.
It starts knowing one animal and no questions. When it guesses wrong, you
tell it your animal and choose a question that tells the two apart, and it
grows the tree there. Nobody programs its knowledge: it is told, a mistake
at a time, and it never forgets.

What the 6507 does, exactly:

- The tree is nodes of three bytes in the rooms' RAM, node i at 3 i: a
  question (0-12) or an animal (128 + 0-15), then the nodes for yes and
  for no. Node 0 is the top; it starts as the cat.
- At a question, up is yes and down is no. At an animal it guesses.
- Wrong: you choose your animal, then a question, from their lists with
  up and down and fire; then up or down: its answer for your animal. The
  guessed node becomes the question; its yes and no are two new nodes,
  your animal and the one it guessed.
- Your animal the same as its guess counts as a win. With 81 nodes it
  has no room to learn more.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import help_ok, WIDTH   # noqa: E402

ANIMALS = ["A CAT", "A DOG", "A COW", "A HORSE", "A MOUSE", "A LION", "A SHARK", "A WHALE",
           "A FROG", "A SNAKE", "AN EAGLE", "A PENGUIN", "A BAT", "A BEE", "A SPIDER", "AN OWL"]
QUESTIONS = ["DOES IT FLY?", "CAN IT SWIM?", "DOES IT HAVE FUR?", "IS IT BIGGER THAN YOU?",
             "DOES IT EAT MEAT?", "DOES IT LAY EGGS?", "HAS IT MORE THAN 4 LEGS?", "IS IT A PET?",
             "DOES IT LIVE ON A FARM?", "DOES IT LIVE IN THE SEA?", "CAN IT STING OR BITE?",
             "IS IT AWAKE AT NIGHT?", "CAN YOU RIDE ON IT?"]
ANIMAL = 128
MOST = 81                               # nodes: 243 bytes of RAM
ASK, WIN, PICK_A, PICK_Q, TELL, LEARNT = range(6)
KNOBS = {ASK: "UP: YES  DOWN: NO", WIN: "FIRE: ANOTHER ANIMAL", PICK_A: "UP, DOWN, FIRE: CHOOSE",
         PICK_Q: "UP, DOWN, FIRE: CHOOSE", TELL: "UP: YES  DOWN: NO", LEARNT: "FIRE: ANOTHER ANIMAL"}
TOP = "THINK OF AN ANIMAL."
HELP = ["    TWENTY QUESTIONS    ", "", "THINK OF AN ANIMAL. IT  ", "ASKS AND GUESSES. WRONG,",
        "AND YOU TEACH IT: YOUR  ", "ANIMAL, AND A QUESTION  ", "THAT TELLS THEM APART.  ",
        "UP: YES. DOWN: NO.      ", "RESET: FORGET ALL.      ", "FIRE TO START           "]
assert help_ok(HELP)
assert all(len(q) <= WIDTH for q in QUESTIONS) and all(len(a) <= 10 for a in ANIMALS)


class Room:
    def __init__(self):
        self.pick_a = 0
        self.pick_q = 0
        self.reset()

    def reset(self):
        self.nodes = [[ANIMAL + 0, 0, 0]]
        self.new_game()

    def new_game(self):
        self.at = 0
        self.state = ASK

    def known(self):
        return sum(n[0] >= ANIMAL for n in self.nodes)

    def up_down(self, yes):
        """Up (yes) or down (no)."""
        if self.state == ASK:
            kind, y, n = self.nodes[self.at]
            if kind < ANIMAL:
                self.at = y if yes else n
            elif yes:
                self.state = WIN
            else:
                self.state = PICK_A
        elif self.state == PICK_A:
            self.pick_a = (self.pick_a + (-1 if yes else 1)) % len(ANIMALS)
        elif self.state == PICK_Q:
            self.pick_q = (self.pick_q + (-1 if yes else 1)) % len(QUESTIONS)
        elif self.state == TELL:
            if len(self.nodes) + 2 > MOST:      # no room: it learns nothing
                self.state = LEARNT
                return
            old = self.nodes[self.at][0]
            mine = len(self.nodes)
            theirs = mine + 1
            self.nodes.append([ANIMAL + self.pick_a, 0, 0])
            self.nodes.append([old, 0, 0])
            self.nodes[self.at] = [self.pick_q, mine if yes else theirs, theirs if yes else mine]
            self.state = LEARNT

    def fire(self):
        if self.state in (WIN, LEARNT):
            self.new_game()
        elif self.state == PICK_A:
            if ANIMAL + self.pick_a == self.nodes[self.at][0]:
                self.state = WIN
            else:
                self.state = PICK_Q
        elif self.state == PICK_Q:
            self.state = TELL

    def lines(self):
        kind = self.nodes[self.at][0]
        guess = ANIMALS[kind - ANIMAL] if kind >= ANIMAL else ""
        mine = ANIMALS[self.pick_a]
        two, three, five = "", "", ""
        if self.state == ASK:
            two = QUESTIONS[kind] if kind < ANIMAL else f"IS IT {guess}?"
        elif self.state == WIN:
            two = "I GOT IT!"
        elif self.state == PICK_A:
            two, three, five = "I GIVE UP.", "WHAT WAS IT?", f"   < {mine} >"
        elif self.state == PICK_Q:
            two, three, five = f"WHAT TELLS {mine}", f"FROM {guess}?", QUESTIONS[self.pick_q]
        elif self.state == TELL:
            two, three, five = f"AND FOR {mine},", "THE ANSWER IS?", QUESTIONS[self.pick_q]
        elif self.state == LEARNT:
            two = "NOW I KNOW IT."
        out = {8 * i: "" for i in range(10)}
        out.update({0: TOP, 16: two, 24: three, 40: five, 64: f"I KNOW {self.known():2d} ANIMALS",
                    72: KNOBS[self.state]})
        return {k: v.ljust(WIDTH) for k, v in out.items()}


FACTS = {  # a player's answers, for the tests: animal -> the questions true of it
    "A CAT": {2, 4, 7, 10, 11}, "A DOG": {2, 4, 7, 10}, "A COW": {2, 3, 8}, "A HORSE": {2, 3, 8, 12},
    "A MOUSE": {2, 11}, "A LION": {2, 3, 4, 10}, "A SHARK": {1, 3, 4, 9, 10}, "A WHALE": {1, 3, 4, 9},
    "A FROG": {1, 5}, "A SNAKE": {4, 5, 10}, "AN EAGLE": {0, 4, 5}, "A PENGUIN": {1, 4, 5, 9},
    "A BAT": {0, 2, 11}, "A BEE": {0, 6, 10}, "A SPIDER": {4, 5, 6, 10}, "AN OWL": {0, 4, 5, 11}}


def player_question(old, new):
    """The first question that tells new from old, by FACTS."""
    for q in range(len(QUESTIONS)):
        if (q in FACTS[old]) != (q in FACTS[new]):
            return q
    return None


def checks():
    out = []
    pairs = [(a, b) for a in ANIMALS for b in ANIMALS if a < b and player_question(a, b) is None]
    out.append((not pairs, f"the test player can tell every two animals apart: {pairs[:3]}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    r = Room()
    for k, v in r.lines().items():
        print(k, v)
