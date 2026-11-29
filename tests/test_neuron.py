"""Check the Dividing line room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_neuron.py

The room is driven with the joystick. After every nudge the cartridge's three
weights, its place in the round, its counts and its picture (points and line)
must equal sims/neuron_model.py's, number for number and dot for dot.

Covered: CLUMPS and SLOPE a nudge at a time until learned; the line placed by
hand with TILT and SLIDE, a push at a time and with the stick held; ICED by
AUTO, which is never learned; RESET; the text. Then the room's moment as
numbers, from the model. Every frame 262 lines, no read or write out of bounds.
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
import neuron_model as nm           # noqa: E402

ROWS = nm.H


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name, i=0):
        return self.lab.z(name, i)

    def word(self, name):
        v = self.z(name) | self.z(name, 1) << 8
        return v - 65536 if v & 0x8000 else v

    def nudges(self):
        h, l = self.z("ONUD", 1), self.z("ONUD")        # BCD
        return (h & 15) * 100 + (l >> 4) * 10 + (l & 15)

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def idle(self, limit=3000):
        """Run until the room waits for the player: no job, no text to draw."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("OJOB") == 0 and self.z("ODIRTY") == 0:
                return
        raise RuntimeError("the room never came to rest")

    def same(self, model, what, problems):
        got = (self.word("OW1"), self.word("OW2"), self.word("OC"))
        if got != (model.w1, model.w2, model.c):
            problems.append(f"{what}: weights {got}, the model's {(model.w1, model.w2, model.c)}")
        got = (self.z("OAT"), self.nudges(), self.z("OWRONG"), self.z("OBEST"), self.z("OLEARN"))
        want = (model.at, min(model.nudges, 999), model.wrong, model.best, int(model.learned))
        if got != want:
            problems.append(f"{what}: place, nudges, wrong, best, learned {got}, the model's {want}")
        got, want = self.lab.picture(ROWS), model.picture()
        if got != want:
            problems.append(f"{what}: picture has {len(got - want)} extra dots, {len(want - got)} missing")

    def check(self, model, what):
        problems = []
        self.idle()
        self.same(model, what, problems)
        self.results.append((not problems, what + ("; BUT " + "; ".join(problems) if problems else "")))

    def stepped(self, model, what):
        """Nudge by fire until it has learned, checking after every one."""
        problems = []
        self.idle()
        self.same(model, "at the start", problems)
        while not model.learned and model.nudges < 60:
            self.press(fire=True)
            self.idle()
            model.step()
            self.same(model, f"after fire {model.nudges}", problems)
        self.results.append((not problems,
                             f"{what}: learned in {model.nudges} nudges, each equal to the model's in "
                             f"weights, counts and picture; the line ends as {model.w1}, {model.w2}, {model.c}"
                             + ("; BUT " + "; ".join(problems[:4]) if problems else "")))


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(5):
        lab.press("D")                      # the menu's sixth room
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 6 and lab.z("OROOM") == 0,
                      "the menu's sixth room opens Dividing line's help page"))
    r.press(fire=True)

    r.stepped(nm.Neuron("CLUMPS"), "CLUMPS")
    lines = [lab.text(row, make_font.G) for row in (56, 64, 72)]
    want = ["NUDGES   3  WRONG  0    ", "LEARNED     BEST   0    ", "< SET CLUMPS     > FIRE "]
    r.results.append((lines == want, "the text: " + " | ".join(lines)))

    r.press("U")                            # SET: SLOPE
    r.stepped(nm.Neuron("SLOPE"), "SLOPE")

    r.press("R")                            # TILT, three pushes up
    for _ in range(3):
        r.press("U")
        r.idle()
    r.check(nm.Neuron("SLOPE", 11, 0), "by hand: TILT 11 forgets what was learned and draws that line")
    r.press("R")                            # SLIDE, two pushes down
    for _ in range(2):
        r.press("D")
        r.idle()
    r.check(nm.Neuron("SLOPE", 11, -2), "by hand: SLIDE -2")
    line = lab.text(72, make_font.G)
    r.results.append((line == "< SLIDE       -2 > FIRE ", "the knob line: " + line))
    r.stepped(nm.Neuron("SLOPE", 11, -2), "SLOPE from that line")

    r.press("L")                            # TILT again, the stick held down
    for _ in range(90):
        lab.frame("D")
    r.idle()
    tilt = r.z("OTILT")
    turned = (11 - tilt) % 32
    r.results.append((turned >= 3, f"the stick held for 90 frames turns the line {turned} steps, to TILT {tilt}"))
    r.check(nm.Neuron("SLOPE", tilt, -2), f"and the line is TILT {tilt}'s")

    r.press("L"); r.press("U")              # SET: ICED
    r.press("L"); r.press("U")              # AUTO: it nudges by itself
    lab.frames(1500)
    r.press("D")                            # AUTO off: it finishes the nudge it is on
    r.idle()
    k = r.nudges()
    model = nm.Neuron("ICED", tilt, -2)
    for _ in range(k):
        model.step()
    r.check(model, f"ICED by AUTO: after {k} nudges it has not learned, and the best was {model.best} wrong of 32")
    r.results.append((k >= 40 and not r.z("OLEARN") and r.z("OBEST") >= 8,
                      f"{k} nudges in 1,500 frames: about {k * 60 / 1500:.1f} a second"))

    r.press(reset=True)
    r.check(nm.Neuron("ICED", tilt, -2), "RESET: the line as the knobs have it, nothing learned")

    r.results += nm.checks()                # the moment, from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
