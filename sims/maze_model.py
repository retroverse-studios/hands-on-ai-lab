"""Mouse in a maze: the reference model, in whole numbers.

    python3 sims/maze_model.py

Q-learning. A mouse in a maze of 12 by 8 squares knows nothing: not where
the cheese is, not where the walls are. From each square it can go up,
down, left or right, and it keeps a number for each: how good it has found
that move to be, Q. It moves by the best of the four, or now and then at
random (EXPLORE). After each move it nudges that number towards what it
got plus most of the best number where it landed:

    Q(s, a) += (reward + 15/16 * max Q(s', .) - 4 - Q(s, a)) * RATE

The cheese is worth 255, and every step costs 4, so the numbers grow from
the cheese backwards: each run, the glow of squares the mouse has learned
are good spreads further back along the way it came. The cost makes a
place it keeps going round lose its glow, so when the cheese moves, the
mouse gives up on the old place sooner. Bumping a wall leaves it where it
was.

The cartridge (src/rooms/maze.inc) must match this move for move.
"""
W, H = 12, 8
SEED = 0x2600
CHEESE = 255
COST = 4                        # what a step costs
UP, DOWN, LEFT, RIGHT = 0, 1, 2, 3
STEP = ((0, -1), (0, 1), (-1, 0), (1, 0))
EXPLORE = (0, 26, 77)           # the EXPLORE knob: a roll under this, of 256, moves at random (0, 10%, 30%)
RATES = (0, 1, 2)               # the RATE knob: the nudge is the difference shifted right this many: all of it, 1/2, 1/4

# The mazes: # wall, S start; and the three places the cheese can be, the
# first where it starts. A tap of fire moves it to the next.
MAZES = (
    (("############",
      "#S...#.....#",
      "#.##.#.###.#",
      "#.#..#...#.#",
      "#.#.####.#.#",
      "#.#......#.#",
      "#...####...#",
      "############"), ((10, 6), (10, 1), (4, 5))),
    (("############",
      "#S.#.......#",
      "#..#.#####.#",
      "#.##.#...#.#",
      "#....#.#.#.#",
      "####.#.#...#",
      "#......#...#",
      "############"), ((10, 6), (8, 3), (1, 6))),
)


class Dice:
    """Nearly English's dice."""
    def __init__(self, rng=SEED):
        self.rng = rng

    def roll(self):
        for _ in range(8):
            low = self.rng & 1
            self.rng >>= 1
            if low:
                self.rng ^= 0xB400
        return self.rng & 0xFF


def parse(maze):
    rows, spots = MAZES[maze]
    wall = [[c == "#" for c in r] for r in rows]
    start = next((x, y) for y, r in enumerate(rows) for x, c in enumerate(r) if c == "S")
    return wall, start, spots


class Mouse:
    def __init__(self, maze=0, explore=1, rate=0, dice=None):
        self.explore, self.rate = explore, rate
        self.dice = dice or Dice()
        self.new_maze(maze)

    def new_maze(self, maze):
        """A maze, and a mouse that has learned nothing."""
        self.maze = maze
        self.wall, self.start, self.spots = parse(maze)
        self.spot = 0
        self.cheese = self.spots[0]
        self.forget()

    def forget(self):
        """RESET: every number back to nought, the mouse at the start, no runs."""
        self.q = [[[0] * 4 for _ in range(W)] for _ in range(H)]    # q[y][x][move], 0-255
        self.at = self.start
        self.runs = 0
        self.steps = 0              # steps in this run
        self.last = 0               # steps the last run took
        self.record = []            # steps each run took

    def move_cheese(self):
        """A tap of fire: the cheese to its next place. What the mouse has learned stays."""
        self.spot = (self.spot + 1) % len(self.spots)
        self.cheese = self.spots[self.spot]

    def best(self, x, y):
        """The best move here: the highest Q; a tie broken by the dice, so a
        mouse that knows nothing wanders."""
        q = self.q[y][x]
        top = max(q)
        ties = [a for a in range(4) if q[a] == top]
        if len(ties) == 1:
            return ties[0]
        return ties[(self.dice.roll() * len(ties)) >> 8]

    def step(self):
        """One move, and what it taught. -> True when it reaches the cheese."""
        x, y = self.at
        if self.dice.roll() < EXPLORE[self.explore]:
            a = self.dice.roll() & 3
        else:
            a = self.best(x, y)
        nx, ny = x + STEP[a][0], y + STEP[a][1]
        if self.wall[ny][nx]:
            nx, ny = x, y
        if (nx, ny) == self.cheese:
            target = CHEESE
        else:
            q2 = self.q[ny][nx]
            m = max(q2)
            target = max(0, m - (m >> 4) - COST)    # 15/16 of the best there, less the step
        old = self.q[y][x][a]
        k = RATES[self.rate]
        self.q[y][x][a] = old + ((target - old) >> k) if target >= old else old - ((old - target + (1 << k) - 1) >> k)
        self.steps += 1
        if (nx, ny) == self.cheese:
            self.runs += 1
            self.last = self.steps
            self.record.append(self.steps)
            self.steps = 0
            self.at = self.start
            return True
        self.at = (nx, ny)
        return False

    def run(self, most=5000):
        for _ in range(most):
            if self.step():
                return True
        return False

    def value(self, x, y):
        return max(self.q[y][x])


def shortest(m):
    """The fewest steps from the start to the cheese."""
    from collections import deque
    seen = {m.start: 0}
    todo = deque([m.start])
    while todo:
        x, y = todo.popleft()
        for dx, dy in STEP:
            n = (x + dx, y + dy)
            if not m.wall[n[1]][n[0]] and n not in seen:
                seen[n] = seen[(x, y)] + 1
                todo.append(n)
    return seen[m.cheese]


def level(v):
    """A square's shade for its best number: 0 to 13. A wall is 16."""
    return min(13, v >> 4)


def checks():
    out = []
    for k in range(len(MAZES)):
        m = Mouse(k)
        for i in range(3):
            if i:
                m.move_cheese()
            out.append((not m.wall[m.cheese[1]][m.cheese[0]] and shortest(m) > 5, f"maze {k + 1}, cheese {i + 1} at {m.cheese}: {shortest(m)} steps from the start"))
    m = Mouse()
    for _ in range(30):
        m.run()
    m.move_cheese()
    m.run(20000)
    first = m.record[-1]
    for _ in range(30):
        m.run(20000)
    out.append((first > m.record[-1], f"the cheese moved after 30 runs: the next run takes {first} steps, it looking where it was; 30 runs on, {m.record[-1]}"))
    m = Mouse()
    best = shortest(m)
    for _ in range(40):
        m.run()
    out.append((m.record[-1] <= best + 4, f"EXPLORE 10%, RATE 1: runs of {m.record[:6]} ... {m.record[-5:]} steps; the shortest way is {best}"))
    for e in range(3):
        for r in range(3):
            m = Mouse(explore=e, rate=r)
            ok = all(m.run() for _ in range(30))
            out.append((ok, f"EXPLORE {e}, RATE {r}: the first run {m.record[0]} steps, the tenth {m.record[9] if len(m.record) > 9 else '-'}, the thirtieth {m.record[-1]}"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
