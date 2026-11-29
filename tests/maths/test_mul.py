"""Test the multiply routines in src/maths/mul.inc against the spec, and
count their cycles exactly.

    python3 tests/maths/test_mul.py

Builds tests/maths/harness.asm, then calls each routine in B3/S23's
cycle-exact 6507 (game-of-life/shared/tools/vcs.py, or $B3S23_TOOLS) for
every b and a few hundred w, including every edge case, and compares each
24-bit product with Python's exact one.
"""
import os, random, subprocess, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(os.path.dirname(HERE))
TOOLS = os.environ.get("B3S23_TOOLS") or os.path.join(ROOT, "..", "game-of-life", "shared", "tools")
sys.path.insert(0, TOOLS)
import vcs  # noqa: E402


def build():
    out = tempfile.mkdtemp()
    subprocess.run([sys.executable, os.path.join(ROOT, "src", "maths", "squares.py"),
                    os.path.join(out, "squares.inc")], check=True)
    subprocess.run([sys.executable, os.path.join(ROOT, "sims", "nn_model.py"), "tables",
                    os.path.join(out, "nn_tables.inc")], check=True, capture_output=True)
    dasm_inc = os.path.join(os.path.dirname(os.path.dirname(os.path.realpath(
        subprocess.run(["which", "dasm"], capture_output=True, text=True).stdout.strip()))),
        "machines", "atari2600")
    rom, sym = os.path.join(out, "harness.bin"), os.path.join(out, "harness.sym")
    r = subprocess.run(["dasm", os.path.join(HERE, "harness.asm"), "-I" + dasm_inc, "-I" + out,
                        "-I" + os.path.join(ROOT, "src", "maths"), "-f3", "-v0", "-o" + rom, "-s" + sym],
                       capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout + r.stderr)
    return open(rom, "rb").read(), vcs.symbols(sym)


def call(m, sym, routine):
    """Run one routine from a JSR to its RTS. -> cycles, JSR and RTS included."""
    ret = sym["Halt"] - 1
    m.push(ret >> 8)
    m.push(ret & 0xFF)
    m.pc = sym[routine]
    start = m.clk - 6               # the JSR that would have called it
    while m.pc != sym["Halt"]:
        m.step()
    return m.clk - start


def main():
    rom, sym = build()
    m = vcs.Machine(rom)
    for _ in range(100):            # through Reset and Init
        m.step()
    z = lambda name: sym[name] & 0x7F

    q = random.Random(2600)
    edge = [0, 1, -1, 2, -2, 127, 128, -128, -129, 255, 256, -255, -256, 257,
            32767, -32768, -32767, 0x00FF, 0x7F00, -0x7F00, 0x5555, -0x5556]
    ws = edge + [q.randrange(-32768, 32768) for _ in range(200)]
    cases = {"MulSA": range(256), "MulQS": range(256), "MulSSigned": range(-128, 128)}
    ok = True
    for routine, bs in cases.items():
        cyc, bad, n = [], [], 0
        for w in ws:
            for b in bs:
                m.ram[z("mw")] = w & 0xFF
                m.ram[z("mw") + 1] = (w >> 8) & 0xFF
                m.ram[z("mb")] = b & 0xFF
                cyc.append(call(m, sym, routine))
                got = m.ram[z("r0")] | m.ram[z("r1")] << 8 | m.ram[z("r2")] << 16
                want = (w * b) & 0xFFFFFF
                kept = (m.ram[z("mw")] | m.ram[z("mw") + 1] << 8, m.ram[z("mb")])
                if got != want or kept != (w & 0xFFFF, b & 0xFF):
                    bad.append((w, b, hex(got), hex(want)))
                n += 1
        cyc.sort()
        status = "PASS" if not bad else f"FAIL {len(bad)}, first {bad[:3]}"
        print(f"{routine:<11} {n:>6} products {status}. Cycles, JSR and RTS included: "
              f"least {cyc[0]}, median {cyc[len(cyc) // 2]}, mean {sum(cyc) / len(cyc):.1f}, most {cyc[-1]}")
        ok &= not bad
    sys.exit(0 if ok else 1)


if __name__ == "__main__":
    main()
