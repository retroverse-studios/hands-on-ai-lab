"""Check the Decision tree room in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_tree.py

The room is driven with the joystick. After every question the cartridge's
count of questions and its picture (points and lines) must equal
sims/tree_model.py's, dot for dot; when the tree is built, so must the two
scores, RIGHT and FRESH.

Covered: CLUMPS; ICED told to stop and told to ask anyway; SLOPE at DEPTH 5
both ways; NOISY at DEPTH 1, and at DEPTH 5 with AUTO; RESET; the text.
Then the room's moment as numbers, from the model.
Every frame 262 lines, no read or write out of bounds.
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
import tree_model as tm             # noqa: E402

ROWS = tm.H                         # the tree's part of the picture


class Room:
    def __init__(self):
        self.lab = Lab()
        self.results = []

    def z(self, name):
        return self.lab.z(name)

    def press(self, stick="", fire=False, reset=False):
        self.lab.press(stick, fire, reset)

    def idle(self, limit=3000):
        """Run until the room waits for the player: no job, no text to draw."""
        for _ in range(limit):
            self.lab.frame()
            if self.z("TJOB") == 0 and self.z("TDIRTY") == 0:
                return
        raise RuntimeError("the room never came to rest")

    def same(self, model, what, problems):
        if self.z("TASKED") != model.asked:
            problems.append(f"{what}: asked {self.z('TASKED')}, the model {model.asked}")
        got, want = self.lab.picture(ROWS), model.picture()
        if got != want:
            problems.append(f"{what}: picture has {len(got - want)} extra dots, {len(want - got)} missing")

    def end(self, model, problems):
        if not self.z("TDONE"):
            problems.append("not finished when the model is")
        if (self.z("TRIGHT"), self.z("TNEW")) != (model.right, model.new):
            problems.append(f"RIGHT {self.z('TRIGHT')} FRESH {self.z('TNEW')}, "
                            f"the model's {model.right} and {model.new}")

    def stepped(self, name, depth, ask):
        """Ask each question by fire, checking after every one."""
        what = f"{name}, DEPTH {depth}, {'ask anyway' if ask else 'stop'}"
        model = tm.Tree(name, depth, ask)
        problems = []
        self.idle()
        self.same(model, "before any question", problems)
        while self.z("TWAIT") and model.asked < 40:
            self.press(fire=True)
            self.idle()
            model.step()
            self.same(model, f"after question {model.asked}", problems)
        model.run()
        self.end(model, problems)
        self.results.append((not problems,
                             f"{what}: {model.asked} questions, each equal to the model's in the picture; "
                             f"RIGHT {model.right}, FRESH {model.new}"
                             + ("; BUT " + "; ".join(problems[:4]) if problems else "")))
        return model


def main():
    r = Room()
    lab = r.lab
    lab.frames(30)
    for _ in range(4):
        lab.press("D")                      # the menu's fifth room: the first of its second page
    lab.press(fire=True)
    lab.frames(60)
    r.results.append((lab.z("room") == 5 and lab.z("TROOM") == 0,
                      "the menu's fifth room opens the Decision tree's help page"))
    r.press(fire=True)

    r.stepped("CLUMPS", 3, False)
    r.press("U"); r.press("U")              # SET: ICED
    r.stepped("ICED", 3, False)
    r.press("R"); r.press("R"); r.press("U")    # STUCK: ask anyway
    r.stepped("ICED", 3, True)
    r.press("L"); r.press("L"); r.press("D")    # SET: SLOPE
    r.press("R"); r.press("U"); r.press("U")    # DEPTH 5
    r.stepped("SLOPE", 5, True)
    r.press("R"); r.press("D")              # STUCK: stop
    r.stepped("SLOPE", 5, False)
    r.press("L"); r.press("L"); r.press("U"); r.press("U")  # SET: NOISY
    r.press("R")
    for _ in range(4):
        r.press("D")                        # DEPTH 1
    r.stepped("NOISY", 1, False)

    for _ in range(4):
        r.press("U")                        # DEPTH 5
    r.press("R"); r.press("U")              # ask anyway
    r.press("R"); r.press("U")              # AUTO: it asks by itself
    for _ in range(6000):
        lab.frame()
        if r.z("TDONE"):
            break
    r.idle()
    model = tm.Tree("NOISY", 5, True).run()
    problems = []
    r.same(model, "at the end", problems)
    r.end(model, problems)
    r.results.append((not problems, f"NOISY, DEPTH 5, ask anyway, by AUTO: {model.asked} questions, "
                                    f"RIGHT {model.right}, FRESH {model.new}"
                                    + ("; BUT " + "; ".join(problems) if problems else "")))

    lines = [lab.text(row, make_font.G) for row in (56, 64, 72)]
    want = [f"ASKED {model.asked:2d}    NO MORE     ",
            f"RIGHT {model.right:2d}/32 FRESH {model.new:2d}/32 ",
            "< AUTO       YES > FIRE "]
    r.results.append((lines == want, "the text: " + " | ".join(lines)))

    r.press("D")                            # AUTO off, then RESET
    r.press(reset=True)
    r.idle()
    model = tm.Tree("NOISY", 5, True)
    problems = []
    r.same(model, "after RESET", problems)
    r.results.append((not problems and r.z("TWAIT") == 1 and r.z("TDONE") == 0,
                      "RESET: the points alone, and the first question waiting"
                      + ("; BUT " + "; ".join(problems) if problems else "")))

    r.results += tm.checks()                # the moment, from the model
    lab.finish(r.results)
    labtest.report(r.results)


if __name__ == "__main__":
    main()
