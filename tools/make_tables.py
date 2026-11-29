"""Write the lab's small generated tables as dasm source.

    python3 tools/make_tables.py OUT_DIR

dither.inc  Dither: 17 levels x 4 rows. A byte per row, the 4-dot pattern
            twice, from a 4 x 4 ordered (Bayer) dither: a dot is lit when
            the level is above its place in the matrix. Level 0 is empty,
            16 solid.
chaos_tables.inc  DefX, DefY: the Chaos game's starting corners for 3, 4 and
            5 corners, one after another, from sims/chaos_model.py.
kmeans_tables.inc  the K-Means Stepper's 60 points and its starting centres,
            from sims/kmeans_model.py.
starts.inc  StartLo, StartHi: the 16 starts' seeds, the same as
            sims/nn_model.py's SEEDS[0:16], so start 3 is the same network
            on the console and in the model.
"""
import os, sys
sys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "sims"))
import nn_model  # noqa: E402
import chaos_model  # noqa: E402
import kmeans_model  # noqa: E402

BAYER = [[0, 8, 2, 10], [12, 4, 14, 6], [3, 11, 1, 9], [15, 7, 13, 5]]


def main(out):
    with open(os.path.join(out, "dither.inc"), "w") as f:
        f.write("; made by tools/make_tables.py. Do not edit.\nDither\n")
        for level in range(17):
            rows = []
            for r in range(4):
                nyb = sum(1 << (3 - x) for x in range(4) if level > BAYER[r][x])
                rows.append(nyb << 4 | nyb)
            f.write("        .byte " + ",".join(f"${b:02X}" for b in rows) + f"   ; level {level}\n")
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
    seeds = nn_model.SEEDS[:16]
    with open(os.path.join(out, "starts.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nn_model.py SEEDS[0:16]. Do not edit.\n")
        f.write("StartLo .byte " + ",".join(f"${s & 0xFF:02X}" for s in seeds) + "\n")
        f.write("StartHi .byte " + ",".join(f"${s >> 8:02X}" for s in seeds) + "\n")


if __name__ == "__main__":
    main(sys.argv[1])
