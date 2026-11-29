"""Run the lab's ROM in the cycle-exact 6507 (tools/vcs/vcs.py) and report
every frame that is not 262 lines, timer overruns with the code that was
running, and bad reads and writes.

    python3 tools/run_lab.py [FRAMES] [press...]

A press is BUTTON@FRAME, e.g. fire@60. Buttons: fire, select, reset, up, down, left, right.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, "vcs"))
import vcs  # noqa: E402

ROOT = os.path.dirname(HERE)


def main():
    frames = int(sys.argv[1]) if len(sys.argv) > 1 else 600
    presses = {}
    for p in sys.argv[2:]:
        b, f = p.split("@")
        presses.setdefault(int(f), []).append(b)
    rom = open(os.path.join(ROOT, "build", "hands-on-ai-lab.bin"), "rb").read()
    sym = vcs.symbols(os.path.join(ROOT, "build", "hands-on-ai-lab.sym"))
    names = sorted((v, k) for k, v in sym.items() if v >= 0xF000)
    def where(pc):
        best = None
        for v, k in names:
            if v <= pc:
                best = (k, pc - v)
        return f"${pc:04X} ({best[0]}+{best[1]})" if best else f"${pc:04X}"
    run = vcs.Run(rom, sym)
    m = run.m
    # The profiler: the longest each routine took, from its first instruction
    # to its return (the stack pointer back above where it started).
    # Slices share addresses, so a routine below $F800 is known by its address and slice.
    SLICE_OF = {"Menu": 0, "Iced": 2, "Net": 2, "Cell": 2, "Help": 2, "Chaos": 3, "Dot": 3, "ClearStep": 3, "Km": 4, "F": 6}
    watch = {}
    for n in ("IcedUnit", "IcedText", "HelpLine", "MenuLine", "NetHid", "NetOut",
              "NetUpdHid", "NetUpdOut", "CellDone", "DrawStr", "DrawCell",
              "ChaosText", "ChaosFrame", "Dot", "ClearStep", "Plot", "ClearCol", "SetCursor",
              "HelpStep", "KmUnit", "KmText", "KmInput",
              "FLook", "FSteer", "FCount", "FlockMake", "FlockText", "FlockFrame"):
        if n in sym:
            sl = None if sym[n] >= 0xF800 else next(v for k, v in SLICE_OF.items() if n.startswith(k))
            watch[(sym[n], sl)] = n
    longest, open_ = {}, []
    step = m.step
    import collections
    trail = collections.deque(maxlen=40)
    def profiled_step():
        trail.append((m.pc, m.sp, m.a, m.x, m.y))
        key = (m.pc, None if m.pc >= 0xF800 else (None if m.e3bank is not None else m.e3slice))
        if key in watch:
            name = watch[key]
            if name == "IcedUnit":                    # by the kind of unit it runs
                name = f"IcedUnit kind {m.ram[sym['kk'] & 0x7F]}"
            if name == "KmUnit":                      # by its job
                name = f"KmUnit job {m.x}"
            open_.append((name, m.clk, m.sp))
        step()
        while open_ and m.sp > open_[-1][2]:
            name, start, _ = open_.pop()
            longest[name] = max(longest.get(name, 0), m.clk - start)
    m.step = profiled_step
    held = {}
    odd = 0
    for f in range(frames):
        for b in presses.get(f, []):
            held[b] = f + 8
        on = [b for b, until in held.items() if until > f]
        stick = "".join(k for x, k in (("up", "U"), ("down", "D"), ("left", "L"), ("right", "R")) if x in on)
        n_over = len(m.timer_overruns)
        try:
            lines = run.frame(stick=stick, fire="fire" in on, select="select" in on, reset="reset" in on)
        except vcs.Stop as e:
            print(f"STOPPED in frame {f}: {e}. The last instructions:")
            for pc, sp, a, x, y in trail:
                print(f"  {where(pc):<28} sp {sp:02X}  a {a:02X} x {x:02X} y {y:02X}  slice {m.e3slice} bank {m.e3bank}")
            return
        if lines != 262:
            odd += 1
            if odd <= 15:
                print(f"frame {f}: {lines} lines")
        for pc, line in m.timer_overruns[n_over:]:
            if odd <= 15:
                print(f"  frame {f}: timer ran out, first read at {where(pc)} on line {line}")
    print(f"{frames} frames, {odd} not 262 lines. Bad reads: {len(m.bad_reads)}, bad writes: {len(m.bad_writes)}")
    for pc, a in m.bad_reads[:5]:
        print(f"  bad read of ${a:04X} at {where(pc)}")
    for pc, a, v in m.bad_writes[:5]:
        print(f"  bad write of ${v:02X} to ${a:04X} at {where(pc)}")
    print("longest, in cycles (a timer tick is 64):")
    for name, c in sorted(longest.items(), key=lambda x: -x[1]):
        print(f"  {name:<10} {c:>6}  {c / 64:5.1f} ticks")
    z = sym["ROOMZP"] & 0x7F
    print("the room's variables:", " ".join(f"{b:02X}" for b in m.ram[z:z + 48]), " lowest sp:", hex(m.sp_low))


if __name__ == "__main__":
    main()
