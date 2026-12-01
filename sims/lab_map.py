"""The map: the reference model of room 0.

    python3 sims/lab_map.py [preview.png]

The cartridge opens on a map of six islands (decisions 52 and 61). A boat sails
the sea; fire on an island lands there and lists its rooms. A whirlpool
goes to a room not yet seen, the harbour lists every room A to Z, and the
lighthouse switches the picture between scanlines and flicker.

The map's picture, 96 dots by 64, is drawn here and copied to the
cartridge a row at a time. Everything on it is fixed but the boat and the
huts: a hut for each room, filled once the room has been visited.

What the 6507 does, exactly:

- The boat is at (X, Y): its hull is the dots (X-1..X+2, Y) and (X..X+1,
  Y+1), each lit only if it was not lit already, and its sail is the
  cursor at column X, row Y-1. X is 1 to 93, Y 1 to 62.
- Where it is: the first of the boxes in BOXES that holds (X, Y), or the
  open sea.
- A list shows seven rooms a page. Line 0 is its title, lines 1 to 7 its
  rooms, then the status and knob lines. A room's line is two spaces, a
  star if it has been visited, a space and its name.
- Kept from room to room, in the cartridge's RAM bank 2: the boat, the
  rooms visited, and which screen to open next. SELECT, in a room or on a
  list, comes back to the sea.
"""
import math, os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(os.path.dirname(HERE), "kit", "tools"))
import make_font                                    # noqa: E402

W, H = 96, 64
WIDTH = 24
PER_PAGE = 7

# The rooms, by number, and their names as the lists show them.
NAMES = {1: "ICED OR HOT", 2: "CHAOS GAME", 3: "K-MEANS STEPPER", 4: "FLOCK", 5: "DECISION TREE",
         6: "DIVIDING LINE", 7: "LIFE", 8: "DATASAURUS", 9: "BEST FIT", 10: "MEAN VS MEDIAN",
         11: "NEARLY ENGLISH", 12: "MANDELBROT", 13: "TINY GPT", 14: "EVERY TOWN", 15: "MATCHBOXES",
         16: "MOUSE IN A MAZE", 17: "MEMORY THAT REPAIRS", 18: "LANGTON'S ANT", 19: "ONE-LINE WORLDS",
         20: "THRESHOLD DIAL", 21: "TWELVE STEPS", 22: "NEXT WORD", 23: "BALL ON A SLOPE", 24: "RIGGED EXAM", 25: "BIASED COIN", 26: "GOOD OR BAD", 27: "WORD PIECES", 28: "BREEDING"}
NAMES[29] = "DARTS FOR PI"
NAMES[30] = "PEG BOARD"
NAMES[31] = "RANDOM WALKERS"
NAMES[32] = "WIRES AND BRAINS"
NAMES[33] = "THE DRINK MIXER"
NAMES[34] = "ELIZA"
NAMES[35] = "TWENTY QUESTIONS"
NAMES[36] = "REAL OR FAKE"
NROOMS = len(NAMES)
AZ = sorted(NAMES, key=lambda r: NAMES[r])          # the harbour's list

# The islands: their names, their label on the map, where they are, and
# their rooms. (cx, cy) the middle, (rx, ry) the half widths.
ISLANDS = [
    ("SIMPLE RULES SURPRISE", "RULES", (15, 10), (13, 6), [7, 18, 19, 4, 32]),
    ("HOW A MACHINE LEARNS", "LEARNS", (48, 10), (13, 6), [6, 1, 23, 5, 17, 25, 33]),
    ("WORDS", "WORDS", (81, 10), (12, 6), [11, 22, 13, 21, 26, 27, 34]),
    ("LEARNING BY TRYING", "TRYING", (15, 32), (13, 6), [15, 16, 14, 12, 28, 35, 36]),
    ("NUMBERS THAT FOOL YOU", "NUMBERS", (48, 32), (13, 6), [8, 10, 9, 3, 20, 24]),
    ("CHANCE MAKES SHAPES", "CHANCE", (81, 32), (12, 6), [2, 29, 30, 31]),
]
NISLE = len(ISLANDS)
WOBBLE = (0.4, 2.1, 4.6, 1.2, 3.3, 5.5)
WHIRL = (14, 55)                                    # the whirlpool's middle
LIGHT = (46, 62)                                    # the lighthouse's foot
START = (86, 53)                                    # the boat, in the harbour
HARBOUR_BOX = (64, 49, 95, 63)
LIGHT_BOX = (36, 47, 56, 63)

