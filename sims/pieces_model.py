"""Word pieces: the reference model.

    python3 sims/pieces_model.py

Byte-pair merging, the way language models' tokens are made, stepped by
hand on six Atari titles. The text starts as letters. Each step counts
every pair of neighbouring pieces, finds the commonest, and glues it into
one new piece: E+R, then S+P, A+C, D+ER, S+T, SP+AC, and at the seventh
step SPACE is one piece. Nobody chose the pieces; they are just what the
counting finds, and some of them, like IDER, are not anything a person
would call a part of a word.

In whole numbers the 6507 does exactly:

- Every piece has a number. The letters of the titles are 1 to L, in
  alphabetical order; each new piece takes the next number. A space is 0
  and a title's end 255: no pair crosses either.
- The commonest pair is counted at every position, overlapping as in TTT,
  and found by trying each first piece a from 1 up, and each second piece
  b from 1 up, keeping a count only if it is more than the best so far: a
  tie goes to the smaller a, then the smaller b.
- Gluing goes from the left: a pair glued is not looked at again.
- It stops when no pair is found twice.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "kit", "tools"))

LINES = ("SPACE INVADERS", "SPACE CAVERN", "SPACE SHUTTLE", "STAR RAIDERS", "STARMASTER", "SPIDER MAN")
WIDTH = 24
LETTERS = sorted(set("".join(LINES)) - {" "})
SPACE, END = 0, 255
HELP = ["      WORD PIECES       ", "", "LANGUAGE MODELS DO NOT  ", "READ LETTERS OR WORDS,  ",
        "BUT PIECES CALLED TOKENS", "MADE LIKE THIS: GLUE THE", "COMMONEST PAIR, AGAIN.  ",
        "FIRE: GLUE. HELD: GO ON.", "RESET: LETTERS AGAIN.   ", "FIRE TO START           "]
assert all(len(t) <= WIDTH for t in HELP) and all(len(l) <= WIDTH for l in LINES)


def start_stream():
    s = []
    for line in LINES:
        for ch in line:
            s.append(SPACE if ch == " " else LETTERS.index(ch) + 1)
        s.append(END)
    return s


class Room:
    def __init__(self):
        self.reset()

    def reset(self):
        self.stream = start_stream()
        self.names = {i + 1: c for i, c in enumerate(LETTERS)}
        self.v = len(LETTERS) + 1                   # the next piece's number
        self.step = 0
        self.last = None                            # (a, b, count) of the last glue
        self.done = False

    def best(self):
        counts = {}
        s = self.stream
        for i in range(len(s) - 1):
            a, b = s[i], s[i + 1]
            if a in (SPACE, END) or b in (SPACE, END):
                continue
            counts[(a, b)] = counts.get((a, b), 0) + 1
        top = None
        for a in range(1, self.v):
            for b in range(1, self.v):
                c = counts.get((a, b), 0)
                if top is None or c > top[2]:
                    top = (a, b, c)
        return top

    def glue(self):
        """Fire: one step, unless it is done."""
        if self.done:
            return
        a, b, c = self.best()
        if c < 2:
            self.done = True
            return
        new = self.v
        self.v += 1
        out, i, s = [], 0, self.stream
        while i < len(s):
            if i + 1 < len(s) and s[i] == a and s[i + 1] == b:
                out.append(new)
                i += 2
            else:
                out.append(s[i])
                i += 1
        self.stream = out
        self.names[new] = self.names[a] + self.names[b]
        self.step += 1
        self.last = (a, b, c)

    # --- the screen
    def pieces(self):
        return sum(1 for t in self.stream if t not in (SPACE, END))

    def kinds(self):
        return len({t for t in self.stream if t not in (SPACE, END)})

    def underlines(self):
        """Each piece underlined, 3 rows under its letters: (column, row)."""
        dots = set()
        line, col = 0, 0
        for t in self.stream:
            if t == END:
                line, col = line + 1, 0
                continue
            n = 1 if t == SPACE else len(self.names[t])
            if t != SPACE:
                dots |= {(x, 8 * line + 6) for x in range(4 * col, 4 * (col + n) - 1)}
            col += n
        return dots

    def lines(self):
        out = {8 * i: l.ljust(WIDTH) for i, l in enumerate(LINES)}
        if self.done:
            out[48] = "NO PAIR TWICE: DONE".ljust(WIDTH)
            out[56] = "".ljust(WIDTH)
        elif self.last is None:
            out[48] = "LETTERS ONLY".ljust(WIDTH)
            out[56] = "".ljust(WIDTH)
        else:
            a, b, c = self.last
            out[48] = f"{self.names[a]}+{self.names[b]} = {self.names[a] + self.names[b]}".ljust(WIDTH)
            out[56] = f"FOUND {c:2d} TIMES".ljust(WIDTH)
        out[64] = f"PIECES {self.pieces():3d}   KINDS {self.kinds():2d}".ljust(WIDTH)
        out[72] = (f"STEP {self.step:2d}  " + ("RESET: AGAIN" if self.done else "FIRE: GLUE")).ljust(WIDTH)
        return out


def checks():
    out = []
    r = Room()
    seen = []
    while not r.done:
        r.glue()
        if not r.done:
            seen.append(r.names[r.v - 1])
    out.append((seen[:7] == ["ER", "SP", "AC", "DER", "ST", "SPAC", "SPACE"],
                f"the pieces, in order: {' '.join(seen)}"))
    out.append(("IDER" in seen, "IDER, shared by RAIDERS and SPIDER, is a piece"))
    out.append((r.v - 1 < 32 and len(start_stream()) < 256, f"every number fits: {r.v - 1} pieces in all, {len(start_stream())} in the stream"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    r = Room()
    for _ in range(7):
        r.glue()
    for row, t in sorted(r.lines().items()):
        print(f"{row:2d} |{t}|")
