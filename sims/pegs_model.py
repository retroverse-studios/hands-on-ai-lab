"""Peg board: the reference model.

    python3 sims/pegs_model.py

Francis Galton's board (1889). Balls fall through eight rows of pegs,
going left or right at random at each, and pile up in nine bins. Nobody
aims a ball, and the piles make a bell. Lean the board and the bell slides
over, still a bell.

In whole numbers the 6507 does exactly:

- A ball makes eight bounces, each a roll of the shift register: right if
  (roll & 7) < L, the lean, 1 to 7 (4 is level). Its bin is how many times
  it went right, 0 to 8.
- Bin j's c-th ball (from 0) is the dot (13 + 8 j + c % 7, 62 - c // 7).
- The pegs: row k (0 to 7), peg i (0 to k), at (48 + 8 i - 4 k, 2 + 3 k).
  The bins' walls are the columns 12 + 8 j (j 0 to 9), rows 25 to 62:
  one dark row above the text.
- The first ten balls fall where you can see them: a ball on its way
  down, k bounces made, j of them right, is the dot (48 + 8 j - 4 k, 3 k).
  It stops by itself at 10, 100 and 500 balls.
"""
import sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from room_base import Rng, dec, help_ok, WIDTH   # noqa: E402

SEED = 0x51C3
ROWS = 8
STOPS = [10, 100, 500]
LEAN0 = 4
WALL_TOP = 25
FLOOR = 62
KNOB = "STICK: LEAN  FIRE: PAUSE"
HELP = ["       PEG BOARD        ", "", "EACH BALL BOUNCES LEFT  ", "OR RIGHT AT RANDOM AT   ",
        "EACH OF EIGHT PEGS. NO  ", "ONE AIMS IT, YET THE    ", "BINS MAKE A BELL.       ",
        "UP, DOWN: LEAN IT.      ", "FIRE: PAUSE. RESET: NEW.", "FIRE TO START           "]
assert help_ok(HELP) and len(KNOB) <= WIDTH


def pegs():
    return {(48 + 8 * i - 4 * k, 2 + 3 * k) for k in range(ROWS) for i in range(k + 1)}


def walls():
    return {(12 + 8 * j, y) for j in range(10) for y in range(WALL_TOP, FLOOR + 1)}


def stack_dot(j, c):
    return (13 + 8 * j + c % 7, FLOOR - c // 7)


class Room:
    def __init__(self):
        self.rng = Rng(SEED)
        self.lean = LEAN0
        self.reset()

    def reset(self):
        """RESET, a new lean, and the start: empty bins."""
        self.n = 0
        self.bins = [0] * (ROWS + 1)
        self.running = True

    def ball(self):
        j = sum((self.rng.roll() & 7) < self.lean for _ in range(ROWS))
        self.bins[j] += 1
        self.n += 1
        if self.n in STOPS:
            self.running = False

    def run_to_stop(self):
        while self.running:
            self.ball()

    def fire(self):
        if self.n < STOPS[-1]:
            self.running = not self.running

    def lean_by(self, d):
        if 1 <= self.lean + d <= 7:
            self.lean += d
            self.reset()

    def picture(self):
        pic = pegs() | walls()
        for j, c in enumerate(self.bins):
            pic |= {stack_dot(j, i) for i in range(c)}
        return pic

    def lines(self):
        return {64: f"{dec(self.n, 4)} BALLS, RIGHT {self.lean} IN 8".ljust(WIDTH), 72: KNOB.ljust(WIDTH)}


def checks():
    out = []
    worst = 0
    for lean in range(1, 8):
        r = Room()
        r.lean = lean
        r.run_to_stop(); r.fire(); r.run_to_stop(); r.fire(); r.run_to_stop()
        worst = max(worst, max(r.bins))
    room = (FLOOR + 1 - WALL_TOP) * 7
    out.append((worst <= room, f"at 500 balls, at every lean, the fullest bin holds {worst}: room for {room}"))
    r = Room()
    for _ in range(3):
        r.run_to_stop(); r.fire()
    out.append((r.bins[4] > 100 and r.bins[0] + r.bins[8] < 10,
                f"level, 500 balls: {r.bins}, the middle {r.bins[4]}, the two ends {r.bins[0] + r.bins[8]}"))
    return out


if __name__ == "__main__":
    for good, t in checks():
        print(("ok    " if good else "FAIL  ") + t)
