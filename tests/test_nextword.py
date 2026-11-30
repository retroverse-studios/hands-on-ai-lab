"""Check the Next word room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_nextword.py

The room is driven with the joystick, beside sims/nextword_model.py driven
the same way. After every push, once the room's work is done, the sentence,
the chart (labels, percents, the mark on the pick and every dot of the
bars), the status and knob lines, and the word picked must be the model's:
the toy's Canberra, then Sydney, among them.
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
import nextword_model as nm         # noqa: E402

NJ_IDLE = 5
ROW0 = 32


def pct_text(pc, some):
    return " <1%" if pc == 0 and some else f"{pc:3d}%"


def want(m):
    """What the model says the screen shows: the text lines and the bars' dots."""
    lines = (m.sentence() + [""] * nm.LINES)[:nm.LINES]
    text = {8 * i: ln.ljust(24) for i, ln in enumerate(lines)}
    rows = nm.chart(m.tab(), m.heat)
    mark = m.marker()
    labels, bars = {}, set()
    for r in range(nm.ROWS):
        y = ROW0 + 8 * r
        if r < len(rows):
            lab, pc, dots, some = rows[r]
            labels[y] = (">" if mark == r else " ") + lab.ljust(10) + " ", pct_text(pc, some)
            bars |= {(48 + x, y + j) for x in range(dots) for j in range(5)}
        else:
            labels[y] = " " * 12, "    "
    text[64] = m.status()
    text[72] = m.knob()
    return text, labels, bars


class Room:
    def __init__(self):
        self.lab = Lab()
        self.m = nm.Room()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=600):
        for _ in range(most):
            if self.z("NXJOB") == NJ_IDLE:
                return True
            self.lab.frame()
        return False

    def push(self, what):
        """One push on both: U, D, L, R, F(ire) or X (RESET)."""
        m = self.m
        if what == "F":
            self.lab.press(fire=True)
            m.sample()
        elif what == "X":
            self.lab.press(reset=True)
            m.reset()
        else:
            self.lab.press(what)
            if what == "D":
                m.choose((m.p + 1) % 5)
            elif what == "U":
                m.choose((m.p - 1) % 5)
            elif what == "R":
                m.heat = min(3, m.heat + 1)
            elif what == "L":
                m.heat = max(0, m.heat - 1)
        self.settle()

    def look(self, what):
        text, labels, bars = want(self.m)
        bad = [f"row {y}: {self.text(y)!r}, not {t!r}" for y, t in text.items() if self.text(y) != t]
        for y, (lab, pc) in labels.items():
            got = self.text(y)
            if got[:12] != lab or got[20:] != pc:
                bad.append(f"row {y}: {got[:12]!r} {got[20:]!r}, not {lab!r} {pc!r}")
        pic = {(x, y) for (x, y) in self.lab.picture(64) if 48 <= x < 80 and y >= ROW0}
        if pic != bars:
            bad.append(f"bars: {len(pic - bars)} extra dots, {len(bars - pic)} missing")
        if self.z("NXP") != self.m.p or self.z("NXHEAT") != self.m.heat:
            bad.append(f"prompt {self.z('NXP')}, HEAT {self.z('NXHEAT')}")
        self.results.append((not bad, f"{what}: " + " / ".join(self.text(y).strip() for y in (0, 8, 16, 24) if self.text(y).strip())
                             + " | " + self.text(64).strip() + ("" if not bad else " -- " + "; ".join(bad[:3]))))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(21):
        lab.press("D")                      # the menu's twenty-second room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 22 and r.z("NXROOM") == 0, "the menu's twenty-second room opens Next word's help page"))
    r.results.append((r.text(0) == "       NEXT WORD        " and r.text(48) == "UP, DOWN: ANOTHER PROMPT",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    lab.press(fire=True)
    r.settle()
    r.look("the capital of Australia, HEAT 1")
    r.push("F")
    r.look("fire: the moment's first half")
    r.push("F")
    r.look("fire again: the same prompt again")
    r.push("F")
    r.look("fire: the toy's second roll")
    r.results.append((r.m.words == ["SYDNEY."], "and it is Sydney, which sat at 24% all along"))
    r.push("R")
    r.look("right: HEAT 2, flatter")
    for _ in range(3):
        r.push("L")
    r.look("left three times: HEAT 0, only the favourite")
    r.push("L")
    r.look("left again: still HEAT 0")
    r.push("R")
    r.look("right: HEAT 0.5, sharper")
    r.push("R")
    for p in range(1, 5):
        r.push("D")
        r.look(f"down: prompt {p + 1}")
        for k in range(3):
            r.push("F")
            r.look(f"  roll {k + 1}")
    r.push("D")
    r.look("down from the last: the first again")
    r.push("U")
    r.look("up from the first: the last")
    for heat_push in ("R", "L", "L", "L"):
        r.push(heat_push)
        for p in range(5):
            r.push("D")
            for k in range(2):
                r.push("F")
            r.look(f"HEAT {nm.HEATS[r.m.heat]}, prompt {r.m.p + 1}, two rolls")
    r.push("X")
    r.look("RESET: every prompt's dice from the start")
    r.push("F")
    r.look("and Canberra again")
    r.results += nm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
