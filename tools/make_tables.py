"""Write this cartridge's generated tables as dasm source. The kit makes the
font, the dither and the multiply's tables.

    python3 tools/make_tables.py OUT_DIR

chaos_tables.inc  DefX, DefY: the Chaos game's starting corners for 3, 4 and
            5 corners, one after another, from sims/chaos_model.py.
kmeans_tables.inc  the K-Means Stepper's 60 points and its starting centres,
            from sims/kmeans_model.py.
tree_tables.inc  the Decision tree's four sets of points, from sims/tree_model.py.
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


def main(out):
    with open(os.path.join(out, "chaos_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/chaos_model.py. Do not edit.\n")
        pts = [p for n in (3, 4, 5) for p in chaos_model.default_corners(n)]
        f.write("DefX    .byte " + ",".join(str(x) for x, _ in pts) + "\n")
        f.write("DefY    .byte " + ",".join(str(y) for _, y in pts) + "\n")
    km = kmeans_model
    with open(os.path.join(out, "kmeans_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/kmeans_model.py. Do not edit.\n")
        f.write("; The 60 points, in the model's units.\n")
        rows = (("KmPX", [p[0] for p in km.POINTS]), ("KmPY", [p[1] for p in km.POINTS]))
        for name, vals in rows:
            f.write(f"{name}\n")
            for i in range(0, 60, 15):
                f.write("        .byte " + ",".join(str(v) for v in vals[i:i + 15]) + "\n")
        f.write("; The starting centres: for K 2, 3, 4, 5, starts A, B, C, K centres each.\n")
        cents = [c for k in (2, 3, 4, 5) for s_ in "ABC" for c in km.START[k][s_]]
        f.write("KmStX   .byte " + ",".join(str(c[0]) for c in cents) + "\n")
        f.write("KmStY   .byte " + ",".join(str(c[1]) for c in cents) + "\n")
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
    seeds = nn_model.SEEDS[:16]
    with open(os.path.join(out, "starts.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nn_model.py SEEDS[0:16]. Do not edit.\n")
        f.write("StartLo .byte " + ",".join(f"${s & 0xFF:02X}" for s in seeds) + "\n")
        f.write("StartHi .byte " + ",".join(f"${s >> 8:02X}" for s in seeds) + "\n")


if __name__ == "__main__":
    main(sys.argv[1])
