"""Nearly English: the reference model.

    python3 sims/nearly_model.py

Claude Shannon's experiment of 1948. Count, in some text, which letter
follows which, and then write by rolling dice against the counts. Looking
back no letters gives alphabet soup; one, something that can be said aloud;
two and three, words that are nearly real. Nothing here knows any spelling.

The text counted is data/titles.txt: 671 titles of Atari 2600 games. The
counting is done here, on a desktop, and the tables go into the cartridge;
the console rolls the dice. The cartridge (src/rooms/nearly.inc) must write
the same letters as this, from the same dice.
"""
import collections, os

HERE = os.path.dirname(os.path.abspath(__file__))
ALPHA = " 0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ"
NSYM = len(ALPHA) + 1       # a symbol is 0 for a title's start or end, then 1 to 37 in ALPHA's order
ORDERS = 4                  # look back 0, 1, 2 or 3 letters
WIDTH, LINES = 24, 10       # a title is 24 characters at most, and the page holds ten
SEED = 0x2600
A = ALPHA.index("A") + 1    # the symbol for A: FIRST's letters count on from it


def titles():
    return [l.strip() for l in open(os.path.join(HERE, "..", "data", "titles.txt"))
            if l.strip() and not l.startswith("#")]


def share(counts):
    """Counts as shares of 256, in symbol order, each at least 1, adding up to
    256 exactly: the largest takes up the slack. One byte of dice then picks."""
    total = sum(counts.values())
    items = sorted(counts.items())
    w = [max(1, round(256 * c / total)) for _, c in items]
    big = max(range(len(w)), key=lambda k: w[k])
    w[big] += 256 - sum(w)
    assert w[big] > 0 and sum(w) == 256
    return [(s, x) for (s, _), x in zip(items, w)]


def count():
    """-> tables[k]: {context of k symbols: [(symbol, share)]}."""
    raw = [collections.defaultdict(collections.Counter) for _ in range(ORDERS)]
    for t in titles():
        ctx = (0, 0, 0)
        for x in [ALPHA.index(c) + 1 for c in t] + [0]:
            for k in range(ORDERS):
                raw[k][ctx[3 - k:]][x] += 1
            ctx = ctx[1:] + (x,)
    return [{c: share(v) for c, v in t.items()} for t in raw]


TABLES = count()


class Writer:
    def __init__(self, order=2, first=0, rng=SEED):
        """order: letters looked back. first: 0, or 1 to 26 to start every title with that letter."""
        self.order, self.first, self.rng = order, first, rng
        self.lines = [""] * LINES
        self.line = 0
        self.ctx = (0, 0, 0)
        self.picks = 0
        self.last = None            # (context shown, symbol chosen) of the last pick
        self.made = []              # the titles finished

    def roll(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF

    def new_title(self):
        """A knob was turned: whatever is half written stays, and the next letter starts a title."""
        if self.lines[self.line] if self.line < LINES else False:
            self.made.append(self.lines[self.line])
            self.line += 1
        self.ctx = (0, 0, 0)

    def wipe(self):
        self.lines = [""] * LINES
        self.line = 0

    def step(self):
        """One letter: chosen, and written or the title ended. Not when the page is full."""
        assert self.line < LINES
        self.picks += 1
        cur = self.lines[self.line]
        if not cur and self.first:                      # the first letter is given
            x = A + self.first - 1
            self.last = ((0, 0, 0), x)
        else:
            r = self.roll()
            for x, w in TABLES[self.order][self.ctx[3 - self.order:]]:
                if r < w:
                    break
                r -= w
            self.last = (self.ctx, x)
        if x == 0 or len(cur) == WIDTH:                 # the title ends
            self.ctx = (0, 0, 0)
            if cur:
                self.made.append(cur)
                self.line += 1
            return
        self.lines[self.line] = cur + ALPHA[x - 1]
        self.ctx = self.ctx[1:] + (x,)

    def write(self, n):
        """n whole titles, wiping the page when it fills."""
        while len(self.made) < n:
            if self.line == LINES:
                self.wipe()
            self.step()
        return self.made[:n]


# ---- the tables as the cartridge holds them: one run of bytes over several slices
SLICE = 2048


def blob():
    """-> (bytes, {name: offset}). Lists are (symbol, share) pairs. An index
    is 38 two-byte offsets, 0 for none. Order 3's last step is a short list
    of (third symbol, offset low, offset high), ended by $FF. Nothing
    straddles a slice, so a 16-bit offset finds anything: its top five bits
    the slice, the rest the place in it."""
    out = bytearray()
    marks = {}

    def place(data):
        if len(out) % SLICE + len(data) > SLICE:
            out.extend(b"\xff" * (SLICE - len(out) % SLICE))
        at = len(out)
        out.extend(data)
        return at

    def lst(pairs):
        return place(bytes(v & 255 for p in pairs for v in p))

    def index(offsets):
        return place(bytes(b for o in offsets for b in (o & 255, o >> 8)))

    place(b"\xff\xff")                                  # so that no real offset is 0
    t = TABLES
    marks["NE_L0"] = lst(t[0][()])
    marks["NE_I1"] = index([lst(t[1][(b,)]) if (b,) in t[1] else 0 for b in range(NSYM)])
    rows = []
    for a in range(NSYM):
        offs = [lst(t[2][(a, b)]) if (a, b) in t[2] else 0 for b in range(NSYM)]
        rows.append(index(offs) if any(offs) else 0)
    marks["NE_I2"] = index(rows)
    rows = []
    for a in range(NSYM):
        offs = []
        for b in range(NSYM):
            cs = [c for c in range(NSYM) if (a, b, c) in t[3]]
            if not cs:
                offs.append(0)
                continue
            ent = bytearray()
            for c in cs:
                o = lst(t[3][(a, b, c)])
                ent += bytes((c, o & 255, o >> 8))
            offs.append(place(bytes(ent) + b"\xff"))
        rows.append(index(offs) if any(offs) else 0)
    marks["NE_I3"] = index(rows)
    assert len(out) < 65536
    return bytes(out), marks


def checks():
    out = []
    real = set(titles())
    shown = []
    for k in range(ORDERS):
        made = Writer(k).write(300)
        copies = sum(m in real for m in made)
        shown.append((k, made[:3], copies))
    out.append((shown[0][2] == 0 and shown[1][2] == 0 and shown[3][2] > shown[2][2],
                "of 300 titles written, real ones copied: " + ", ".join(f"looking back {k}: {c}" for k, _, c in shown)))
    for k, made, _ in shown:
        out.append((True, f"looking back {k}: " + " / ".join(made)))
    fm = Writer(3, first=ALPHA.index("S") - ALPHA.index("A") + 1).write(40)
    out.append((all(m[0] == "S" for m in fm), "with FIRST at S every title starts with S: " + " / ".join(fm[:3])))
    data, marks = blob()
    out.append((len(data) <= 16 * SLICE, f"the tables are {len(data):,} bytes: {-(-len(data) // SLICE)} slices"))
    sizes = [sum(len(v) for v in t.values()) for t in TABLES]
    out.append((True, "contexts and letters that follow them, by letters looked back: "
                + ", ".join(f"{len(t)} and {n}" for t, n in zip(TABLES, sizes))))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
