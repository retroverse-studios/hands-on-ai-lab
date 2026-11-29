"""Make data/titles.txt: the names of Atari 2600 games, one a line, for the
tiny language model.

    python3 tools/make_titles.py [STELLA_BINARY]

The names come from the game database built into the Stella emulator
(https://stella-emu.github.io), read with `strings`. Each entry there looks
like "Name (year) (publisher) (notes)". Kept: one name per game, from 1977
to 1992, the years the console was sold. Dropped: hacks, demos, test
cartridges and several-games-in-one cartridges.

A title is a fact about a game, not anybody's writing. Each is put in the
lab's letters: capitals, digits and spaces, at most 24 to fit a line.
"""
import re, subprocess, sys

STELLA = sys.argv[1] if len(sys.argv) > 1 else "/opt/homebrew/bin/stella"
SKIP = re.compile(r"\b(Hack|Demo|Test|Diagnostic|Pak|in 1|in-1|Game in One|Games in One|Unknown|"
                  r"Sampler|Kiosk|Music|Graphics|Tutorial|Compilation|Multi)\b", re.I)
ENTRY = re.compile(r"^(?P<name>[^()\[\]]+?) (?:\([^)]*\) )*\((?P<year>(?:19|20)\d\d)\)")


def clean(name):
    name = name.strip()
    m = re.match(r"^(.*), (The|A|An)$", name)          # "Earth Dies Screaming, The"
    if m:
        name = f"{m.group(2)} {m.group(1)}"
    name = name.upper().replace("&", " AND ").replace("-", " ").replace("/", " ")
    name = re.sub(r"[^A-Z0-9 ]", "", name)
    return re.sub(r" +", " ", name).strip()


def main():
    out = subprocess.run(["strings", "-n", "4", STELLA], capture_output=True, text=True).stdout
    titles = set()
    for line in out.splitlines():
        m = ENTRY.match(line)
        if not m or SKIP.search(line) or not 1977 <= int(m.group("year")) <= 1992:
            continue
        t = clean(m.group("name"))
        if 3 <= len(t) <= 24 and not re.search(r"\bV\d", t):
            titles.add(t)
    titles = sorted(titles)
    with open("data/titles.txt", "w") as f:
        f.write("\n".join(titles) + "\n")
    chars = sorted(set("".join(titles)))
    print(f"{len(titles)} titles, {len(chars)} different characters: {''.join(chars)!r}")
    print("longest:", max(titles, key=len))


if __name__ == "__main__":
    main()
