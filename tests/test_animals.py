"""Check Twenty questions in the cycle-exact 6507 (kit/tools/vcs.py).

    python3 tests/test_animals.py

Beside sims/animals_model.py, played by someone who knows the facts in
the model's FACTS: after every push, once the text is drawn, all ten lines
are the model's and the tree in the cartridge's RAM is the model's tree.
It is taught all sixteen animals, then guesses each of them; a wrong
answer taught on purpose; the lists round both ways; your animal the same
as its guess; RESET. Every frame is 262 lines.
"""
from room_test import Room
import animals_model as am


def tree_ok(r):
    ram = r.lab.m.e3ram[1]
    bad = []
    for i, (kind, y, n) in enumerate(r.m.nodes):
        got = list(ram[3 * i:3 * i + 3])
        if got[0] != kind or (kind < am.ANIMAL and got[1:] != [y, n]):
            bad.append(i)
    return (not bad and r.v("NODES") == len(r.m.nodes), f"tree nodes {bad[:4]} not the model's, {r.v('NODES')} nodes")


def push(r, what):
    if what == "F":
        r.lab.press(fire=True)
        r.m.fire()
    elif what == "X":
        r.lab.press(reset=True)
        r.m.reset()
    else:
        r.lab.press(what)
        r.m.up_down(what == "U")
    r.settle()


def look(r, what):
    r.compare(what, rows=0, extra=[tree_ok(r)])


def choose(r, which, target, n):
    """Up or down the list to the one wanted."""
    while getattr(r.m, which) != target:
        push(r, "D" if (target - getattr(r.m, which)) % n <= n // 2 else "U")


def game(r, animal, show=False):
    """One game, thinking of animal: True if it guessed."""
    while r.m.state == am.ASK:
        kind = r.m.nodes[r.m.at][0]
        if kind < am.ANIMAL:
            push(r, "U" if kind in am.FACTS[animal] else "D")
        else:
            push(r, "U" if am.ANIMALS[kind - am.ANIMAL] == animal else "D")
    if r.m.state == am.WIN:
        if show:
            look(r, f"  it guessed {animal}")
        push(r, "F")
        return True
    guess = am.ANIMALS[r.m.nodes[r.m.at][0] - am.ANIMAL]
    choose(r, "pick_a", am.ANIMALS.index(animal), len(am.ANIMALS))
    push(r, "F")
    q = am.player_question(guess, animal)
    choose(r, "pick_q", q, len(am.QUESTIONS))
    if show:
        look(r, f"  a question that tells {animal} from {guess}")
    push(r, "F")
    push(r, "U" if q in am.FACTS[animal] else "D")
    if show:
        look(r, f"  taught {animal}")
    push(r, "F")
    return False


def main():
    r = Room("AQ", 0, 35)
    r.open(am.HELP)
    lab = r.lab
    lab.press(fire=True)
    r.m = am.Room()
    r.settle()
    look(r, "the start: it knows the cat")
    for k, animal in enumerate(am.ANIMALS):
        game(r, animal, show=k < 3)
        if k % 4 == 3:
            look(r, f"taught {k + 1} animals")
    right = sum(game(r, a, show=k % 5 == 0) for k, a in enumerate(am.ANIMALS))
    look(r, "then every animal again")
    r.results.append((right == len(am.ANIMALS), f"it guesses {right} of {len(am.ANIMALS)} once taught"))
    push(r, "D")                         # no to its first question...
    while r.m.state == am.ASK:
        push(r, "D")
    look(r, "no to everything: it gives up")
    for k in range(3):                   # the list round, up past the top
        push(r, "U")
    look(r, "the animals' list round, upwards")
    guess = r.m.nodes[r.m.at][0] - am.ANIMAL
    choose(r, "pick_a", guess, len(am.ANIMALS))
    push(r, "F")
    look(r, "your animal is the one it guessed: a win")
    push(r, "F")
    push(r, "X")
    look(r, "RESET: only the cat again")
    r.finish(am.checks())


if __name__ == "__main__":
    main()
