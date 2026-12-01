"""Tables for rooms 29 on, and their copies of src/rooms/room_base.tpl.

    python3 tools/make_more.py OUTDIR

Called by tools/make_tables.py too. Each room built on the template gets
NAME_base.inc (its help page, scheduler and text) and NAME_zp0.inc (their
variables), with the template's QQ and ZZ made its own prefixes.
"""
import os, sys
HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.dirname(HERE)
sys.path.insert(0, os.path.join(ROOT, "sims"))
import darts_model   # noqa: E402
import pegs_model    # noqa: E402
import walkers_model # noqa: E402
import wires_model   # noqa: E402
import drinks_model  # noqa: E402
import eliza_model   # noqa: E402
import animals_model # noqa: E402
import fake_model    # noqa: E402

# (file, labels' prefix, variables' prefix)
BASES = [("darts", "Dt", "DT"), ("pegs", "Pg", "PG"), ("walkers", "Rw", "RW"), ("wires", "Wb", "WB"), ("drinks", "Dk", "DK"), ("eliza", "El", "EZ"), ("animals", "Tq", "AQ"), ("fake", "Rf", "RF")]


def b(name, v):
    return f"{name} .byte " + ",".join(str(x) for x in v) + "\n"


def help_text(f, label, lines):
    f.write(f"{label}\n")
    for t in lines:
        f.write(f'        .byte "{t.ljust(24)}"\n')


def bases(out):
    tpl = open(os.path.join(ROOT, "src", "rooms", "room_base.tpl")).read()
    ztpl = open(os.path.join(ROOT, "src", "rooms", "room_base_zp.tpl")).read()
    for name, qq, zz in BASES:
        for src, dst in ((tpl, f"{name}_base.inc"), (ztpl, f"{name}_zp0.inc")):
            with open(os.path.join(out, dst), "w") as f:
                f.write("; made by tools/make_more.py from src/rooms/room_base.tpl. Do not edit.\n")
                f.write(src.replace("QQ", qq).replace("ZZ", zz))


