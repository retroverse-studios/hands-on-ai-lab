"""What the rooms built on src/rooms/room_base.tpl share, in the models:
the shift register, and numbers as the 6507 writes them."""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(__file__))), "kit", "tools"))
import make_font                        # noqa: E402
WIDTH = 24


class Rng:
    """The shift register: 16 bits, taps $B400, eight steps a roll, the low
    byte returned (QQRoll)."""

    def __init__(self, seed):
        self.v = seed

    def roll(self):
        for _ in range(8):
            self.v = (self.v >> 1) ^ (0xB400 if self.v & 1 else 0)
        return self.v & 0xFF


def dec(n, digits=4):
    """QQDec: n in `digits` places, spaces for the leading zeros."""
    return f"{n:{digits}d}"


def dec0(n, digits=5):
    """QQDecZ: n in `digits` places, with its zeros."""
    return f"{n:0{digits}d}"


def help_ok(lines):
    return len(lines) == 10 and all(len(t) <= WIDTH for t in lines)


def text_dots(s, col, row):
    """The dots of characters s drawn at character column col, picture row
    row, as DrawStr draws them."""
    out = set()
    for i, ch in enumerate(s):
        for r, line in enumerate(make_font.G[ch]):
            for c, d in enumerate(line):
                if d == "#":
                    out.add((4 * (col + i) + c, row + r))
    return out
