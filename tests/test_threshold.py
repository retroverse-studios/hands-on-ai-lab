"""Check the Threshold dial room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_threshold.py

The room is driven with the joystick. Its counts for every threshold, kept
in the cartridge's RAM, must be sims/threshold_model.py's, and so must the
presets it works out, the picture (the bars, the pins, the dotted line) and
every number it shows: the toy's 96.5% at 64, 95.0% for flagging nothing,
$2,105 at the cheapest, 42.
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
import threshold_model as tm        # noqa: E402

TJ_IDLE = 3
LABELS = {(x, y) for x in range(8) for y in list(range(0, 5)) + list(range(10, 15))}


def views(t):
    s = tm.stats(t)
    none = tm.stats(100)
    pct = lambda r: f"{r // 10:3d}.{r % 10}%"
    return ["CAUGHT  " + f"{s['tp']:2d}" + " OF 50 SHIP " + f"{50 - s['tp']:2d}",
            "ALARMS  " + f"{s['fp']:4d}" + " OF 950 GOOD",
            "LINE A  " + f"{round(s['tp_a'] / 30 * 100 + 1e-9):3d}%" + " LINE B " + f"{s['tp_b'] * 5:3d}%",
            "COST $" + f"{s['cost']:<8d}" + "($400, $5)",
            "FLAG NONE:  " + pct(none["right"]) + " RIGHT"]


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def text(self, row):
        return self.lab.text(row, make_font.G)

    def settle(self, most=300):
        for _ in range(most):
            if self.z("TDJOB") == TJ_IDLE and not self.z("TDDIRTY"):
                return True
            self.lab.frame()
        return False

    def look(self, what):
        t = self.z("TDT")
        s = tm.stats(t)
        top = f"AT {t:3d}  {s['right'] // 10:3d}.{s['right'] % 10}% RIGHT"
        pic = {p for p in self.lab.picture(64) if p not in LABELS}
        want = {p for p in tm.picture(t) if p not in LABELS}
        v = self.z("TDVIEW")
        ok = self.text(64).rstrip() == top.rstrip() and self.text(72) == views(t)[v] and pic == want
        self.results.append((ok, f"{what}: {self.text(64).rstrip()!r} | {self.text(72)!r}"
                                 + ("" if pic == want else f"; BUT the picture: {len(pic - want)}, {len(want - pic)}")
                                 + ("" if self.text(72) == views(t)[v] else f"; BUT wanted {views(t)[v]!r}")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(19):
        lab.press("D")                      # the menu's twentieth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 20 and r.z("TDROOM") == 0, "the menu's twentieth room opens Threshold dial's help page"))
    r.results.append((r.text(0) == "     THRESHOLD DIAL     " and r.text(48) == "THE LINE. FIRE: PRESETS.",
                      "which it draws itself: " + r.text(0).strip() + " ... " + r.text(48).strip()))
    lab.press(fire=True)
    r.settle()
    ram = lab.m.e3ram[1]
    tb = tm.tables()
    ok = all(ram[t] | ram[256 + t] << 8 == sum(tm.GOOD[t:]) and ram[512 + t] == tm.stats(t)["tp"] and ram[768 + t] == tm.stats(t)["tp_a"]
             for t in range(101))
    r.results.append((ok, "its counts at all 101 thresholds are the model's"))
    r.results.append(((r.z("TDBEST"), r.z("TDALL"), r.z("TDCHEAP")) == (tm.best_accuracy(), 31, tm.cheapest()),
                      f"the presets it worked out: highest accuracy {r.z('TDBEST')}, every fault {r.z('TDALL')}, cheapest {r.z('TDCHEAP')}"))
    r.look("at 50")
    labels = r.text(0)[:1] == "A" and r.text(10)[:1] == "B"
    r.results.append((labels, "the labels by the pins"))
    names = ("highest accuracy", "catch every fault", "cheapest", "flag nothing")
    for k in range(4):
        lab.press(fire=True)
        r.settle()
        r.look(f"fire: {names[k]}")
    for v in range(1, 5):
        lab.press("D")
        r.settle()
        r.look(f"down: view {v}")
    lab.press(fire=True)                    # 64 again
    r.settle()
    for v in range(5):
        lab.press("D")
        r.settle()
        r.look(f"at 64, view {(v + 1) % 5}")
    for _ in range(12):
        lab.frame("L")
    lab.frames(4)
    r.settle()
    r.look("the stick left, held: down in steps")
    lab.press(reset=True)
    r.settle(400)
    r.look("RESET: at 50")
    r.results += tm.checks()
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
