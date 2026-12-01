"""Check Wires and brains in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_wires.py

Beside sims/wires_model.py: at the start of each generation the picture's
top 64 rows dot for dot, every cell's state in the cartridge's RAM, both
lines of text and the cursor are the model's. Wireworld's clock and
diodes for 40 generations; cells changed with fire, the change made at a
generation's end; Brian's Brain from its soup, wrapping round, with cells
changed; the clock with wire drawn on to it; RESET round all three worlds
and back. Every frame is 262 lines.
"""
from room_test import Room
import wires_model as wm


def ram_grid(r):
    ram = r.lab.m.e3ram[1]
    g = []
    for y in range(wm.HT):
        row = []
        for x in range(wm.W):
            k, bit = x >> 3, 0x80 >> (x & 7)
            h, t, w = (ram[9 * y + k] & bit, ram[9 * y + 3 + k] & bit, ram[9 * y + 6 + k] & bit)
            row.append(wm.H if h else wm.T if t else wm.C if w else wm.E)
        g.append(row)
    return g


def at_start(r):
    """At a generation's start: row 0 not yet written or drawn."""
    return r.v("MODE") == 1 and r.v("JOB") in (2, 3, 4) and r.v("Y") == 0


def gen(r):
    return r.v("GEN") | r.v("GEN", 1) << 8


def until_start(r, most=400):
    for _ in range(most):
        if at_start(r) and r.v("PEND") == 0:
            return True
        r.lab.frame()
    r.slow += 1
    return False


def look(r, what):
    until_start(r)
    while r.m.gen < gen(r):
        r.m.step()
    grid = ram_grid(r)
    want = [row[:] for row in r.m.g]
    if r.m.brain:                        # Brian's Brain keeps no wire: the plane is all clear
        want = [[wm.E if s == wm.C else s for s in row] for row in want]
    return r.compare(f"{what}, generation {gen(r)}", extra=[
        (grid == want, "the cells in RAM are not the model's"),
        ((r.v("CX"), r.v("CY")) == (r.m.cx, r.m.cy), f"cursor at {(r.v('CX'), r.v('CY'))}, not {(r.m.cx, r.m.cy)}")])


def move_to(r, x, y):
    while (r.m.cx, r.m.cy) != (x, y):
        d = "R" if x > r.m.cx else "L" if x < r.m.cx else "D" if y > r.m.cy else "U"
        r.lab.press(d)
        r.m.move(d)


def edit(r, x, y, what):
    move_to(r, x, y)
    r.lab.press(fire=True)
    for _ in range(400):                 # the change is made at a generation's end
        if r.v("PEND") == 0:
            break
        r.lab.frame()
    g = gen(r)
    while r.m.gen < g:
        r.m.step()
    r.m.edit()
    look(r, what)


def main():
    r = Room("WB", 7, 32)
    r.open(wm.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = wm.Room()
    look(r, "the clock and two diodes")
    for k in range(8):
        lab.frames(25)
        look(r, "  running")
    edit(r, 20, 12, "a cell of the blocked wire beyond the backward diode made a head")
    edit(r, 15, 12, "the backward diode's gap filled with wire")
    for k in range(4):
        lab.frames(30)
        look(r, "  electrons now get through below")
    lab.press("R")                       # held: the cursor runs
    for _ in range(40):
        lab.frame("R")
    lab.frames(3)
    went = r.v("CX") - r.m.cx
    r.m.cx = r.v("CX")
    r.results.append((went > 4, f"the stick held right 43 frames: the cursor went {went} cells, faster than pushes"))
    look(r, "the stick held right")
    lab.press(reset=True)                # the soup: the register has not rolled before
    r.m.next_preset()
    look(r, "RESET: Brian's Brain from a soup")
    for k in range(10):
        lab.frames(30)
        look(r, "  running, wrapping round")
    edit(r, 5, 5, "a cell turned on")
    edit(r, 5, 5, "  and off again")
    lab.press(reset=True)
    r.m.next_preset()
    look(r, "RESET: a clock and a wire")
    for x in range(10, 14):
        edit(r, x, 9, "  wire drawn")
    for k in range(3):
        lab.frames(30)
        look(r, "  running")
    lab.press(reset=True)
    r.m.next_preset()
    look(r, "RESET: round to the clock and two diodes")
    r.finish(wm.checks())


if __name__ == "__main__":
    main()
