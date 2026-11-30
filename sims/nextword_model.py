"""Next word: the reference model.

    python3 sims/nextword_model.py

From AI Toys' Next Token (its SPEC.md and index.html), with its data: five
prompts, each with a table of next words and their weights, and a second
table after some words. A language model's output is a table of odds, and
it rolls dice over it: the capital of Australia is Canberra, then, from the
same table, Sydney, which sat at 24% all along.

In whole numbers the 6507 does exactly:

- Weights are the toy's, in thousandths: 620 for 62%.
- HEAT reshapes them, softmax(ln w / T) being w^(1/T) scaled: at 1 the
  weights as they are; at 0.5 each squared; at 2 the square root of
  65536 w, rounded down; at 0 only the first of the largest counts.
- The odds shown are 100 v / S, rounded, S the sum.
- The dice are the toy's mulberry32, one stream a prompt, seeds 26, 40, 41,
  42, 43. A draw's top 16 bits are u; the word picked is the first whose
  running total of v is above (u S) >> 16. That is the toy's u < total / S,
  to 16 bits of u.
"""
from math import isqrt

HEATS = ("0", "0.5", "1", "2")
HEAT_TEXT = ("0  ", "0.5", "1  ", "2  ")

# (label on the chart, text added to the sentence, weight, the table after it or None)
PROMPTS = [
    ("THE CAPITAL OF AUSTRALIA IS", 26, [[
        ("CANBERRA.", "CANBERRA.", 620, None), ("SYDNEY.", "SYDNEY.", 240, None),
        ("MELBOURNE.", "MELBOURNE.", 90, None), ("PERTH.", "PERTH.", 20, None),
        ("BRISBANE.", "BRISBANE.", 12, None), ("ADELAIDE.", "ADELAIDE.", 8, None),
        ("THE", "THE", 5, None), ("A", "A", 5, None)]]),
    ("2 + 2 =", 40, [[
        ("4", "4", 970, None), ("5", "5", 8, None), ("3", "3", 6, None), ("22", "22", 6, None),
        ("FOUR", "FOUR", 4, None), ("2", "2", 3, None), ("...", "...", 3, None)]]),
    ("LAST QUARTER OUR REVENUE GREW BY", 41, [[
        ("8%", "8%", 180, 1), ("12%", "12%", 170, 1), ("15%", "15%", 150, 1), ("10%", "10%", 140, 1),
        ("6%", "6%", 120, 1), ("20%", "20%", 100, 1), ("3%", "3%", 80, 1), ("40%", "40%", 60, 1)], [
        ("CLOUD", ", DRIVEN BY CLOUD DEMAND.", 340, None),
        ("ENTERPRISE", ", LED BY NEW ENTERPRISE ACCOUNTS.", 270, None),
        ("SEASONAL", ", THANKS TO SEASONAL UPLIFT.", 210, None),
        ("FIGURES.", ", ACCORDING TO PRELIMINARY FIGURES.", 180, None)]]),
    ("THE BEST PROGRAMMING LANGUAGE IS", 42, [[
        ("PYTHON", "PYTHON", 220, 1), ("JAVASCRIPT", "JAVASCRIPT", 160, 1), ("RUST", "RUST", 130, 1),
        ("GO", "GO", 110, 1), ("TYPESCRIPT", "TYPESCRIPT", 100, 1), ("C", "C", 80, 1),
        ("JAVA", "JAVA", 80, 1), ("EXCEL", "EXCEL", 60, 1), ("COBOL", "COBOL", 30, 1),
        ("WHICHEVER", "WHICHEVER SHIPS", 30, 1)], [
        ("READABLE", "BECAUSE IT IS READABLE.", 300, None),
        ("ECOSYSTEM", "FOR ITS ECOSYSTEM.", 250, None),
        ("SPEED", "IF YOU VALUE SPEED.", 250, None),
        ("ALWAYS WAS", "AND ALWAYS WAS.", 200, None)]]),
    ("THE OPPOSITE OF UP IS", 43, [[
        ("DOWN.", "DOWN.", 910, None), ("OVER.", "OVER.", 20, None), ("GRAVITY.", "GRAVITY.", 20, None),
        ("SIDEWAYS.", "SIDEWAYS.", 20, None), ("UP.", "UP.", 10, None), ("A LIE.", "A LIE.", 10, None),
        ("NORTH.", "NORTH.", 10, None)]]),
]
LABELS = ("CAPITAL", "2 + 2", "REVENUE", "LANGUAGE", "OPPOSITE")
WIDTH = 24
LINES = 4           # the sentence's lines
ROWS = 4            # the chart's: the first three and the others, or four


def mulberry32(a):
    a &= 0xFFFFFFFF

    def nxt():
        nonlocal a
        a = (a + 0x6D2B79F5) & 0xFFFFFFFF
        t = ((a ^ (a >> 15)) * (1 | a)) & 0xFFFFFFFF
        t = ((t + (((t ^ (t >> 7)) * (61 | t)) & 0xFFFFFFFF)) & 0xFFFFFFFF) ^ t
        return (t ^ (t >> 14)) & 0xFFFFFFFF
    return nxt


def shaped(table, heat):
    w = [r[2] for r in table]
    if heat == 0:
        top = w.index(max(w))
        return [1 if i == top else 0 for i in range(len(w))]
    if heat == 1:
        return [x * x for x in w]
    if heat == 2:
        return w[:]
    return [isqrt(x * 65536) for x in w]


def percent(v, s):
    return (200 * v + s) // (2 * s)


