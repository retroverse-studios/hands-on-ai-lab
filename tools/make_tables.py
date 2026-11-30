"""Write this cartridge's generated tables as dasm source. The kit makes the
font, the dither and the multiply's tables.

    python3 tools/make_tables.py OUT_DIR

chaos_tables.inc  DefX, DefY: the Chaos game's starting corners for 3, 4 and
            5 corners, one after another, from sims/chaos_model.py.
kmeans_tables.inc  the K-Means Stepper's five sets of 60 points and its starting centres,
            from sims/kmeans_model.py.
tree_tables.inc  the Decision tree's four sets of points, from sims/tree_model.py.
datasaurus_*.inc  Datasaurus's thirteen sets, three a slice, their addresses and their names.
bestfit_tables.inc  Best fit's eighteen points.
nearly_*.inc  Nearly English's letter tables, over fourteen slices, and where each order's start.
gpt_*.inc     Tiny GPT's weights, in sign-and-size bytes, laid out for its slices; its squares and e^-x.
life_tables.inc  Life's seeds and their names, from sims/life_model.py.
neuron_tables.inc  the same four sets for Dividing line, and TILT's 32 directions.
starts.inc  StartLo, StartHi: the 16 starts' seeds, the same as
            sims/nn_model.py's SEEDS[0:16], so start 3 is the same network
            on the console and in the model.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sims"))
import nn_model  # noqa: E402
import chaos_model  # noqa: E402
import kmeans_model  # noqa: E402
import tree_model  # noqa: E402
import neuron_model  # noqa: E402
import life_model  # noqa: E402
import datasaurus_model  # noqa: E402
import bestfit_model  # noqa: E402
import nearly_model  # noqa: E402
import gpt_model     # noqa: E402
import route_model   # noqa: E402
import hexapawn_model  # noqa: E402
import maze_model    # noqa: E402
import hopfield_model  # noqa: E402


def main(out):
    with open(os.path.join(out, "chaos_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/chaos_model.py. Do not edit.\n")
        pts = [p for n in (3, 4, 5) for p in chaos_model.default_corners(n)]
        f.write("DefX    .byte " + ",".join(str(x) for x, _ in pts) + "\n")
        f.write("DefY    .byte " + ",".join(str(y) for _, y in pts) + "\n")
    km = kmeans_model
    with open(os.path.join(out, "kmeans_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/kmeans_model.py. Do not edit.\n")
        f.write("; A slice of its own: the room copies a set to RAM through FarRd.\n")
        f.write("; Each set: its 60 points' places across, then down, in the model's units.\n")
        for i, name in enumerate(km.SETS):
            pts = km.POINTSETS[name]
            assert len(pts) == 60
            f.write(f"KdSet{i}                  ; {name}\n")
            for vals in ([p[0] for p in pts], [p[1] for p in pts]):
                for k in range(0, 60, 15):
                    f.write("        .byte " + ",".join(str(v) for v in vals[k:k + 15]) + "\n")
        f.write("; The starting centres: for K 2, 3, 4, 5, starts A, B, C, K centres each.\n")
        cents = [c for k in (2, 3, 4, 5) for s_ in "ABC" for c in km.START[k][s_]]
        f.write("KdStX   .byte " + ",".join(str(c[0]) for c in cents) + "\n")
        f.write("KdStY   .byte " + ",".join(str(c[1]) for c in cents) + "\n")
    tm = tree_model
    with open(os.path.join(out, "tree_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/tree_model.py. Do not edit.\n")
        f.write("; For each set: 32 columns, 32 rows, then the same for the 32 fresh points.\n")
        f.write("; Columns and rows are even: bit 0 of a column byte is the point's kind.\n")
        f.write("TrSetLo .byte " + ",".join(f"<TrSet{i}" for i in range(len(tm.SETS))) + "\n")
        f.write("TrSetHi .byte " + ",".join(f">TrSet{i}" for i in range(len(tm.SETS))) + "\n")
        for i, name in enumerate(tm.SETS):
            f.write(f"TrSet{i}                  ; {name}\n")
            for pts in (tm.TRAIN[name], tm.FRESH[name]):
                assert all(p[0] % 2 == 0 and p[1] % 2 == 0 and p[2] in (0, 1) for p in pts)
                f.write("        .byte " + ",".join(str(p[0] | p[2]) for p in pts) + "\n")
                f.write("        .byte " + ",".join(str(p[1]) for p in pts) + "\n")
    nm = neuron_model
    with open(os.path.join(out, "neuron_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/neuron_model.py and tree_model.py. Do not edit.\n")
        f.write("; For each set: 32 columns, then 32 rows. Bit 0 of a column byte is the point's kind.\n")
        f.write("NeSetLo .byte " + ",".join(f"<NeSet{i}" for i in range(len(nm.SETS))) + "\n")
        f.write("NeSetHi .byte " + ",".join(f">NeSet{i}" for i in range(len(nm.SETS))) + "\n")
        for i, name in enumerate(nm.SETS):
            pts = tm.TRAIN[name]
            f.write(f"NeSet{i}                  ; {name}\n")
            f.write("        .byte " + ",".join(str(p[0] | p[2]) for p in pts) + "\n")
            f.write("        .byte " + ",".join(str(p[1]) for p in pts) + "\n")
        f.write("; The 32 directions of TILT, as the column's weight and the row's. Signed.\n")
        f.write("NeDirX  .byte " + ",".join(str(d[0] & 255) for d in nm.DIRS) + "\n")
        f.write("NeDirY  .byte " + ",".join(str(d[1] & 255) for d in nm.DIRS) + "\n")
    lm = life_model
    with open(os.path.join(out, "life_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/life_model.py. Do not edit.\n")
        f.write(f"L_SEEDS = {len(lm.SEEDS)}\n")
        f.write(f"L_SOUP_N = {lm.NAMES.index('SOUP')}\n")
        f.write(f"L_SOUP_SEED = ${lm.SOUP_SEED:04X}\n")
        lists = [f"LfPat{i}" if cells else "LfNone" for i, (_, cells) in enumerate(lm.SEEDS)]
        f.write("LfPatLo .byte " + ",".join("<" + n for n in lists) + "\n")
        f.write("LfPatHi .byte " + ",".join(">" + n for n in lists) + "\n")
        f.write("LfNameLo .byte " + ",".join(f"<(LfNames+{12 * i})" for i in range(len(lm.SEEDS))) + "\n")
        f.write("LfNameHi .byte " + ",".join(f">(LfNames+{12 * i})" for i in range(len(lm.SEEDS))) + "\n")
        f.write("LfNames\n")
        for name in lm.NAMES:
            assert len(name) <= 12
            f.write(f'        .byte "{name:12s}"\n')
        f.write("; A seed's cells: column, row, and $FF to end.\n")
        for i, (name, cells) in enumerate(lm.SEEDS):
            if cells:
                assert len(cells) < 127 and all(0 <= x < lm.W and 0 <= y < lm.H for x, y in cells)
                f.write(f"LfPat{i}                  ; {name}\n")
                for k in range(0, len(cells), 8):
                    f.write("        .byte " + ",".join(f"{x},{y}" for x, y in cells[k:k + 8]) + "\n")
                f.write("        .byte $FF\n")
        f.write("LfNone  .byte $FF\n")
    dm = datasaurus_model
    per = 3                                 # sets a slice: 568 bytes each
    for k in range((len(dm.SETS) + per - 1) // per):
        with open(os.path.join(out, f"datasaurus_{k}.inc"), "w") as f:
            f.write("; made by tools/make_tables.py from data/datasaurus.txt. Do not edit.\n")
            f.write("; A set: 142 low bytes of x in hundredths, 142 high bytes, then y the same.\n")
            for i in range(k * per, min(len(dm.SETS), (k + 1) * per)):
                name, pts = dm.SETS[i]
                f.write(f"DdSet{i}                  ; {name}\n")
                for vals in ([p[0] & 255 for p in pts], [p[0] >> 8 for p in pts],
                             [p[1] & 255 for p in pts], [p[1] >> 8 for p in pts]):
                    for j in range(0, dm.N, 24):
                        f.write("        .byte " + ",".join(str(v) for v in vals[j:j + 24]) + "\n")
    with open(os.path.join(out, "datasaurus_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py. Do not edit. Where each set's figures are.\n")
        n = len(dm.SETS)
        f.write("DsSetLo .byte " + ",".join(f"<DdSet{i}" for i in range(n)) + "\n")
        f.write("DsSetHi .byte " + ",".join(f">DdSet{i}" for i in range(n)) + "\n")
        f.write("DsSetSl .byte " + ",".join(f"SL_DS0+{i // per}" for i in range(n)) + "\n")
    with open(os.path.join(out, "datasaurus_names.inc"), "w") as f:
        f.write("; made by tools/make_tables.py. Do not edit. The sets' names, ten characters each.\n")
        for name, _ in dm.SETS:
            assert len(name) <= 10
            f.write(f'        .byte "{name:10s}"\n')
    bm = bestfit_model
    with open(os.path.join(out, "bestfit_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/bestfit_model.py. Do not edit.\n")
        f.write("; The eighteen points: half hours, and scores.\n")
        f.write("BfPH    .byte " + ",".join(str(h) for h, _ in bm.POINTS) + "\n")
        f.write("BfPY    .byte " + ",".join(str(y) for _, y in bm.POINTS) + "\n")
    nm2 = nearly_model
    data, marks = nm2.blob()
    slices = 14
    assert len(data) <= slices * nm2.SLICE
    with open(os.path.join(out, "nearly_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nearly_model.py. Do not edit.\n")
        f.write("; Where each order's tables start, as offsets into Nearly English's slices.\n")
        for name in sorted(marks):
            f.write(f"{name} = ${marks[name]:04X}\n")
        f.write(f"NE_A = {nm2.A}                 ; the symbol for A\n")
    for k in range(slices):
        part = data[k * nm2.SLICE:(k + 1) * nm2.SLICE]
        with open(os.path.join(out, f"nearly_{k}.inc"), "w") as f:
            f.write("; made by tools/make_tables.py from sims/nearly_model.py and data/titles.txt. Do not edit.\n")
            for j in range(0, len(part), 24):
                f.write("        .byte " + ",".join(str(b) for b in part[j:j + 24]) + "\n")
    gpt(out)
    with open(os.path.join(out, "route_exp.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/route_model.py. Do not edit.\n; e^-(i/16) out of 256, held to 255, i = 0 to 255.\n")
        for j in range(0, 256, 16):
            f.write("        .byte " + ",".join(str(b) for b in route_model.EXP[j:j + 16]) + "\n")
    hx = hexapawn_model
    with open(os.path.join(out, "hexapawn_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/hexapawn_model.py. Do not edit.\n")
        f.write(f"HX_BOXES = {len(hx.BOXES)}\nHX_WHITES = {len(hx.WHITES)}\n")
        f.write("; The matchboxes: each position the console can face, a position and its mirror image as one,\n; in three bytes, two bits a square from square 0: 0 empty, 1 white, 2 black.\n")
        for name, k in (("HxKey0", 0), ("HxKey1", 1), ("HxKey2", 2)):
            f.write(f"{name}  .byte " + ",".join(f"${hx.key(b)[k]:02X}" for b in hx.BOXES) + "\n")
        f.write("; A box full: a bead for each move the console can make there.\n")
        f.write("HxFull  .byte " + ",".join(str((1 << len(hx.moves(b, hx.BLACK))) - 1) for b in hx.BOXES) + "\n")
        f.write("; Each position white can face, and a bit for each of its best moves: for WHITE at BEST.\n")
        for name, k in (("HxWKey0", 0), ("HxWKey1", 1), ("HxWKey2", 2)):
            f.write(f"{name} .byte " + ",".join(f"${hx.key(b)[k]:02X}" for b in hx.WHITES) + "\n")
        f.write("HxGood  .byte " + ",".join(str(hx.GOOD[b]) for b in hx.WHITES) + "\n")
    mz = maze_model
    with open(os.path.join(out, "maze_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/maze_model.py. Do not edit.\n")
        f.write("; The walls: a bit for each square, square c in byte c / 8, bit c % 8; 12 bytes a maze.\nMzWalls\n")
        sx, sy, px, py = [], [], [], []
        for k, (rows, spots) in enumerate(mz.MAZES):
            bits = [0] * 12
            for y, r in enumerate(rows):
                for x, ch in enumerate(r):
                    if ch == "#":
                        c = 12 * y + x
                        bits[c >> 3] |= 1 << (c & 7)
            f.write("        .byte " + ",".join(f"${b:02X}" for b in bits) + f"   ; maze {k + 1}\n")
            _, (x0, y0), _ = mz.parse(k)
            sx.append(x0); sy.append(y0)
            px += [p[0] for p in spots]; py += [p[1] for p in spots]
        f.write("; The start, a maze at a time; and the cheese's three places, three a maze.\n")
        f.write("MzStX   .byte " + ",".join(map(str, sx)) + "\nMzStY   .byte " + ",".join(map(str, sy)) + "\n")
        f.write("MzSpX   .byte " + ",".join(map(str, px)) + "\nMzSpY   .byte " + ",".join(map(str, py)) + "\n")
    with open(os.path.join(out, "hopfield_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/hopfield_model.py. Do not edit.\n")
        f.write("; The pictures it can be taught, eight bytes each, a row a byte, the left cell its top bit.\nHfPics\n")
        for pic in hopfield_model.PICTURES:
            f.write("        .byte " + ",".join(f"${int(row.replace('#', '1').replace('.', '0'), 2):02X}" for row in pic) + "\n")
    seeds = nn_model.SEEDS[:16]
    with open(os.path.join(out, "starts.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nn_model.py SEEDS[0:16]. Do not edit.\n")
        f.write("StartLo .byte " + ",".join(f"${s & 0xFF:02X}" for s in seeds) + "\n")
        f.write("StartHi .byte " + ",".join(f"${s >> 8:02X}" for s in seeds) + "\n")


def gpt(out):
    """Tiny GPT. A weight for a multiply is a byte: bit 7 its sign, the rest
    its size. The embeddings are added, not multiplied: plain signed bytes."""
    g = gpt_model
    W = g.W

    def sm(v):
        assert -127 <= v <= 127
        return (0x80 | -v) if v < 0 else v

    def put(name, data, what, signed=False):
        with open(os.path.join(out, name), "w") as f:
            f.write(f"; made by tools/make_tables.py from sims/gpt_model.py and the notebook's weights. Do not edit.\n; {what}\n")
            for j in range(0, len(data), 16):
                f.write("        .byte " + ",".join(str(b & 255 if signed else b) for b in data[j:j + 16]) + "\n")
        return len(data)

    rows = lambda name: [sm(w) for row in W[name][0] for w in row]
    sq = [n * n // 4 for n in range(255)] + [0]
    put("gpt_sq.inc", [v & 255 for v in sq] + [v >> 8 for v in sq],
        "Squares over four, n = 0 to 254: the low bytes, then a page on, the high. a*b = f(a+b) - f(|a-b|).")
    put("gpt_exp.inc", g.EXP, "e^-x for x = 0 to 255 sixteenths, as 0 to 127.")
    assert put("gpt_wqp.inc", rows("qkv"), "qkv's 48 rows: sixteen weights a row.") == 768
    fc, outw = W["fc"][0], W["out"][0]
    for half in (0, 1):
        data = []
        for j in range(32 * half, 32 * half + 32):
            data += [sm(w) for w in fc[j]] + [sm(outw[o][j]) for o in range(g.EMBED)]
        assert put(f"gpt_wff{half}.inc", data,
                   f"For j = {32 * half} to {32 * half + 31}: fc's row j, then out's column j.") == 1024
    assert put("gpt_whead.inc", rows("proj") + rows("head"),
               "proj's 16 rows, then head's 38: a score for each token.") == 864
    put("gpt_wemb.inc", [w for row in W["tok"][0] for w in row] + [w for row in W["pos"][0][:g.BLOCK] for w in row],
        f"tok's 38 rows, then pos's first {g.BLOCK}: signed bytes in 64ths.", signed=True)


if __name__ == "__main__":
    main(sys.argv[1])