def darts(out):
    m = darts_model
    with open(os.path.join(out, "darts_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/darts_model.py. Do not edit.\n")
        f.write(f"DT_SEED = ${m.SEED:04X}\nDT_T = {m.T}\n")
        f.write(b("DtSqLo ", [(u * u) & 255 for u in range(128)]))
        f.write(b("DtSqHi ", [(u * u) >> 8 for u in range(128)]))
        f.write(b("DtStopLo", [s & 255 for s in m.STOPS]))
        f.write(b("DtStopHi", [s >> 8 for s in m.STOPS]))
        f.write("DtPanel\n")
        for row in sorted(m.PANEL):
            f.write(f'        .byte "{m.PANEL[row]}"\n')
        help_text(f, "DtHelp", m.HELP)


def pegs(out):
    m = pegs_model
    with open(os.path.join(out, "pegs_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/pegs_model.py. Do not edit.\n")
        f.write(f"PG_SEED = ${m.SEED:04X}\nPG_LEAN0 = {m.LEAN0}\n")
        f.write(b("PgStopLo", [s & 255 for s in m.STOPS]))
        f.write(b("PgStopHi", [s >> 8 for s in m.STOPS]))
        line = f"{'':4} BALLS, RIGHT   IN 8"
        assert len(line) == 24 and line[18] == " "
        f.write(f'PgL64   .byte "{line}"\n')
        f.write(f'PgKnob  .byte "{m.KNOB.ljust(24)}"\n')
        help_text(f, "PgHelp", m.HELP)


def walkers(out):
    m = walkers_model
    with open(os.path.join(out, "walkers_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/walkers_model.py. Do not edit.\n")
        f.write(f"RW_SEED = ${m.SEED:04X}\n")
        f.write(b("RwStopLo", [s & 255 for s in m.STOPS]))
        f.write(b("RwStopHi", [s >> 8 for s in m.STOPS]))
        f.write(b("RwSqLo ", [(d * d) & 255 for d in range(64)]))
        f.write(b("RwSqHi ", [(d * d) >> 8 for d in range(64)]))
        l64, l72 = f"{'':3} STEPS: ABOUT {'':2} AWAY", f"SQUARE ROOT OF {'':3} IS {'':2}"
        assert len(l64) == 24 and len(l72) == 24
        f.write(f'RwL64   .byte "{l64}"\nRwL72   .byte "{l72}"\n')
        help_text(f, "RwHelp", m.HELP)


def wires(out):
    m = wires_model

    def planes(g):
        out = []
        for row in g:
            for want in ((m.H,), (m.T,), (m.C, m.H, m.T)):
                bits = [1 if s in want else 0 for s in row]
                out += [sum(bits[8 * k + i] << (7 - i) for i in range(8)) for k in range(3)]
        return out

    def glyph(code, r):
        def state(h, t, w):
            return m.H if h else m.T if t else m.C if w else m.E
        left = state(code >> 5 & 1, code >> 3 & 1, code >> 1 & 1)
        right = state(code >> 4 & 1, code >> 2 & 1, code & 1)
        return m.GLYPH[left][r] << 4 | m.GLYPH[right][r]

    with open(os.path.join(out, "wires_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/wires_model.py. Do not edit.\n")
        f.write(f"WB_SEED = ${m.SEED:04X}\nWB_SOUP = {m.SOUP}\n")
        f.write(b("WbKind ", [1 if k == "B" else 0 for _, k, _ in m.PRESETS]))
        f.write("WbTabLo .byte " + ",".join(f"<WbW{i if a else 0}" for i, (_, _, a) in enumerate(m.PRESETS)) + "\n")
        f.write("WbTabHi .byte " + ",".join(f">WbW{i if a else 0}" for i, (_, _, a) in enumerate(m.PRESETS)) + "\n")
        f.write("WbNames\n")
        for name, _, _ in m.PRESETS:
            f.write(f'        .byte "{name.ljust(24)}"\n')
        f.write(f'WbKnob  .byte "{m.KNOB.ljust(24)}"\n')
        f.write("; The picture's byte for a pair of cells: 64 r + code, the code heads,\n; tails and wire, left cell then right, two bits each.\n")
        f.write("WbGly\n")
        for r in range(4):
            v = [glyph(c, r) for c in range(64)]
            for j in range(0, 64, 16):
                f.write("        .byte " + ",".join(f"${x:02X}" for x in v[j:j + 16]) + "\n")
    with open(os.path.join(out, "wires_data.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/wires_model.py. Do not edit.\n")
        help_text(f, "WbHelp", m.HELP)
        f.write("; Each world: 16 rows of heads, tails and wire, 3 bytes each.\n")
        for i, (_, _, art) in enumerate(m.PRESETS):
            if art:
                f.write(b(f"WbW{i}   ", planes(m.parse(art))))


def drinks(out):
    m = drinks_model
    with open(os.path.join(out, "drinks_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/drinks_model.py. Do not edit.\n")
        f.write(f"DK_SEED = ${m.SEED:04X}\n")
        f.write(f'DkNames .byte "{m.NAMES}"\n')
        f.write("DkLabels\n")
        for r in range(4):
            f.write(f'        .byte "{m.labels_line(r).ljust(24)}"\n')
        l64 = "     I SAY YES. YOU?".ljust(24)
        l72 = "I   S   F   L   BIAS".ljust(24)
        f.write(f'DkL64   .byte "{l64}"\nDkL72   .byte "{l72}"\n')
        help_text(f, "DkHelp", m.HELP)


def eliza(out):
    m = eliza_model
    answers = [a for s in m.ANSWERS for a in s]
    pool = (m.STARTS + m.ENDINGS + [m.YOURS.get(e, e) for e in m.ENDINGS] + [a[0] for a in answers]
            + [a[1] for a in answers] + [a[3] for a in answers] + ["> ", " "])
    ids = {}
    k = 0
    for name, n in (("S_START", len(m.STARTS)), ("S_ENDING", len(m.ENDINGS)), ("S_YOURS", len(m.ENDINGS)),
                    ("S_FIRST", len(answers)), ("S_BEFORE", len(answers)), ("S_AFTER", len(answers)),
                    ("S_PROMPT", 1), ("S_SPACE", 1)):
        ids[name] = k
        k += n
    assert k == len(pool)
    with open(os.path.join(out, "eliza_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/eliza_model.py. Do not edit.\n")
        for name, v in ids.items():
            f.write(f"{name} = {v}\n")
        f.write(f"EZ_STARTS = {len(m.STARTS)}\nEZ_ENDINGS = {len(m.ENDINGS)}\n")
        at = [sum(len(s) for s in m.ANSWERS[:i]) for i in range(len(m.ANSWERS))]
        f.write(b("ElAnsAt", at))
        f.write(b("ElAnsN ", [len(s) for s in m.ANSWERS]))
        f.write(b("ElUses ", [1 if a[2] else 0 for a in answers]))
        f.write("; The strings: where each is, and how long.\n")
        f.write("ElStrLo .byte " + ",".join(f"<ElS{i}" for i in range(len(pool))) + "\n")
        f.write("ElStrHi .byte " + ",".join(f">ElS{i}" for i in range(len(pool))) + "\n")
        f.write(b("ElStrN ", [len(t) for t in pool]))
        for i, t in enumerate(pool):
            f.write(f'ElS{i}' + (f' .byte "{t}"' if t else "") + "\n")
        f.write(f'ElKnob  .byte "{m.KNOB.ljust(24)}"\n')
        help_text(f, "ElHelp", m.HELP)


def animals(out):
    m = animals_model
    MINE, GUESS, QUEST, PICKQ, COUNT, END = 0xF0, 0xF1, 0xF2, 0xF3, 0xF4, 0xFF
    pool = list(m.ANIMALS) + list(m.QUESTIONS)
    ids = {"S_ANIMAL": 0, "S_QUEST": len(m.ANIMALS)}

    def sid(t):
        if t not in pool:
            pool.append(t)
        return pool.index(t)
    knobs = {s: m.KNOBS[s] for s in m.KNOBS}
    lines = {2: {}, 3: {}, 5: {}}
    lines[2] = {0: [QUEST], 6: ["IS IT ", GUESS, "?"], 1: ["I GOT IT!"], 2: ["I GIVE UP."],
                3: ["WHAT TELLS ", MINE], 4: ["AND FOR ", MINE, ","], 5: ["NOW I KNOW IT."]}
    lines[3] = {2: ["WHAT WAS IT?"], 3: ["FROM ", GUESS, "?"], 4: ["THE ANSWER IS?"]}
    lines[5] = {2: ["   < ", MINE, " >"], 3: [PICKQ], 4: [PICKQ]}
    recipes, index = [], []
    for ds in range(7):
        st = 0 if ds == 6 else ds
        for ln in range(10):
            parts = []
            if ln == 0:
                parts = [m.TOP]
            elif ln in lines:
                parts = lines[ln].get(ds, [])
            elif ln == 8:
                parts = ["I KNOW ", COUNT, " ANIMALS"]
            elif ln == 9:
                parts = [knobs[st]]
            rec = [sid(p) if isinstance(p, str) else p for p in parts] + [END]
            if rec not in recipes:
                recipes.append(rec)
            index.append(recipes.index(rec))
    assert len(pool) < 0xF0
    with open(os.path.join(out, "animals_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/animals_model.py. Do not edit.\n")
        for k, v in ids.items():
            f.write(f"{k} = {v}\n")
        f.write(f"AQ_QS = {len(m.QUESTIONS)}\n")
        f.write("; Each screen's lines: recipe 10 s + line.\n")
        f.write("TqRecLo .byte " + ",".join(f"<TqRec{i}" for i in index) + "\n")
        f.write("TqRecHi .byte " + ",".join(f">TqRec{i}" for i in index) + "\n")
        for i, rec in enumerate(recipes):
            f.write(b(f"TqRec{i}", rec))
        f.write("TqStrLo .byte " + ",".join(f"<TqS{i}" for i in range(len(pool))) + "\n")
        f.write("TqStrHi .byte " + ",".join(f">TqS{i}" for i in range(len(pool))) + "\n")
        f.write(b("TqStrN ", [len(t) for t in pool]))
        for i, t in enumerate(pool):
            f.write(f'TqS{i}' + (f' .byte "{t}"' if t else "") + "\n")
    with open(os.path.join(out, "animals_data.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/animals_model.py. Do not edit.\n")
        help_text(f, "TqHelp", m.HELP)


def fake(out):
    m = fake_model
    with open(os.path.join(out, "fake_tables.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/fake_model.py. Do not edit.\n")
        f.write(f"RF_N = {len(m.TITLES)}\n")
        f.write("RfOffLo .byte " + ",".join(f"<RfT{i}" for i in range(len(m.TITLES))) + "\n")
        f.write("RfOffHi .byte " + ",".join(f">RfT{i}" for i in range(len(m.TITLES))) + "\n")
        f.write(b("RfLen  ", [len(t) for t, _ in m.TITLES]))
        f.write(b("RfFake ", [1 if fk else 0 for _, fk in m.TITLES]))
        for i, (t, _) in enumerate(m.TITLES):
            f.write(f'RfT{i} .byte "{t}"\n')
        f.write(b("RfM29Lo", [(29 * a) & 255 for a in range(m.N)]))
        f.write(b("RfM29Hi", [(29 * a) >> 8 for a in range(m.N)]))
        l0 = "TITLE   : REAL OR FAKE?".ljust(24)
        l4 = "YOU:       MACHINE:".ljust(24)
        l8 = "YOU   /    MACHINE   /".ljust(24)
        f.write(f'RfL0    .byte "{l0}"\nRfL4    .byte "{l4}"\nRfL8    .byte "{l8}"\n')
        f.write(f'RfKnobs .byte "{m.KNOBS[m.SHOW].ljust(24)}{m.KNOBS[m.REVEAL].ljust(24)}"\n')
        f.write(f'RfWas   .byte "{m.SAID[False].ljust(24)}{m.SAID[True].ljust(24)}"\n')
    with open(os.path.join(out, "fake_data.inc"), "w") as f:
        f.write("; made by tools/make_more.py from sims/fake_model.py. Do not edit.\n")
        f.write("; The judge: a signed byte for each pair of classes, 29 a + b.\n")
        flat = [w & 255 for row in m.W for w in row]
        f.write("RfW\n")
        for j in range(0, len(flat), 29):
            f.write("        .byte " + ",".join(str(x) for x in flat[j:j + 29]) + "\n")
        help_text(f, "RfHelp", m.HELP)


def main(out):
    bases(out)
    fake(out)
    animals(out)
    eliza(out)
    drinks(out)
    darts(out)
    pegs(out)
    walkers(out)
    wires(out)


if __name__ == "__main__":
    main(sys.argv[1])
