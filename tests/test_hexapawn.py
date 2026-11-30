"""Check the Matchboxes room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_hexapawn.py

The room is driven with the joystick, and sims/hexapawn_model.py is played
beside it with the same dice. At every turn of yours the board, the beads
in all 19 boxes and the counts must be the model's, and so must the
picture: the squares, shaded by what is on them, and every box with its
beads. At every game's end the beads and counts again.

Covered: games by joystick, a pawn chosen and its square; a game's end and
a tap to go on; pause; WHITE at BEST and SPEED at FAST, until the console
has lost its last game and wins every one after; RESET, every box full
again; WHITE at RANDOM. Then the model's own checks. Every frame 262 lines,
no read or write out of bounds.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(ROOT, "sims"))
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
from test_lab import Lab            # noqa: E402
import labtest                      # noqa: E402
import make_font                    # noqa: E402
import hexapawn_model as hm         # noqa: E402

HS_WHITE, HS_OVER = 2, 4
HM_YOU = 0
BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]
SHADE = (2, 7, 16)
BOX_X, BOX_Y = (56, 66, 76, 86), (4, 14, 24, 34, 44)
BEAD_XY = ((1, 1), (3, 1), (1, 3), (3, 3))


def bcd(lo, hi):
    return (hi >> 4) * 1000 + (hi & 15) * 100 + (lo >> 4) * 10 + (lo & 15)


def picture(m):
    """What the screen shows at your turn: the squares and the boxes."""
    out = set()
    for sq in range(9):
        level = SHADE[m.board[sq]]
        cx, cy = 8 * (2 * (sq % 3) + 1), 8 * (2 * (sq // 3) + 1)
        for dy in range(8):
            for dx in range(8):
                if level > BAYER[dy % 4][dx % 4]:
                    out.add((cx + dx, cy + dy))
    for k in range(len(hm.BOXES)):
        x0, y0 = BOX_X[k % 4], BOX_Y[k // 4]
        for d in range(6):
            out |= {(x0 + d, y0), (x0 + d, y0 + 5), (x0, y0 + d), (x0 + 5, y0 + d)}
        for i, (bx, by) in enumerate(BEAD_XY):
            if m.beads[k] >> i & 1:
                out |= {(x0 + bx + a, y0 + by + b) for a in (0, 1) for b in (0, 1)}
    return out


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []
        self.m = hm.Machine()
        self.bad = []
        self.looks = 0
        self.auto = None                # while the console plays white: (its chooser,) for the model
        self.games = 0
        self.record = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def state(self):
        return (tuple(self.z("HXB", k) for k in range(9)), [self.z("HXBEAD", k) for k in range(len(hm.BOXES))],
                bcd(self.z("HXGAME"), self.z("HXGAME", 1)), bcd(self.z("HXLOST"), self.z("HXLOST", 1)))

    def model(self):
        m = self.m
        return (m.board, list(m.beads), m.games, m.lost)

    def compare(self, what, pic=True, board=True):
        self.looks += 1
        got, want = self.state(), self.model()
        if not board:
            got, want = got[1:], want[1:]
        if got != want and len(self.bad) < 4:
            self.bad.append((self.lab.n, what, got, want))
        if pic:
            p, w = self.lab.picture(64), picture(self.m)
            if p != w and len(self.bad) < 4:
                self.bad.append((self.lab.n, what, "picture", len(p - w), len(w - p)))

    def frame(self, **k):
        self.lab.frame(**k)
        g = bcd(self.z("HXGAME"), self.z("HXGAME", 1))
        if self.auto and g != self.games:
            self.games = g
            self.record.append(self.m.game(self.auto[0]))
            self.compare("a game's end", pic=False, board=False)     # at FAST the next game may have begun

    def frames(self, n, **k):
        for _ in range(n):
            self.frame(**k)

    def press(self, stick="", fire=False, reset=False):
        self.frames(3, stick=stick, fire=fire, reset=reset)
        self.frames(3)

    def hold(self):
        self.frames(45, fire=True)
        self.frames(3)

    def until(self, test, most=2000):
        for _ in range(most):
            if test():
                return True
            self.frame()
        return False

    def your_turn(self):
        return self.z("HXST") == HS_WHITE and self.z("HXK") == 0 and self.z("HXMSG") == HM_YOU and not self.z("HXDIRTY")

    def goto(self, sq):
        for _ in range(6):
            c = self.z("HXCUR")
            if c == sq:
                return
            self.press("R" if c % 3 < sq % 3 else "L" if c % 3 > sq % 3 else "D" if c < sq else "U")

    def move(self, mv):
        self.goto(mv[0])
        self.press(fire=True)
        self.goto(mv[1])
        self.press(fire=True)

    def stage(self, what, ok=True):
        good = ok and not self.bad
        m = self.m
        self.results.append((good, f"{what}: {m.games} games, the console lost {m.lost}; the model's board, beads and "
                                   f"counts at {self.looks} looks" + ("" if not self.bad else f"; BUT first at {self.bad[0]}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(14):
        lab.press("D")                      # the menu's fifteenth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 15 and r.z("HXROOM") == 0, "the menu's fifteenth room opens Matchboxes' help page"))
    r.results.append((r.text(0) == "       MATCHBOXES       " and r.text(48) == "DOT AND FIRE: A PAWN AND",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    lab.press(fire=True)
    m = r.m

    # Games by joystick: white always makes its first move in the list.
    games = 0
    while games < 4:
        if not r.until(lambda: r.your_turn() or r.z("HXST") == HS_OVER, 3000):
            r.results.append((False, f"stuck at frame {lab.n}, state {r.z('HXST')} step {r.z('HXK')}"))
            break
        if r.z("HXST") == HS_OVER:
            r.until(lambda: not r.z("HXDIRTY"), 100)
            r.compare("game over", pic=False)
            r.press(fire=True)              # a tap: no wait
            m.new_game()
            games += 1
            continue
        r.compare("your turn")
        mv = hm.moves(m.board, hm.WHITE)[0]
        r.move(mv)
        if m.white(mv) is None:
            m.black()
    r.stage("four games by joystick")
    r.until(r.your_turn)
    r.results.append((r.text(64).startswith("YOUR MOVE  LOST") and r.text(72) == "< WHITE      YOU > FIRE ",
                      "the text: " + r.text(64) + " | " + r.text(72)))

    r.until(r.your_turn)
    r.hold()                                # pause; SPEED FAST; WHITE BEST
    r.results.append((r.z("HXRUN") == 0, "fire held pauses it"))
    r.press("R"); r.press("U")
    r.press("L"); r.press("U"); r.press("U")
    r.results.append((r.text(72) == "< WHITE     BEST > FIRE ", "the knob line: " + r.text(72)))
    m.new_game()
    r.games = m.games
    r.auto = (hm.best_white,)
    r.press(fire=True)
    r.until(lambda: len(r.record) >= 90, 6000)
    record = r.record[:90]
    last = max((g for g, w in enumerate(record) if w == hm.WHITE), default=-1)
    r.stage("90 games against the best white, fast")
    r.results.append((len(record) == 90 and last < 80 and all(w == hm.BLACK for w in record[last + 1:]),
                      f"it lost {sum(w == hm.WHITE for w in record)} of them, the last at game {last + 1}, and none after"))
    r.hold()
    r.auto = None
    r.frames(10)
    r.compare("paused", pic=False, board=False)
    pic = lab.picture(64)
    wall = {p for p in picture(m) if p[0] >= 56}
    r.results.append(({p for p in pic if p[0] >= 56} == wall,
                      f"the boxes on the screen are the model's: {sum(bin(b).count('1') for b in m.beads)} beads left of 47"))

    r.press(reset=True)                     # RESET: every box full
    m.beads = [(1 << len(hm.moves(b, hm.BLACK))) - 1 for b in hm.BOXES]
    m.games = m.won = m.lost = 0
    m.new_game()
    r.press("D")                            # WHITE: RANDOM (WHITE is the knob chosen)
    m.new_game()
    r.results.append((r.text(72) == "< WHITE   RANDOM > FIRE ", "the knob line: " + r.text(72)))
    r.games, r.record = 0, []
    r.auto = (None,)
    r.press(fire=True)
    r.until(lambda: len(r.record) >= 30, 4000)
    r.stage("RESET, then 30 games against white at random", len(r.record) >= 30)

    r.results += hm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