SEA, HARBOUR, WHIRLPOOL, LIGHTHOUSE = 0, NISLE + 1, NISLE + 2, NISLE + 3
HULL = [(-1, 0), (0, 0), (1, 0), (2, 0), (0, 1), (1, 1)]

STATUS = {SEA: "    HANDS-ON AI LAB", HARBOUR: "HARBOUR: EVERY ROOM", WHIRLPOOL: "WHIRLPOOL",
          LIGHTHOUSE: "LIGHTHOUSE: THE PICTURE"}
KNOB = {HARBOUR: "FIRE: THE LIST, A TO Z", WHIRLPOOL: "FIRE: SOMEWHERE NEW"}
LIGHT_KNOB = ("SCANLINES. FIRE: FLICKER", "FLICKER. FIRE: SCANLINES")
AZ_TITLE = "EVERY ROOM, A TO Z"
LIST_KNOB = "FIRE: GO IN. LEFT: SEA"

for _s in list(STATUS.values()) + list(KNOB.values()) + list(LIGHT_KNOB) + [i[0] for i in ISLANDS]:
    assert len(_s) <= WIDTH, _s
assert all(len(n) <= 20 for n in NAMES.values())


def text(pic, s, x, y):
    for i, ch in enumerate(s):
        for r, line in enumerate(make_font.G[ch]):
            for c, d in enumerate(line):
                if d == "#":
                    pic.add((x + 4 * i + c, y + r))


def clear(pic, x0, y0, x1, y1):
    for x in range(x0, x1 + 1):
        for y in range(y0, y1 + 1):
            pic.discard((x, y))


def inside(x, y, cx, cy, rx, ry, wob):
    dx, dy = (x - cx) / rx, (y - cy) / ry
    a = math.atan2(dy, dx)
    k = 1 + 0.12 * math.sin(3 * a + wob) + 0.08 * math.sin(5 * a + 2 * wob)
    return dx * dx + dy * dy <= k * k


def huts(isle):
    """Each room's hut: (room, x, y), the middle of a 3 by 3 ring."""
    _, _, (cx, cy), _, rooms = isle
    n = len(rooms)
    top = (n + 1) // 2
    out = []
    for i, r in enumerate(rooms):
        if i < top:
            out.append((r, cx - 3 * (top - 1) + 6 * i, cy - 2))
        else:
            k = i - top
            out.append((r, cx - 3 * (n - top - 1) + 6 * k, cy + 3))
    return out


HUT = {r: (x, y) for isle in ISLANDS for (r, x, y) in huts(isle)}
assert sorted(HUT) == sorted(NAMES)


def ring(x, y):
    return {(x + dx, y + dy) for dx in (-1, 0, 1) for dy in (-1, 0, 1)} - {(x, y)}


