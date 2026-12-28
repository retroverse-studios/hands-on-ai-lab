"""The colour of every row of every screen, as lists for the cartridge.

    python3 tools/make_rows.py build/gen/rows.inc

A television line of the picture has one colour, so a screen is painted in
bands of rows. The same three colours mean the same thing everywhere:
the picture has its island's colour, white says what happened, yellow says
what the stick and fire do.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path[:0] = [os.path.join(os.path.dirname(HERE), d) for d in ("sims", os.path.join("kit", "tools"))]
import lab_map                                      # noqa: E402
from rows import bands, write                       # noqa: E402

SAYS, DOES, SOFT = 0x0E, 0x1C, 0x0A                 # white, yellow, grey
ISLE = {1: 0xCA, 2: 0x9A, 3: 0x2A, 4: 0x4A, 5: 0xBA, 6: 0x6A}
OF = {r: n + 1 for n, isle in enumerate(lab_map.ISLANDS) for r in isle[4]}


def usual(r, *top, says=64):
    """A room: its picture, then white from row `says`, then yellow at 72."""
    return bands(*(top or ((0, ISLE[OF[r]]),)), (says, SAYS), (72, DOES))


def ramp(cols, end=64):
    return tuple((i * end // len(cols), c) for i, c in enumerate(cols))


ROOMS = {r: usual(r) for r in range(1, 37)}
I = {r: ISLE[OF[r]] for r in ROOMS}
ROOMS[1] = usual(1, *ramp([0x46, 0x38, 0x2A, 0x1A, 0xAA, 0x9A, 0x8A, 0x88]))    # up is how hot the drink is
ROOMS[2] = usual(2, *ramp([0x5A, 0x5A, 0x6A, 0x6A, 0x7A, 0x7A, 0x8A, 0x8A]))
ROOMS[5] = usual(5, says=55)
ROOMS[6] = usual(6, says=55)
ROOMS[8] = usual(8, says=55)
ROOMS[10] = usual(10, says=55)
ROOMS[12] = usual(12, *ramp([0x86, 0x76, 0x68, 0x5A, 0x4A, 0x3A, 0x2C, 0x2C, 0x2C, 0x2C, 0x3A, 0x4A, 0x5A, 0x68, 0x76, 0x86]))
ROOMS[13] = usual(13, (0, I[13]), (39, SAYS), (46, 0x9A))       # its words, the one it is on, the odds
ROOMS[19] = usual(19, (0, DOES), (7, I[19]))                    # the rule, then the cloth
ROOMS[20] = usual(20, (0, 0xCA), (9, 0x4A), (25, I[20]))        # A, B, the counts
ROOMS[21] = usual(21, (0, I[21]), (20, 0xAA))
ROOMS[22] = usual(22, (0, SAYS), (24, 0x2E), (38, 0x2A), (46, 0x28), (54, 0x26))    # the likeliest is brightest
ROOMS[23] = usual(23, (0, SAYS), (6, I[23]), (47, SOFT), says=55)
ROOMS[24] = usual(24, says=55)
ROOMS[25] = usual(25, (0, I[25]), (48, SOFT), says=55)
ROOMS[26] = usual(26, (0, I[26]), (46, 0x9A), says=62)
ROOMS[27] = usual(27, (0, I[27]), (47, 0xCA))
ROOMS[30] = usual(30, (0, SOFT), (25, I[30]))
ROOMS[33] = usual(33, (0, I[33]), (7, SOFT), (15, I[33]), (23, SOFT), (31, I[33]), (39, SOFT), (47, I[33]), (55, SOFT))
for r in (20, 29, 31, 33):                                      # the last line is a result too, not a control
    ROOMS[r] = [(n, SAYS if c == DOES and i == len(ROOMS[r]) - 1 else c) for i, (n, c) in enumerate(ROOMS[r])]
ROOMS[6] = usual(6, (0, I[6]), (55, SAYS), says=63)
ROOMS[6][-2] = (ROOMS[6][-2][0], DOES)                          # FIRE: NUDGE
# ELIZA's log is eight lines, and an exchange is three of them, yours and its two:
# so after any number of exchanges yours are the third and the sixth.
ROOMS[34] = usual(34, (0, I[34]), (15, 0x9A), (23, I[34]), (39, 0x9A), (47, I[34]), says=63)
ROOMS[34][-2:] = [(8, 0x9A), (9, DOES)]                         # and the sentence you are making is yours too
ROOMS[35] = usual(35, (0, SAYS), (14, I[35]))
ROOMS[36] = usual(36, (0, SAYS), (14, I[36]), (30, 0x9A))

NISLE = lab_map.NISLE
LISTS = [bands((0, 0xCA), (22, 0xDA), (47, 0x9A), (64, SAYS), (72, DOES))]      # 0: the map
LISTS += [ROOMS[r] for r in range(1, 37)]                                       # 1-36: the rooms
HELP0 = len(LISTS)                                                              # an island's help pages
LISTS += [bands((0, ISLE[n]), (7, 0x0C), (71, DOES)) for n in range(1, NISLE + 1)]
ISLE0 = len(LISTS)                                                              # an island's list of rooms
LISTS += [bands((0, c), (7, 0x0C), (63, c), (71, DOES)) for c in [ISLE[n] for n in range(1, NISLE + 1)] + [0x9A]]


if __name__ == "__main__":
    write(sys.argv[1], LISTS, [0] + [HELP0 + OF[r] - 1 for r in range(1, 37)], map_rows=ISLE0)
