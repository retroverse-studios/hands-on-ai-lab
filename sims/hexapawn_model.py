"""Matchboxes: the reference model.

    python3 sims/hexapawn_model.py

Hexapawn, Martin Gardner's game of 1962: a board of three by three, three
pawns a side. A pawn moves one square forward into an empty square, or one
square forward and across to take. A side wins by reaching the far row, by
taking every pawn, or when the other side cannot move.

You play white and move first. The console plays black, and learns the
way Gardner's matchbox machine did. It has a box for every position it can
face, holding a bead for each move it can make there. It draws a bead at
random and makes that move. When it loses, the bead it played last is
thrown away. If it comes to a box with no beads left, it resigns, and the
bead before is thrown away. Nobody tells it how to play.

The cartridge (src/rooms/hexapawn.inc) must match this move for move.
"""
EMPTY, WHITE, BLACK = 0, 1, 2
START = (BLACK, BLACK, BLACK, EMPTY, EMPTY, EMPTY, WHITE, WHITE, WHITE)   # row 0 at the top
SEED = 0x2600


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

    def below(self, n):
        return (self.roll() * n) >> 8


def moves(board, side):
    """Every move side can make, as (from, to), in a fixed order: by the
    square moved from, then straight on, then taking to the left, then to
    the right."""
    out = []
    step = -3 if side == WHITE else 3
    other = BLACK if side == WHITE else WHITE
    for sq in range(9):
        if board[sq] != side:
            continue
        to = sq + step
        if not 0 <= to < 9:
            continue
        col = sq % 3
        if board[to] == EMPTY:
            out.append((sq, to))
        if col > 0 and board[to - 1] == other:
            out.append((sq, to - 1))
        if col < 2 and board[to + 1] == other:
            out.append((sq, to + 1))
    return out


def play(board, move):
    b = list(board)
    b[move[1]] = b[move[0]]
    b[move[0]] = EMPTY
    return tuple(b)


def won(board, side):
    """Has side just won, by the move it made?"""
    other = BLACK if side == WHITE else WHITE
    far = range(0, 3) if side == WHITE else range(6, 9)
    if any(board[sq] == side for sq in far):
        return True
    if other not in board:
        return True
    return not moves(board, other)


MIRROR = (2, 1, 0, 5, 4, 3, 8, 7, 6)


def mirror(board):
    return tuple(board[MIRROR[sq]] for sq in range(9))


def canon(board):
    """A position and its mirror image share a box, as in Gardner's machine:
    the box is kept for whichever of the two is smaller, read square by
    square. -> (that board, whether it is the mirror)."""
    m = mirror(board)
    return (m, True) if m < board else (board, False)


def positions():
    """Every position black can face, a position and its mirror image as
    one, in the order a search from the start finds them: the matchboxes."""
    seen, order, todo = set(), [], [START]
    while todo:
        b = todo.pop(0)
        for m in moves(b, WHITE):
            w = play(b, m)
            if won(w, WHITE):
                continue
            w = canon(w)[0]
            if w in seen:
                continue
            seen.add(w)
            order.append(w)
            for n in moves(w, BLACK):
                c = play(w, n)
                if not won(c, BLACK):
                    todo.append(c)
    return order


BOXES = positions()
BOX = {b: k for k, b in enumerate(BOXES)}


class Machine:
    def __init__(self, dice=None):
        self.dice = dice or Dice()
        self.beads = [(1 << len(moves(b, BLACK))) - 1 for b in BOXES]   # a bit for each move
        self.games = self.won = self.lost = 0
        self.new_game()

    def new_game(self):
        self.board = START
        self.last = None            # (box, bead) of the console's last move
        self.over = None            # None, WHITE or BLACK: who won

    def white(self, move):
        """You move. -> who has won, or None."""
        assert move in moves(self.board, WHITE)
        self.board = play(self.board, move)
        if won(self.board, WHITE):
            return self.end(WHITE)
        return None

    def black(self):
        """The console moves: a bead at random from this position's box.
        -> the move made, or None if it resigned."""
        board, flip = canon(self.board)
        k = BOX[board]
        beads = [i for i in range(8) if self.beads[k] >> i & 1]
        if not beads:
            self.end(WHITE)
            return None
        i = beads[self.dice.below(len(beads))]
        move = moves(board, BLACK)[i]
        if flip:
            move = (MIRROR[move[0]], MIRROR[move[1]])
        self.last = (k, i)
        self.board = play(self.board, move)
        if won(self.board, BLACK):
            self.end(BLACK)
        return move

    def end(self, winner):
        self.over = winner
        self.games += 1
        if winner == BLACK:
            self.won += 1
        else:
            self.lost += 1
            if self.last:                               # the bead that lost is thrown away
                k, i = self.last
                self.beads[k] &= ~(1 << i)
        return winner

    def random_white(self):
        """A white move at random, for training without a player."""
        ms = moves(self.board, WHITE)
        return ms[self.dice.below(len(ms))]

    def game(self, white=None):
        """A whole game, white at random unless given a chooser."""
        self.new_game()
        while True:
            if self.white((white or (lambda m: m.random_white()))(self)):
                break
            self.black()
            if self.over:
                break
        return self.over


