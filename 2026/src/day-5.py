import functools
import itertools
from types import MappingProxyType
from typing import Callable, Mapping

Action = Callable[[int], int]

BUTTONS: Mapping[str, Action] = MappingProxyType(
    {
        "[4]": lambda n: int(f"{n}4"),
        "[7]": lambda n: int(f"{n}7"),
        "[*6]": lambda n: n * 6,
        "[*9]": lambda n: n * 9,
        "[/2]": lambda n: n // 2,
        "[1->9]": lambda n: int(f"{n}".replace("1", "9")),
        "[0->9]": lambda n: int(f"{n}".replace("0", "9")),
        "[oct]": lambda n: int(f"{n:o}"),
        "[bksp]": lambda n: int(trunc) if (trunc := f"{n}"[:-1]) else 0,
    }
)


def part1():
    seen: set[int] = {0}
    for combo in itertools.product(BUTTONS.keys(), BUTTONS.keys(), BUTTONS.keys()):
        seen.add(functools.reduce(lambda acc, button: BUTTONS[button](acc), combo, 0))
    return sum(seen)


def part2():
    seen: set[int] = {0}
    added: set[int] = seen
    while added:
        found = set[int]()
        for n in seen:
            for button in BUTTONS.values():
                if (nn := button(n)) not in seen and nn < 10000:
                    found.add(nn)
        seen = seen | found
        added = found
    return sum(seen)


if __name__ == "__main__":
    print("part 1:", part1())
    print("part 2:", part2())