def bar(v, s):
    """The bar's dots, 32 for 100%: at least one if v is not 0."""
    if v == 0:
        return 0
    return max(1, (percent(v, s) * 8 + 12) // 25)


def chart(table, heat):
    """The rows shown: (label, percent, dots, v > 0)."""
    v = shaped(table, heat)
    s = sum(v)
    if len(table) <= ROWS:
        rows = [(r[0], v[i]) for i, r in enumerate(table)]
    else:
        rest = sum(v[ROWS - 1:])
        n = len(table) - (ROWS - 1)
        rows = [(r[0], v[i]) for i, r in enumerate(table[:ROWS - 1])] + [(f"{n} OTHERS", rest)]
    return [(lab, percent(x, s), bar(x, s), x > 0) for lab, x in rows]


def pick(table, heat, u):
    v = shaped(table, heat)
    target = (u * sum(v)) >> 16
    run = 0
    for i, x in enumerate(v):
        run += x
        if run > target:
            return i
    raise AssertionError


def join(prompt, words):
    s = prompt
    for w in words:
        s += w if w[0] in ",.;:!?%" else " " + w
    return s


def wrap(text):
    lines, cur = [], ""
    for word in text.split(" "):
        if not cur:
            cur = word
        elif len(cur) + 1 + len(word) <= WIDTH:
            cur += " " + word
        else:
            lines.append(cur)
            cur = word
    lines.append(cur)
    return lines


class Room:
    def __init__(self):
        self.reset()

    def reset(self):
        self.streams = [mulberry32(p[1]) for p in PROMPTS]
        self.heat = 2
        self.choose(0)

    def choose(self, p):
        self.p, self.table, self.words, self.done, self.last = p, 0, [], False, None

    def tab(self):
        return PROMPTS[self.p][2][self.table]

    def sample(self):
        if self.done:                       # FIRE after the end: the same prompt again
            self.words, self.table, self.done, self.last = [], 0, False, None
            return None
        t = self.tab()
        u = self.streams[self.p]() >> 16
        i = pick(t, self.heat, u)
        v = shaped(t, self.heat)
        self.last = (i + 1, percent(v[i], sum(v)), v[i] > 0, min(i, ROWS - 1) if len(t) > ROWS else i)
        self.words.append(t[i][1])
        if t[i][3] is None:
            self.done = True
        else:
            self.table = t[i][3]
        return t[i][1]

    def sentence(self):
        return wrap(join(PROMPTS[self.p][0], self.words))

    def status(self):
        if self.last is None:
            return "FIRE: THE NEXT WORD".ljust(WIDTH)
        rank, pc, some, _ = self.last
        pcs = f"{pc:3d}%" if pc or not some else " <1%"
        return f"PICKED NO.{rank:2d} AT {pcs}".ljust(WIDTH)

    def marker(self):
        """The chart row marked as picked: only while the chart is the table it was picked from."""
        return self.last[3] if self.done and self.last else None

    def knob(self):
        return ("HEAT " + HEAT_TEXT[self.heat]).ljust(12) + ("FIRE: AGAIN " if self.done else "FIRE: SAMPLE")


def every_sentence():
    out = []
    for prompt, _, tables in PROMPTS:
        for r in tables[0]:
            if r[3] is None:
                out.append(join(prompt, [r[1]]))
            else:
                out += [join(prompt, [r[1], q[1]]) for q in tables[r[3]]]
    return out


def checks():
    out = []
    r = Room()
    first = [r.sample() for _ in range(1)]
    r.sample()                              # FIRE at the end: again
    second = r.sample()
    out.append((first == ["CANBERRA."] and second == "SYDNEY.",
                f"capital, HEAT 1: {first[0]} then, the same prompt again, {second} (the toy: Canberra, then Sydney)"))
    c = chart(PROMPTS[0][2][0], 2)
    out.append(([x[1] for x in c] == [62, 24, 9, 5], f"capital at HEAT 1: {[x[1] for x in c]}% (the toy: 62, 24, 9 and the rest)"))
    c = chart(PROMPTS[1][2][0], 2)
    out.append((c[0][1] == 97, f"2 + 2 at HEAT 1: 4 at {c[0][1]}% (the toy: 97%)"))
    c = chart(PROMPTS[0][2][0], 3)
    out.append(([x[1] for x in c] == [38, 24, 15, 23], f"capital at HEAT 2: {[x[1] for x in c]}%, flatter"))
    c = chart(PROMPTS[0][2][0], 1)
    out.append(([x[1] for x in c] == [85, 13, 2, 0], f"capital at HEAT 0.5: {[x[1] for x in c]}%, sharper"))
    most = max(len(wrap(s)) for s in every_sentence())
    out.append((most <= LINES, f"every sentence there can be fits in {most} lines of 24"))
    r = Room()
    r.choose(4)
    w = r.sample()
    out.append((w == "NORTH.", f"the opposite of up, HEAT 1, the first roll: {w}, at 1% (the toy's seed 43 does the same)"))
    tops = all(max(r[2] for r in t) == t[0][2] for p in PROMPTS for t in p[2])
    out.append((tops, "every table starts with its largest weight, so at HEAT 0 the first is the one"))
    longest = max(len(r[0]) for p in PROMPTS for t in p[2] for r in t)
    out.append((longest <= 10, f"every label fits in 10 characters: the longest {longest}"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
    r = Room()
    for p in range(5):
        r.choose(p)
        seq = []
        for _ in range(12):
            w = r.sample()
            if w:
                seq.append(w)
        print(LABELS[p], seq)