def value(board, side):
    """+1 if white wins from here with best play by both, side to move; -1 if black does."""
    ms = moves(board, side)
    if side == WHITE:
        return max((1 if won(play(board, x), WHITE) else value(play(board, x), BLACK)) for x in ms)
    return min((-1 if won(play(board, x), BLACK) else value(play(board, x), WHITE)) for x in ms)


def good(board):
    """White's best moves here: a bit for each, in moves() order."""
    ms = moves(board, WHITE)
    scored = [1 if won(play(board, x), WHITE) else value(play(board, x), BLACK) for x in ms]
    return sum(1 << i for i, v in enumerate(scored) if v == max(scored))


def white_positions():
    """Every position white can face, in the order a search from the start finds them."""
    seen, order, todo = {START}, [START], [START]
    while todo:
        b = todo.pop(0)
        for m in moves(b, WHITE):
            w = play(b, m)
            if won(w, WHITE):
                continue
            for n in moves(w, BLACK):
                c = play(w, n)
                if won(c, BLACK) or c in seen:
                    continue
                seen.add(c)
                order.append(c)
                todo.append(c)
    return order


WHITES = white_positions()
GOOD = {b: good(b) for b in WHITES}


def best_white(m):
    """White's strongest play: one of its best moves, chosen by the dice."""
    ms = moves(m.board, WHITE)
    g = [x for i, x in enumerate(ms) if GOOD[m.board] >> i & 1]
    return g[m.dice.below(len(g))]


def key(board):
    """A board in three bytes, two bits a square, as the cartridge keeps it."""
    v = 0
    for sq in board:
        v = v << 2 | sq
    v <<= 6                     # 18 bits, to the top of 24
    return (v >> 16, (v >> 8) & 255, v & 255)


def checks():
    out = []
    n = [len(moves(b, BLACK)) for b in BOXES]
    out.append((max(n) <= 4, f"{len(BOXES)} matchboxes, {sum(n)} beads, at most {max(n)} in a box; "
                              f"white faces {len(WHITES)} positions, with at most {max(len(moves(b, WHITE)) for b in WHITES)} moves"))
    out.append((value(START, WHITE) == -1, "with best play by both, black wins: the machine can learn never to lose"))
    # Against white at random: how many games until it never loses again?
    learned, losses = [], []
    for seed in range(1, 201):
        m = Machine(Dice(seed * 77 + 1))
        record = [m.game() for _ in range(300)]
        last = max((g for g, w in enumerate(record) if w == WHITE), default=-1)
        learned.append(last + 1)
        losses.append(sum(w == WHITE for w in record))
    learned.sort()
    out.append((learned[-1] < 300, f"against white at random, over 200 machines: it loses its last game by game "
                                    f"{learned[100]} in half of them and by {learned[-1]} in all; it loses "
                                    f"{sum(losses) / 200:.1f} games before it never loses again"))
    # Against the best white: black wins hexapawn with best play, and the machine learns to.
    m = Machine(Dice(99))
    record = [m.game(best_white) for _ in range(200)]
    last = max((g for g, w in enumerate(record) if w == WHITE), default=-1)
    out.append((all(w == BLACK for w in record[last + 1:]) and last < 150,
                f"against the best white: it loses {sum(w == WHITE for w in record)} games, the last at game {last + 1}, "
                f"and never again"))
    return out


if __name__ == "__main__":
    for good, text in checks():
        print(("ok    " if good else "FAIL  ") + text)
