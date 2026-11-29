"""Train the network on the 6507 and in sims/nn_model.py side by side, and
check they agree on every weight and every output, after every step.

    python3 tests/maths/test_net.py           the checks, about a minute
    python3 tests/maths/test_net.py --full    also one whole run to "sure", on the 6507

Uses the kit's harness builder and its cycle-exact 6507.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(ROOT, "kit", "tools"))
sys.path.insert(0, os.path.join(ROOT, "sims"))
import vcs                          # noqa: E402
import harness                      # noqa: E402
from harness import call            # noqa: E402
import nn_model as nn               # noqa: E402


def build():
    """tests/maths/harness.asm: the kit's multiply and this cartridge's network."""
    return harness.build(os.path.join(HERE, "harness.asm"),
                         include=[os.path.join(ROOT, "kit", "src"), os.path.join(ROOT, "src", "maths")],
                         make={"squares.inc": "make_squares.py"},
                         generated=[("nn_tables.inc", [sys.executable, os.path.join(ROOT, "sims", "nn_model.py"), "tables"])])


class Board:
    def __init__(self):
        rom, self.sym = build()
        self.rom = rom
        self.m = vcs.Machine(rom)
        for _ in range(100):
            self.m.step()

    def z(self, name, i=0):
        return (self.sym[name] & 0x7F) + i

    def poke(self, name, v, i=0):
        self.m.ram[self.z(name, i)] = v & 0xFF

    def peek(self, name, i=0):
        return self.m.ram[self.z(name, i)]

    def weights(self):
        n = self.peek("w2base") + self.peek("n2")
        out = []
        for i in range(n):
            w = self.peek("WL", i) | self.peek("WH", i) << 8
            out.append(w - 65536 if w & 0x8000 else w)
        return out

    def init(self, hidden, seed, shift):
        self.poke("rngL", seed)
        self.poke("rngH", seed >> 8)
        self.poke("nh", hidden)
        self.poke("nshift", shift)
        return call(self.m, self.sym, "NetInit")

    def train(self, x, t):
        self.poke("XB", x[0])
        self.poke("XB", x[1], 1)
        self.poke("tt", t)
        cyc = call(self.m, self.sym, "Train")
        return self.peek("outp"), cyc


def compare(board, hidden, seed, shift, steps):
    """-> (first step where they differ or None, cycles of each Train)."""
    board.init(hidden, seed, shift)
    net = nn.Net(2, hidden, seed, shift)
    if board.weights() != net.weights():
        return 0, []
    cycles = []
    for i in range(steps):
        x, t = nn.XOR[i % 4]
        o6507, cyc = board.train(x, t)
        cycles.append(cyc)
        o = net.train(x, t)
        if o6507 != o or board.weights() != net.weights():
            return i + 1, cycles
    return None, cycles


def main():
    board = Board()
    ok = True
    print("hidden rate  seeds  steps each  agree   Train cycles: least / mean / most")
    for hidden in (0, 1, 2, 3, 4):
        for shift in (0, 2, 3, 4):
            seeds = nn.SEEDS[:3]
            cyc_all, bad = [], []
            for seed in seeds:
                where, cycles = compare(board, hidden, seed, shift, 400)
                cyc_all += cycles
                if where is not None:
                    bad.append((seed, where))
            ok &= not bad
            mark = "yes" if not bad else f"NO, seed and step: {bad}"
            print(f"{hidden:>6} {1 << shift:>4}  {len(seeds):>5}  {400:>10}  {mark:<6}  "
                  f"{min(cyc_all):>6} / {sum(cyc_all) / len(cyc_all):>7.0f} / {max(cyc_all):>6}")

    # Control: one wrong byte in the squashing table must make them disagree.
    sig = board.sym["Sig"] - 0xF000
    rom = bytearray(board.rom)
    rom[sig + 140] ^= 0x04
    broken = Board.__new__(Board)
    broken.sym, broken.rom = board.sym, bytes(rom)
    broken.m = vcs.Machine(bytes(rom))
    for _ in range(100):
        broken.m.step()
    where, _ = compare(broken, 2, nn.SEEDS[0], 3, 400)
    if where is None:
        print("CONTROL FAILED: a broken table still agreed, so agreement proves nothing")
        ok = False
    else:
        print(f"control: one wrong table byte, they disagree from step {where}, as they should")

    if "--full" in sys.argv:
        seed, hidden, shift = nn.SEEDS[0], 2, 3
        board.init(hidden, seed, shift)
        for ep in range(1, 3001):
            for x, t in nn.XOR:
                board.train(x, t)
            outs = []
            for x, t in nn.XOR:
                board.poke("XB", x[0]); board.poke("XB", x[1], 1)
                call(board.m, board.sym, "Forward")
                outs.append((board.peek("outp"), t))
            if all(nn.sure(o, t) for o, t in outs):
                break
        print(f"whole run on the 6507, hidden 2, rate 8: sure after {ep} epochs. Outputs for the four drinks: "
              f"{[o for o, _ in outs]}, targets {[t for _, t in outs]}. Python model: {nn.learn(hidden, seed, shift)[1]} epochs")
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
