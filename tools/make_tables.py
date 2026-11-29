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
    seeds = nn_model.SEEDS[:16]
    with open(os.path.join(out, "starts.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nn_model.py SEEDS[0:16]. Do not edit.\n")
        f.write("StartLo .byte " + ",".join(f"${s & 0xFF:02X}" for s in seeds) + "\n")
        f.write("StartHi .byte " + ",".join(f"${s >> 8:02X}" for s in seeds) + "\n")


if __name__ == "__main__":
    main(sys.argv[1])
