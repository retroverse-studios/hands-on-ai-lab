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
import threshold_model  # noqa: E402
import drift_model   # noqa: E402
import nextword_model  # noqa: E402
import slope_model   # noqa: E402
import lab_map as map_model     # noqa: E402
import exam_model    # noqa: E402
import coin_model    # noqa: E402
import words_model   # noqa: E402
import pieces_model  # noqa: E402
import breed_model   # noqa: E402
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import make_more     # noqa: E402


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
    tb = threshold_model.tables()
    with open(os.path.join(out, "threshold_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/threshold_model.py, with AI Toys' Threshold Dial's data. Do not edit.\n")
        f.write("; The picture's, in the room's slice.\n")
        for name, key, what in (("TdGood", "good", "good units at each score 0-100: the toy's mulberry32, seed 41"),
                                ("TdFA", "fa", "line A's faults at each score"), ("TdFB", "fb", "line B's"),
                                ("TdRowK", "row_k", "a picture row: at least this many lit, 0 empty"), ("TdRowT", "row_t", "and which table: 0 good, 1 A, 2 B")):
            v = tb[key]
            f.write(f"; {what}\n{name}\n")
            for j in range(0, len(v), 16):
                f.write("        .byte " + ",".join(map(str, v[j:j + 16])) + "\n")
    with open(os.path.join(out, "threshold_xtables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/threshold_model.py. Do not edit. The counts' and the text's, in their slice.\n")
        for name, key, what in (("TxGood", "good", "good units at each score 0-100"), ("TxFault", "fault", "faulty units at each score"),
                                ("TxFA", "fa", "line A's"), ("TdPctA", "pct_a", "line A's faults caught as a percent of 30, rounded")):
            v = tb[key]
            f.write(f"; {what}\n{name}\n")
            for j in range(0, len(v), 16):
                f.write("        .byte " + ",".join(map(str, v[j:j + 16])) + "\n")
    with open(os.path.join(out, "steps_data.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/drift_model.py, with AI Toys' Drift Compounds' dice. Do not edit.\n")
        f.write("; For each reliability, 80% to 99.9%, the 100 runs: two bytes each, bit s - 1 set if step s went wrong.\nWsRuns\n")
        for traj in drift_model.TRAJ:
            v = []
            for fails in traj:
                b = drift_model.bits(fails)
                v += [b & 255, b >> 8]
            for j in range(0, 200, 20):
                f.write("        .byte " + ",".join(map(str, v[j:j + 20])) + "\n")
    nextword(out)
    slope(out)
    map_(out)
    exam(out)
    coin(out)
    words(out)
    pieces(out)
    breed(out)
    make_more.main(out)
    seeds = nn_model.SEEDS[:16]
    with open(os.path.join(out, "starts.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/nn_model.py SEEDS[0:16]. Do not edit.\n")
        f.write("StartLo .byte " + ",".join(f"${s & 0xFF:02X}" for s in seeds) + "\n")
        f.write("StartHi .byte " + ",".join(f"${s >> 8:02X}" for s in seeds) + "\n")


def slope(out):
    """Ball on a slope: each piece's start, its R, the error's a0-a3 and the
    slope's e1-e3, and K for each step size, from sims/slope_model.py."""
    m = slope_model

    def words(name, v):
        lo = ",".join(f"${x & 0xFF:02X}" for x in v)
        hi = ",".join(f"${(x >> 8) & 0xFF:02X}" for x in v)
        return f"{name}Lo .byte {lo}\n{name}Hi .byte {hi}\n"
    with open(os.path.join(out, "slope_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/slope_model.py. Do not edit.\n")
        f.write(words("BsX", m.XB))
        f.write(words("BsR", [p[2] for p in m.PIECES]))
        for k in range(4):
            f.write(words(f"BsA{k}", [p[0][k] for p in m.PIECES]))
        for k in range(3):
            f.write(words(f"BsE{k + 1}", [p[1][k] for p in m.PIECES]))
        f.write(words("BsK", m.KS))


def map_(out):
    """The map: its picture for slice 0, and its tables and strings, from
    sims/lab_map.py."""
    m = map_model
    with open(os.path.join(out, "map_pic.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/lab_map.py. Do not edit.\n")
        f.write("; The map's picture: 64 rows of 12 bytes, the leftmost dot in bit 7.\n")
        f.write("MapPic\n")
        for y in range(m.H):
            row = [sum(0x80 >> b for b in range(8) if (8 * c + b, y) in m.ART) for c in range(12)]
            f.write("        .byte " + ",".join(f"${v:02X}" for v in row) + "\n")
        f.write("; Each room's hut, read with FarRd.\n")
        f.write("HutX    .byte 0," + ",".join(str(m.HUT[r][0]) for r in range(1, m.NROOMS + 1)) + "\n")
        f.write("HutY    .byte 0," + ",".join(str(m.HUT[r][1]) for r in range(1, m.NROOMS + 1)) + "\n")
    strs = ([m.STATUS[m.SEA]] + [i[0] for i in m.ISLANDS] + [m.STATUS[m.HARBOUR], m.STATUS[m.WHIRLPOOL],
            m.STATUS[m.LIGHTHOUSE], f"SEEN {'':2} OF {m.NROOMS} ROOMS", "FIRE: LAND   SEEN   OF",
            m.KNOB[m.HARBOUR], m.KNOB[m.WHIRLPOOL], m.LIGHT_KNOB[0], m.LIGHT_KNOB[1], m.AZ_TITLE,
            "SEEN   OF", "PAGE   OF", m.LIST_KNOB, ""])
    lists = [i[4] for i in m.ISLANDS] + [m.AZ]
    starts, flat = [0], []
    for L in lists:
        starts.append(len(flat))
        flat += L
    with open(os.path.join(out, "map_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/lab_map.py. Do not edit.\n")
        f.write(f"MAP_X0 = {m.START[0]}\nMAP_Y0 = {m.START[1]}\nNROOMS_MAP = {m.NROOMS}\n")
        f.write(f"NBOXES = {len(m.BOXES)}\nPER_PAGE = {m.PER_PAGE}\n")
        n = m.NISLE
        f.write(f"NISLE = {n}\nREG_HARB = {m.HARBOUR}\nREG_WHIRL = {m.WHIRLPOOL}\nREG_LIGHT = {m.LIGHTHOUSE}\n")
        f.write(f"S_AZ = {n + 10}\nS_SEEN = {n + 11}\nS_PAGE = {n + 12}\nS_LISTKNOB = {n + 13}\nS_BLANK = {n + 14}\n")
        f.write(f"; Each place's knob line, by where the boat is: the lighthouse's is {n + 8} or {n + 9}.\n")
        f.write("KnobS   .byte " + ",".join(str(v) for v in [n + 4] + [n + 5] * n + [n + 6, n + 7, n + 8]) + "\n")
        for name, k in (("RegX0", 0), ("RegY0", 1), ("RegX1", 2), ("RegY1", 3)):
            f.write(f"{name}   .byte " + ",".join(str(b[k]) for b in m.BOXES) + "\n")
        f.write("HullDX  .byte " + ",".join(f"${dx & 0xFF:02X}" for dx, _ in m.HULL) + "\n")
        f.write("HullDY  .byte " + ",".join(f"${dy & 0xFF:02X}" for _, dy in m.HULL) + "\n")
        f.write(f"; The lists: islands 1-{m.NISLE}, then the harbour's, A to Z. Index 0 is unused.\n")
        f.write("ListRooms .byte " + ",".join(str(r) for r in flat) + "\n")
        f.write("ListStart .byte " + ",".join(str(v) for v in starts) + "\n")
        f.write("ListLen .byte 0," + ",".join(str(len(L)) for L in lists) + "\n")
        f.write("ListPages .byte 0," + ",".join(str((len(L) + m.PER_PAGE - 1) // m.PER_PAGE) for L in lists) + "\n")
        f.write("MStrLo  .byte " + ",".join(f"<MStr{i}" for i in range(len(strs))) + "\n")
        f.write("MStrHi  .byte " + ",".join(f">MStr{i}" for i in range(len(strs))) + "\n")
        for i, t in enumerate(strs):
            assert len(t) <= 24, t
            f.write(f'MStr{i}   .byte "{t.ljust(24)}"\n')


def exam(out):
    """Rigged exam: the training points, squares and the cells' middles for
    the room's slice; the test points, where each point is drawn, which
    cells a point covers, and the text, for its data slice."""
    m = exam_model
    b = lambda name, v: f"{name} .byte " + ",".join(str(x) for x in v) + "\n"
    with open(os.path.join(out, "exam_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/exam_model.py. Do not edit.\n")
        f.write(b("ExPX   ", [p[0] for p in m.TRAIN]))
        f.write(b("ExPY   ", [p[1] for p in m.TRAIN]))
        f.write(b("ExPK   ", [p[2] for p in m.TRAIN]))
        n = m.HI - m.LO + 1
        f.write(b("ExSqLo ", [(d * d) & 255 for d in range(n)]))
        f.write(b("ExSqHi ", [(d * d) >> 8 for d in range(n)]))
        f.write(b("ExKs   ", m.KS))
    def bits(cells):
        out = []
        for i in range(72):
            out.append(sum(0x80 >> j for j in range(8) if ((8 * i + j) % 32, (8 * i + j) // 32) in cells))
        return out
    with open(os.path.join(out, "exam_data.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/exam_model.py. Do not edit.\n")
        f.write(b("ExTX   ", [p[0] for p in m.TEST]))
        f.write(b("ExTY   ", [p[1] for p in m.TEST]))
        f.write(b("ExTK   ", [p[2] for p in m.TEST]))
        pts = m.TRAIN + m.TEST
        f.write(b("ExAK   ", [p[2] for p in pts]))
        f.write(b("ExQX   ", m.QX))
        f.write(b("ExQY   ", m.QY))
        f.write("; Each k's map in the rooms' RAM: 72 bytes, three to a page.\n")
        f.write(b("ExFPage", [s // 3 for s in range(7)]))
        f.write(b("ExFOff ", [72 * (s % 3) for s in range(7)]))
        f.write(b("ExDX   ", [m.dot_x(p[0]) for p in pts]))
        f.write(b("ExDY   ", [m.dot_y(p[1]) for p in pts]))
        f.write("; The cells whose dot a point stands on, for each set: bit 7 first.\n")
        f.write(b("ExMask0", bits(m.MASK[0])))
        f.write(b("ExMask1", bits(m.MASK[1])))
        lines = (list(m.HELP) + list(m.VERDICTS) + ["TRAIN      % TEST      %", "SCORING     OF 126",
                 "K     TRAIN    WRONG", "K     TEST     WRONG"])
    with open(os.path.join(out, "exam_text.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/exam_model.py. Do not edit.\n")
        f.write("; Rigged exam's text, in Memory that repairs' text slice: 24 characters a line,\n")
        f.write("; the help page, the verdicts, then templates.\n")
        f.write("ExFar\n")
        for t in lines:
            assert len(t) <= 24, t
            f.write(f'        .byte "{t.ljust(24)}"\n')


def coin(out):
    """Biased coin: -ln p and -ln (1 - p) for each column, the heights, the
    coin's thresholds and the priors, for its slice; its text for the next."""
    m = coin_model
    b = lambda name, v: f"{name} .byte " + ",".join(str(x) for x in v) + "\n"
    with open(os.path.join(out, "coin_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/coin_model.py. Do not edit.\n")
        f.write(f"BC_COIN0 = {m.START_COIN}\nBC_SURE0 = {m.START_SURE}\nBC_NSURE = {len(m.SURES)}\n")
        f.write(f"BC_MAXN = {m.MAXN}\nBC_HELD = {m.HELD}\n")
        f.write(b("BcL1Lo", [v & 255 for v in m.L1]))
        f.write(b("BcL1Hi", [v >> 8 for v in m.L1]))
        f.write(b("BcL2Lo", [v & 255 for v in m.L2]))
        f.write(b("BcL2Hi", [v >> 8 for v in m.L2]))
        f.write(b("BcTH  ", m.TH[:20]))
        f.write(b("BcHalf", [n // 2 for n in m.SURES]))
        f.write(b("BcSures", m.SURES))
        f.write(b("BcMarkX", [min(m.W - 1, c * m.W // 20) for c in range(20)]))
    with open(os.path.join(out, "coin_text.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/coin_model.py. Do not edit.\n")
        f.write("; Biased coin's text: the help page, then the templates of its three lines.\n")
        f.write(b("BcHT  ", m.HT))
        f.write("BcFar\n")
        for t in list(m.HELP) + [f"OPEN {'':4}     SURE", f"TOSSES {'':3}  HEADS", f"COIN {'':4}  SURE AS"]:
            assert len(t) <= 24, t
            f.write(f'        .byte "{t.ljust(24)}"\n')


def words(out):
    """Good or bad: the words and their starting weights for its slice, its
    text for the next."""
    m = words_model
    with open(os.path.join(out, "words_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/words_model.py. Do not edit.\n")
        f.write("GbStartW .byte " + ",".join(str(v & 255) for v in m.START) + "\n")
        f.write("GbNames .byte " + ",".join(f'"{w.ljust(5)}"' for w in m.WORDS) + "\n")
    with open(os.path.join(out, "words_text.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/words_model.py. Do not edit.\n")
        f.write("; Good or bad's text: the help page, the meter's ends, and the question.\n")
        f.write("GbFar\n")
        for t in list(m.HELP) + ["BAD                 GOOD", "UP: GOOD     DOWN: BAD"]:
            assert len(t) <= 24, t
            f.write(f'        .byte "{t.ljust(24)}"\n')


def breed(out):
    """Breeding: the first creature's genes, the shift register's seed,
    and the help page."""
    m = breed_model
    with open(os.path.join(out, "breed_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/breed_model.py. Do not edit.\n")
        f.write(f"BR_SEED = ${m.SEED:04X}\n")
        f.write("BrStart .byte " + ",".join(str(g & 255) for g in m.START) + "\n")
        f.write("BrHelp\n")
        for t in m.HELP:
            f.write(f'        .byte "{t.ljust(24)}"\n')


def pieces(out):
    """Word pieces: the titles, the starting stream of letters, each
    letter's first place, and the help page."""
    m = pieces_model
    stream = m.start_stream()
    text = "".join(l.ljust(24) for l in m.LINES)
    with open(os.path.join(out, "pieces_tables.inc"), "w") as f:
        f.write("; made by tools/make_tables.py from sims/pieces_model.py. Do not edit.\n")
        f.write(f"WP_L = {len(m.LETTERS)}\nWP_N0 = {len(stream)}\n")
        f.write("TkStart .byte " + ",".join(str(t) for t in stream) + "\n")
        f.write("TkPos0  .byte " + ",".join(str(text.index(c)) for c in m.LETTERS) + "\n")
        f.write("TkLines\n")
        for l in m.LINES:
            f.write(f'        .byte "{l.ljust(24)}"\n')
        f.write("TkHelp\n")
        for t in m.HELP:
            f.write(f'        .byte "{t.ljust(24)}"\n')


def nextword(out):
    """Next word: the toy's tables. In the room's slice, for each word g of
    all seven tables in turn, its weight, the table after it and where its
    text is; in the data slice, the labels (10 characters each), the texts
    (with the space before them, if one goes there) and the prompts."""
    m = nextword_model
    tables = [t for p in m.PROMPTS for t in p[2]]
    ptab, first = [], []
    for p in m.PROMPTS:
        ptab.append(sum(len(q[2]) for q in m.PROMPTS[:m.PROMPTS.index(p)]))
    g = 0
    for t in tables:
        first.append(g)
        g += len(t)
    words, nxt = [], []
    for pi, p in enumerate(m.PROMPTS):
        for t in p[2]:
            for r in t:
                words.append(r)
                nxt.append(255 if r[3] is None else ptab[pi] + r[3])
    texts = [r[1] if r[1][0] in ",.;:!?%" else " " + r[1] for r in words]

    def bytes_(name, v):
        return f"{name} .byte " + ",".join(map(str, v)) + "\n"
    offs = [sum(map(len, texts[:i])) for i in range(len(texts))]
    loff = []
    for i, r in enumerate(words):
        k = texts[i].find(r[0].rstrip())
        assert k >= 0 and len(r[0]) <= 10, r
        loff.append(offs[i] + k)
    head = "; made by tools/make_tables.py from sims/nextword_model.py, with AI Toys' Next Token's {}. Do not edit.\n"
    with open(os.path.join(out, "nextword_tables.inc"), "w") as f:
        f.write(head.format("tables"))
        f.write("; Each table's first word and how many.\n")
        f.write(bytes_("NxTFirst", first) + bytes_("NxTN", [len(t) for t in tables]))
        f.write("; Each word's weight in thousandths, and the table after it, 255 none.\n")
        f.write(bytes_("NxWLo", [r[2] & 255 for r in words]) + bytes_("NxWHi", [r[2] >> 8 for r in words]))
        f.write(bytes_("NxNext", nxt))
        f.write("; Each word's text: where, and how long.\n")
        f.write("NxTOLo .byte " + ",".join(f"<(NxText+{o})" for o in offs) + "\n")
        f.write("NxTOHi .byte " + ",".join(f">(NxText+{o})" for o in offs) + "\n")
        f.write(bytes_("NxTLen", [len(t) for t in texts]))
        f.write(f"NX_WORDS = {len(words)}\n")
    with open(os.path.join(out, "nextword_data.inc"), "w") as f:
        f.write(head.format("words"))
        f.write("; Each word's text, as it joins the sentence, space and all.\nNxText\n")
        for t in texts:
            f.write(f'        .byte "{t}"\n')
    prs = [p[0] for p in m.PROMPTS]
    with open(os.path.join(out, "nextword_room.inc"), "w") as f:
        f.write(head.format("prompts"))
        f.write("; Each prompt's first table, where it is and how long; its dice's first state.\n")
        f.write(bytes_("NxPTab", ptab))
        f.write("NxPOLo .byte " + ",".join(f"<(NxPrompt+{sum(map(len, prs[:i]))})" for i in range(len(prs))) + "\n")
        f.write("NxPOHi .byte " + ",".join(f">(NxPrompt+{sum(map(len, prs[:i]))})" for i in range(len(prs))) + "\n")
        f.write(bytes_("NxPLen", [len(q) for q in prs]))
        f.write(bytes_("NxSeed", [p[1] for p in m.PROMPTS]))
        f.write("; Each word's label on the chart: part of its text, in slice SL_NXD.\n")
        f.write("NxLLo .byte " + ",".join(f"<(NxText+{o})" for o in loff) + "\n")
        f.write("NxLHi .byte " + ",".join(f">(NxText+{o})" for o in loff) + "\n")
        f.write(bytes_("NxLLen", [len(r[0].rstrip()) for r in words]))
        f.write("NxPrompt\n")
        for q in prs:
            f.write(f'        .byte "{q}"\n')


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