def build():
    """The fixed picture, and the box round each place for the boat."""
    pic, boxes = set(), []
    for n, isle in enumerate(ISLANDS):
        _, label, (cx, cy), (rx, ry), _ = isle
        land = {(x, y) for x in range(W) for y in range(H) if inside(x, y, cx, cy, rx, ry, WOBBLE[n])}
        for (x, y) in land:
            edge = any((x + dx, y + dy) not in land for dx, dy in ((1, 0), (-1, 0), (0, 1), (0, -1)))
            if edge or (x + y) % 2 == 0:
                pic.add((x, y))
        for (_, x, y) in huts(isle):
            clear(pic, x - 2, y - 2, x + 2, y + 2)
            pic |= ring(x, y)
        bottom = max(y for (_, y) in land)
        lx = cx - 2 * len(label) + 1
        text(pic, label, lx, bottom + 2)
        xs = [x for x, _ in land] + [lx, lx + 4 * len(label) - 2]
        ys = [y for _, y in land] + [bottom + 6]
        boxes.append((min(xs) - 1, min(ys) - 1, max(xs) + 1, max(ys) + 1))
    # The whirlpool: a spiral.
    wx, wy = WHIRL
    spiral = set()
    a = 0.0
    while True:
        r = 1.0 + 0.9 * a / math.pi
        if r > 6.5:
            break
        spiral.add((round(wx + r * math.cos(a) * 1.3), round(wy + r * math.sin(a))))
        a += 1.6 / r
    pic |= spiral
    whirl_box = (min(x for x, _ in spiral) - 2, min(y for _, y in spiral) - 2,
                 max(x for x, _ in spiral) + 2, max(y for _, y in spiral) + 2)
    # The lighthouse, and its beams.
    lx, ly = LIGHT
    for y in range(ly - 9, ly + 1):
        pic.add((lx - 1, y))
        pic.add((lx + 1, y))
    for y in range(ly - 9, ly + 1, 3):
        pic.add((lx, y))
    pic |= {(lx - 1, ly - 11), (lx, ly - 11), (lx + 1, ly - 11), (lx, ly - 12)}
    for d in range(3, 7):
        pic.add((lx - d, ly - 11 - d // 3))
        pic.add((lx + d, ly - 11 - d // 3))
    # The harbour: a quay along the bottom and a pier.
    for x in range(64, 96):
        for y in range(59, 64):
            if y == 59 or (x + y) % 2 == 0:
                pic.add((x, y))
    for y in range(56, 59):
        pic.add((80, y))
        pic.add((90, y))
    for x in range(80, 91):
        pic.add((x, 56))
    boxes += [HARBOUR_BOX, whirl_box, LIGHT_BOX]
    boxes = [(max(0, a), max(0, b), min(W - 1, c), min(H - 1, d)) for (a, b, c, d) in boxes]
    return {(x, y) for (x, y) in pic if 0 <= x < W and 0 <= y < H}, boxes


ART, BOXES = build()


def where(x, y):
    for i, (x0, y0, x1, y1) in enumerate(BOXES):
        if x0 <= x <= x1 and y0 <= y <= y1:
            return i + 1
    return SEA


def line_dots(s, row):
    pic = set()
    text(pic, s.ljust(WIDTH), 0, row)
    return pic


def list_rooms(lst):
    return ISLANDS[lst - 1][4] if lst <= NISLE else AZ


class Map:
    """Room 0 as the player sees it, screen by screen."""

    def __init__(self):
        self.bx, self.by = START
        self.seen = set()
        self.next_screen = 0                        # kept: 0 the sea, 1-6 an island's list, 7 the harbour's
        self.flicker = 0
        self.open()

    def open(self):
        """Room 0 starting: the screen it was asked for, then the sea next time."""
        self.screen, self.next_screen = self.next_screen, 0
        self.sel = 0
        self.boat = set()

    # --- what is on the screen
    def region(self):
        return where(self.bx, self.by)

    def counts(self, lst):
        rooms = list_rooms(lst)
        return sum(r in self.seen for r in rooms), len(rooms)

    def status(self):
        reg = self.region()
        if 1 <= reg <= NISLE:
            return ISLANDS[reg - 1][0]
        return STATUS[reg]

    def knob(self):
        reg = self.region()
        if reg == SEA:
            return f"SEEN {len(self.seen):2d} OF {NROOMS} ROOMS"
        if 1 <= reg <= NISLE:
            k, n = self.counts(reg)
            return f"FIRE: LAND   SEEN {k} OF {n}"
        if reg == LIGHTHOUSE:
            return LIGHT_KNOB[self.flicker]
        return KNOB[reg]

    def lines(self):
        """The text lines: {row: 24 characters}."""
        if self.screen == 0:
            return {64: self.status().ljust(WIDTH), 72: self.knob().ljust(WIDTH)}
        rooms = list_rooms(self.screen)
        page = self.sel // PER_PAGE
        out = {0: (ISLANDS[self.screen - 1][0] if self.screen <= NISLE else AZ_TITLE).ljust(WIDTH)}
        for k in range(PER_PAGE):
            i = page * PER_PAGE + k
            s = ""
            if i < len(rooms):
                r = rooms[i]
                s = "  " + ("*" if r in self.seen else " ") + " " + NAMES[r]
            out[8 + 8 * k] = s.ljust(WIDTH)
        if self.screen <= NISLE:
            k, n = self.counts(self.screen)
            out[64] = f"SEEN {k} OF {n}".ljust(WIDTH)
        else:
            pages = (len(rooms) + PER_PAGE - 1) // PER_PAGE
            out[64] = f"PAGE {page + 1} OF {pages}".ljust(WIDTH)
        out[72] = LIST_KNOB.ljust(WIDTH)
        return out

    def picture(self):
        """Every lit dot, rows 0 to 79."""
        pic = set()
        if self.screen == 0:
            pic = set(ART) | {HUT[r] for r in self.seen}
            hull = {(self.bx + dx, self.by + dy) for dx, dy in HULL}
            pic |= hull
        for row, s in self.lines().items():
            pic |= line_dots(s, row)
        return pic

    def cursor(self):
        """The cursor: (column, row)."""
        if self.screen == 0:
            return self.bx, self.by - 1
        return 1, 8 + 8 * (self.sel % PER_PAGE) + 2

    # --- what the player does. Each returns the room to go to, or None.
    def move(self, dx, dy):
        self.bx = max(1, min(93, self.bx + dx))
        self.by = max(1, min(62, self.by + dy))

    def fire(self, chosen=None):
        """Fire. On the whirlpool `chosen` is the room the cartridge chose:
        it must be one not seen, unless every room has been."""
        if self.screen:
            r = list_rooms(self.screen)[self.sel]
            self.seen.add(r)
            return r
        reg = self.region()
        if 1 <= reg <= HARBOUR:
            self.next_screen = reg
            return 0
        if reg == WHIRLPOOL:
            assert chosen in NAMES and (chosen not in self.seen or len(self.seen) == NROOMS), chosen
            self.seen.add(chosen)
            return chosen
        if reg == LIGHTHOUSE:
            self.flicker ^= 1
        return None

    def updown(self, d):
        if self.screen:
            n = len(list_rooms(self.screen))
            self.sel = (self.sel + d) % n

    def left(self):
        if self.screen:
            return 0                                # back to the sea
        self.move(-1, 0)
        return None

    def reset(self):
        if self.screen == 0:
            self.seen = set()
            self.bx, self.by = START
            return 0
        return None


def whirl_choice(frame, seen):
    """The 6507's choice: from (frame & 31) folded into 0-22, the first room
    not seen, counting on and round."""
    r = frame & 31
    if r >= NROOMS:
        r -= NROOMS                                 # with 32 rooms or more, never
    for k in range(NROOMS):
        room = (r + k) % NROOMS + 1
        if room not in seen:
            return room
    return r + 1


def preview(path, pic, rows=H):
    from PIL import Image
    S, T = 6, 8                                     # a dot is a little taller than wide on a television
    img = Image.new("RGB", (W * S, rows * T), (0, 0, 0))
    px = img.load()
    for (x, y) in pic:
        if y < rows:
            for i in range(S - 1):
                for j in range(T - 1):
                    px[x * S + i, y * T + j] = (90, 200, 90)
    img.save(path)


def checks():
    out = []
    out.append((all(where(x, y) == i + 1 for i, isle in enumerate(ISLANDS) for (_, x, y) in huts(isle)),
                "every hut is inside its island's box"))
    out.append((where(*START) == HARBOUR, "the boat starts in the harbour"))
    over = [(i, j) for i in range(NISLE) for j in range(i + 1, NISLE + 3)
            if not (BOXES[i][2] < BOXES[j][0] or BOXES[j][2] < BOXES[i][0]
                    or BOXES[i][3] < BOXES[j][1] or BOXES[j][3] < BOXES[i][1])]
    out.append((not over, f"no island's box overlaps another place's: {over}"))
    sizes = [len(i[4]) for i in ISLANDS]
    out.append((sum(sizes) == NROOMS and max(sizes) <= PER_PAGE and sorted(r for i in ISLANDS for r in i[4]) == sorted(NAMES),
                f"every room is on one island, and each island's list fits a page: {sizes}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
    m = Map()
    if len(sys.argv) > 1:
        preview(sys.argv[1], m.picture(), 80)
    print(BOXES)
