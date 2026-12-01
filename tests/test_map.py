"""Check the map, room 0, in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_map.py

The map is driven with the joystick beside sims/lab_map.py driven the same
way. After every push, once the map has finished drawing, every dot of the
picture and the two lines of text, the cursor, the boat, the screen and the
rooms visited must be the model's: sailing, landing on each island and its
list, going into rooms and coming back with SELECT, the whirlpool, the
lighthouse, the harbour's list A to Z over its four pages, and RESET.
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
import lab_map as mm              # noqa: E402


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = mm.Map()
        self.results = []
        self.slow = 0
        self.switch = "flicker" in self.lab.sym

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def settle(self):
        if not self.lab.map_idle():
            self.slow += 1

    def seen(self):
        bits = [self.z("MSEEN", i) for i in range((mm.NROOMS + 7) // 8)]
        return {r for r in mm.NAMES if bits[(r - 1) >> 3] & (0x80 >> ((r - 1) & 7))}

    def went(self, room):
        """The model went to `room`: 0 starts the map again; another room
        is checked, then left with SELECT."""
        if room is None:
            return
        if room:
            self.lab.frames(20)
            self.results.append((self.z("room") == room, f"  into room {room}, {mm.NAMES[room]}: room {self.z('room')}"))
            self.lab.press(select=True)
        self.m.open()

    def push(self, what):
        """One push on both: U, D, L, R, F(ire), X (RESET) or S (SELECT)."""
        m, lab = self.m, self.lab
        go = None
        if what == "F":
            lab.press(fire=True)
            chosen = None
            if m.screen == 0 and m.region() == mm.WHIRLPOOL:
                lab.frames(20)
                chosen = self.z("room")
            go = m.fire(chosen)
            if chosen is not None:
                self.results.append((go == chosen, f"  the whirlpool: room {chosen}, {mm.NAMES.get(chosen)}"))
        elif what == "X":
            lab.press(reset=True)
            go = m.reset()
        elif what == "S":
            lab.press(select=True)
            go = 0
        else:
            lab.press(what)
            if m.screen:
                if what in "UD":
                    m.updown(1 if what == "D" else -1)
                elif what == "L":
                    go = m.left()
            else:
                m.move(*{"U": (0, -1), "D": (0, 1), "L": (-1, 0), "R": (1, 0)}[what])
        self.went(go)
        self.settle()

    def sail(self, x, y):
        """Hold the stick towards (x, y), then push the last dots."""
        for _ in range(400):
            bx, by = self.z("MAPX"), self.z("MAPY")
            if abs(bx - x) <= 3 and abs(by - y) <= 3:
                break
            stick = ("R" if bx < x - 3 else "L" if bx > x + 3 else "") + ("D" if by < y - 3 else "U" if by > y + 3 else "")
            self.lab.frame(stick)
        self.lab.frames(3)
        self.settle()
        self.m.bx, self.m.by = self.z("MAPX"), self.z("MAPY")
        self.look(f"sailed to {self.m.bx}, {self.m.by}")
        while (self.m.bx, self.m.by) != (x, y):
            self.push("R" if self.m.bx < x else "L" if self.m.bx > x else "D" if self.m.by < y else "U")

    def look(self, what):
        m, lab = self.m, self.lab
        bad = []
        pic = lab.picture(80)
        want = m.picture()
        if pic != want:
            bad.append(f"picture: {len(pic - want)} extra dots, {len(want - pic)} missing: "
                       f"{sorted(pic - want)[:4]} {sorted(want - pic)[:4]}")
        for row, t in m.lines().items():
            got = lab.text(row, make_font.G)
            if got != t:
                bad.append(f"row {row}: {got!r}, not {t!r}")
        cx, cy = m.cursor()
        if self.z("cur") != 79 - cy:
            bad.append(f"cursor row {79 - self.z('cur')}, not {cy}")
        state = (self.z("MSCREEN"), self.z("MAPX"), self.z("MAPY"), self.seen())
        if state != (m.screen, m.bx, m.by, m.seen):
            bad.append(f"screen, boat, seen {state[:3]} {sorted(state[3])}, not {m.screen, m.bx, m.by} {sorted(m.seen)}")
        if m.screen and self.z("MSEL") != m.sel:
            bad.append(f"chosen {self.z('MSEL')}, not {m.sel}")
        if self.switch and self.z("flicker") != m.flicker:
            bad.append(f"flicker {self.z('flicker')}, not {m.flicker}")
        lines = m.lines()
        say = lines[64].strip() + " | " + lines[72].strip()
        if m.screen:
            say = lines[0].strip() + " | " + say
        self.results.append((not bad, f"{what}: " + say + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    try:
        steps(r)
    except Exception:
        print("stopped at frame", r.lab.n, "room", r.z("room"), "job", r.z("MJOB"), "screen", r.z("MSCREEN"),
              "boat", r.z("MAPX"), r.z("MAPY"), "model", r.m.screen, r.m.bx, r.m.by)
        raise
    r.results.append((r.slow == 0, f"every push's drawing done within 600 frames: {r.slow} not"))
    r.results += mm.checks()
    r.lab.finish(r.results)
    labtest.report(r.results)


def steps(r):
    m = r.m
    r.settle()
    r.results.append((r.z("room") == 0 and r.lab.n < 60, f"the cartridge opens on the map, drawn in {r.lab.n} frames"))
    r.look("power on: the boat in the harbour")
    for s in "ULDR":
        r.push(s)
        r.look(f"  {s}")
    # Each island, and its list.
    for i, isle in enumerate(mm.ISLANDS):
        (cx, cy) = isle[2]
        r.sail(cx, cy + 8)
        r.look(f"at island {i + 1}")
        r.push("F")
        r.look(f"  landed: its list")
        for k in range(len(isle[4]) + 1):
            r.push("D")
            r.look(f"  down {k + 1}")
        r.push("U")
        r.push("U")
        r.look("  up two, round the top")
        r.push("F")                         # into a room, and back with SELECT
        r.look("  into the room chosen and back: its hut filled, the boat where it was")
        r.push("F")
        r.look("  the list again: the room starred")
        r.push("L")
        r.look("  left: back to sea")
    r.push("F")
    r.push("S")
    r.look("SELECT on a list: back to sea")
    # The whirlpool.
    r.sail(*mm.WHIRL)
    r.look("at the whirlpool")
    for k in range(3):
        r.push("F")
        r.look(f"  fire: somewhere new, and back")
    # The lighthouse.
    r.sail(mm.LIGHT[0] + 4, mm.LIGHT[1] - 6)
    r.look("at the lighthouse")
    if r.switch:
        r.push("F")
        r.look("  fire: flicker")
        r.push("F")
        r.look("  fire: scanlines again")
    # The harbour's list, all four pages, both ways round.
    r.sail(*mm.START)
    r.push("F")
    r.look("the harbour: every room, A to Z")
    for k in range(mm.NROOMS):
        r.push("D")
        r.look(f"  down {k + 1}")
    r.push("U")
    r.look("  up from the first: the last page")
    r.push("L")
    # Every room not yet seen, from the harbour.
    for room in mm.AZ:
        if room in m.seen:
            continue
        r.sail(*mm.START)
        r.push("F")
        assert m.screen == mm.HARBOUR
        while mm.AZ[m.sel] != room:
            r.push("D")
        r.push("F")
    r.look(f"every room seen: {len(m.seen)} of {mm.NROOMS}")
    r.sail(*mm.WHIRL)
    r.push("F")
    r.look("the whirlpool with every room seen: any room")
    # The edges of the sea.
    r.sail(1, 1)
    r.push("L")
    r.push("U")
    r.look("the top left corner, pushed further")
    r.sail(93, 62)
    r.push("R")
    r.push("D")
    r.look("the bottom right corner, pushed further")
    r.push("X")
    r.look("RESET: a new voyage, nothing seen, the boat in the harbour")


if __name__ == "__main__":
    main()
