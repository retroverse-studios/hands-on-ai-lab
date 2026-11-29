"""Check the whole cartridge in the cycle-exact 6507 (tools/vcs/vcs.py).

    python3 tests/test_lab.py

1. Iced or hot, HIDDEN 2, RATE 8, start 1: driven with the joystick as a
   player would. After every frame in which no training step is half done,
   every weight equals sims/nn_model.py's after the same number of steps. It
   reaches SURE at the epoch the room's rule gives.
2. HIDDEN 0, RATE 16, start 1: one neuron. Never SURE, and RIGHT never 4/4.
3. Every setting: HIDDEN 0 to 4 at RATE 1 and 16, each trained for a while,
   with RESET and knob changes along the way.
4. Every frame of all three is 262 lines, with no read or write outside RAM
   and the chips, and the stack never reaches the variables.

docs/rooms/iced-or-hot.md lists what the room must reproduce.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "tools", "vcs"))
sys.path.insert(0, os.path.join(ROOT, "sims"))
import vcs        # noqa: E402
import nn_model as nn  # noqa: E402


class Lab:
    def __init__(self):
        self.rom = open(os.path.join(ROOT, "build", "hands-on-ai-lab.bin"), "rb").read()
        self.sym = vcs.symbols(os.path.join(ROOT, "build", "hands-on-ai-lab.sym"))
        self.run = vcs.Run(self.rom, self.sym)
        self.m = self.run.m
        self.bad_frames = []
        self.n = 0

    def z(self, name, i=0):
        return self.m.ram[((self.sym[name] & 0x7F) + i) & 0x7F]

    def rs(self, i):
        return self.z("rs", i)

    def frame(self, stick="", fire=False, reset=False):
        lines = self.run.frame(stick=stick, fire=fire, reset=reset)
        if lines != 262:
            self.bad_frames.append((self.n, lines))
        self.n += 1

    def press(self, stick="", fire=False, reset=False):
        """Hold for 3 frames, let go for 3: one push."""
        for _ in range(3):
            self.frame(stick, fire, reset)
        for _ in range(3):
            self.frame()

    def weights(self):
        n = self.z("w2base") + self.z("n2")
        out = []
        for i in range(n):
            w = self.z("WL", i) | self.z("WH", i) << 8
            out.append(w - 65536 if w & 0x8000 else w)
        return out

    def epochs(self):
        h, l = self.rs(3), self.rs(2)       # BCD
        return (h >> 4) * 1000 + (h & 15) * 100 + (l >> 4) * 10 + (l & 15)

    def into_room(self):
        for _ in range(30):
            self.frame()
        self.press(fire=True)               # the menu: Iced or hot
        for _ in range(30):
            self.frame()
        self.press(fire=True)               # the help page: into the room, paused


IST, IRUN, ISTEP, IJOB, ILAST = 0, 1, 4, 7, 14


def check_learns(results):
    lab = Lab()
    lab.into_room()
    lab.press("U")                          # HIDDEN 0 -> 1
    lab.press("U")                          # -> 2
    lab.press("R")                          # the RATE knob
    lab.press("D")                          # 16 -> 8
    hidden, shift, seed = lab.z("nh"), lab.z("nshift"), nn.SEEDS[0]
    ok = hidden == 2 and shift == 3
    results.append((ok, f"the knobs set by joystick: HIDDEN {hidden}, RATE {1 << shift}"))
    net = nn.Net(2, hidden, seed, shift)
    done = 0
    lab.press(fire=True)                    # run
    compared, first_bad = 0, None
    for _ in range(6000):
        lab.frame()
        if lab.rs(IJOB) == 1:
            continue                        # a step half done
        steps = lab.epochs() * 4 + lab.rs(ISTEP)
        while done < steps:
            x, t = nn.XOR[done % 4]
            net.train(x, t)
            done += 1
        compared += 1
        if first_bad is None and lab.weights() != net.weights():
            first_bad = steps
        if lab.rs(IRUN) == 2:
            break
    results.append((first_bad is None and compared > 100,
                     f"weights equal the model's at {compared} checks, up to step {done}"
                     + (f"; FIRST DIFFERENCE at step {first_bad}" if first_bad is not None else "")))
    model = nn.Net(2, hidden, seed, shift)
    want = None
    for ep in range(1, 3001):
        outs = [(model.train(x, t), t) for x, t in nn.XOR]
        if all(nn.sure(o, t) for o, t in outs):
            want = ep
            break
    got = lab.epochs() if lab.rs(IRUN) == 2 else None
    results.append((got == want, f"SURE after {got} epochs; the room's rule in the model says {want}"))
    return lab


def check_one_neuron(results):
    lab = Lab()
    lab.into_room()                         # HIDDEN 0, RATE 16, start 1 by default
    lab.press(fire=True)
    best = 0
    for _ in range(4000):
        lab.frame()
        best = max(best, lab.rs(ILAST))
    sure = lab.rs(IRUN) == 2
    results.append((not sure and best < 4,
                    f"one neuron, {lab.epochs()} epochs: SURE {'yes' if sure else 'never'}, best RIGHT {best}/4"))
    return lab


def check_every_setting(results):
    lab = Lab()
    lab.into_room()
    lab.press("R")                          # to RATE
    for _ in range(4):
        lab.press("D")                      # 16 -> 1
    lab.press("L")                          # back to HIDDEN
    seen = []
    for rate_presses in (0, 4):             # RATE 1, then 16
        lab.press("R")
        for _ in range(rate_presses):
            lab.press("U")
        lab.press("L")
        for hidden in range(5):
            if hidden:
                lab.press("U")
            lab.press(fire=True)            # run
            for _ in range(240):
                lab.frame()
            lab.press(fire=True)            # pause
            seen.append((lab.z("nh"), 1 << lab.z("nshift"), lab.epochs()))
        for _ in range(4):
            lab.press("D")                  # HIDDEN back to 0
        lab.press(reset=True)               # and the next start
    ok = [s[:2] for s in seen] == [(h, r) for r in (1, 16) for h in range(5)] and all(s[2] > 0 for s in seen)
    results.append((ok, "every setting trained: " + ", ".join(f"H{h} R{r} {e} epochs" for h, r, e in seen)))
    return lab


def main():
    results = []
    labs = [check_learns(results), check_one_neuron(results), check_every_setting(results)]
    for lab in labs:
        m = lab.m
        zp_end = lab.sym["ZPEND"]
        results.append((not lab.bad_frames, f"{lab.n} frames, all 262 lines"
                        + (f"; NOT: {lab.bad_frames[:5]}" if lab.bad_frames else "")))
        results.append((not m.bad_reads and not m.bad_writes,
                        f"reads and writes in bounds ({len(m.bad_reads)} bad reads, {len(m.bad_writes)} bad writes)"))
        results.append((m.sp_low + 1 >= zp_end,
                        f"the stack's lowest byte ${m.sp_low + 1:02X}, the variables end below ${zp_end:02X}"))
    ok = True
    for good, text in results:
        print(("  ok    " if good else "  FAIL  ") + text)
        ok &= good
    print("ALL PASS" if ok else "SOMETHING FAILED")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
